// SF2HD v31: lectura de la pelicula de la portada y su sonido. Lo incluye sf2hd_music.cpp (Media Foundation y la mezcla de sonido ya viven ahi).
//  - Un hilo descomprime por delante unos pocos cuadros (NV12, sin convertir: el color lo hace la tarjeta) y se cierra al acabar; fuera de la portada no ocupa memoria.
//  - El sonido (publico y alas; el golpe lo pone el propio juego) se suma al del juego en el mismo bloque, como la lluvia: respeta volumen, silencio y pausa.
#pragma once
#define SF_PORTADA_VOLUMEN 0.55
#include "sf2hd_portada.h"
namespace {
struct PortadaCuadro { int n = -1; std::vector<BYTE> px; };
struct { std::thread hilo; std::mutex m; std::condition_variable cv; PortadaCuadro anillo[6]; bool para = false, abierta = false; std::atomic<bool> fallo{ false }; int quiere = -1; std::shared_ptr<const std::vector<short>> pcm; int hz = 0; } sfPor;
struct { std::atomic<bool> on{ false }; std::atomic<float> t{ 0.0f }; std::atomic<int> vivo{ 0 }; double at = 0, gain = 0; } sfPorSon;
void PortadaHilo()
{
	const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED), mf = MFStartup(MF_VERSION, MFSTARTUP_LITE); bool ok = false; int hechos = 0; std::thread son;
	{ ComPtr<IMFAttributes> a; ComPtr<IMFSourceReader> rd; ComPtr<IMFMediaType> ty; LONG stride = SF_PORTADA_W; UINT32 w = 0, h = 0;
		if (SUCCEEDED(mf) && SUCCEEDED(MFCreateAttributes(&a, 2)) && SUCCEEDED(a->SetUINT32(MF_READWRITE_DISABLE_CONVERTERS, TRUE)) && SUCCEEDED(MFCreateSourceReaderFromURL(L"sf2hd/portada/portada.mp4", a.Get(), &rd)) && SUCCEEDED(MFCreateMediaType(&ty))) {
			ty->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video); ty->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_NV12); ok = SUCCEEDED(rd->SetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM, nullptr, ty.Get()));
			auto medidas = [&]() { ComPtr<IMFMediaType> c; w = h = 0; if (FAILED(rd->GetCurrentMediaType(MF_SOURCE_READER_FIRST_VIDEO_STREAM, &c)) || FAILED(MFGetAttributeSize(c.Get(), MF_MT_FRAME_SIZE, &w, &h))) return false;
				UINT32 s = 0; stride = SUCCEEDED(c->GetUINT32(MF_MT_DEFAULT_STRIDE, &s)) && LONG(s) > 0 ? LONG(s) : LONG(w); return w == SF_PORTADA_W && h >= SF_PORTADA_H && h <= SF_PORTADA_H + 16 && stride >= LONG(w); };
			ok = ok && medidas();
			if (ok) son = std::thread([] { const HRESULT c2 = CoInitializeEx(nullptr, COINIT_MULTITHREADED); auto s = std::make_shared<std::vector<short>>(); const int hz = rate;
				if (hz > 0 && Sf2hdRainRead("sf2hd/portada/publico.mp3", hz, *s)) { std::lock_guard<std::mutex> l(sfPor.m); sfPor.pcm = s; sfPor.hz = hz; } if (SUCCEEDED(c2)) CoUninitialize(); });
			while (ok) { DWORD fl = 0; LONGLONG ts = 0; ComPtr<IMFSample> s; if (FAILED(rd->ReadSample(MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, nullptr, &fl, &ts, &s)) || (fl & MF_SOURCE_READERF_ERROR)) { ok = false; break; }
				if (fl & MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED) if (!medidas()) { ok = false; break; }
				if (s) { const int n = int(ts * SF_PORTADA_FPS / 1e7 + 0.5); ComPtr<IMFMediaBuffer> b; BYTE* p = nullptr; DWORD len = 0;
					std::unique_lock<std::mutex> l(sfPor.m); PortadaCuadro* q = nullptr;		// sitio libre: vacio o ya pasado (se conserva el que se esta viendo)
					sfPor.cv.wait(l, [&] { if (sfPor.para) return true; int ve = -1; for (auto& c : sfPor.anillo) if (c.n <= sfPor.quiere && c.n > ve) ve = c.n; q = nullptr; for (auto& c : sfPor.anillo) if (c.n < 0 || c.n < ve) q = &c; return q != nullptr; });
					if (sfPor.para) break; if (n + 3 < sfPor.quiere && hechos % 8) { ++hechos; continue; }		// va muy atrasado (PC lento): solo guarda uno de cada ocho hasta alcanzarlo
					q->n = -1; l.unlock();
					if (SUCCEEDED(s->ConvertToContiguousBuffer(&b)) && SUCCEEDED(b->Lock(&p, nullptr, &len))) { const size_t need = size_t(stride) * h * 3 / 2; const bool bien = len >= need; if (bien) { q->px.resize(size_t(SF_PORTADA_W) * SF_PORTADA_H * 3 / 2); BYTE* o = q->px.data();
							for (int y = 0; y < SF_PORTADA_H; ++y, o += SF_PORTADA_W) memcpy(o, p + size_t(y) * stride, SF_PORTADA_W); const BYTE* c = p + size_t(stride) * h; for (int y = 0; y < SF_PORTADA_H / 2; ++y, o += SF_PORTADA_W) memcpy(o, c + size_t(y) * stride, SF_PORTADA_W); }
						b->Unlock(); if (!bien) { ok = false; break; } l.lock(); q->n = n; ++hechos; } else { ok = false; break; } }
				if (fl & MF_SOURCE_READERF_ENDOFSTREAM) break; { std::lock_guard<std::mutex> l(sfPor.m); if (sfPor.para) break; } } } }
	if (son.joinable()) son.join();
	if (SUCCEEDED(mf)) MFShutdown(); if (SUCCEEDED(co)) CoUninitialize();
	bool para; { std::lock_guard<std::mutex> l(sfPor.m); para = sfPor.para; }		// saltada a proposito: no es un fallo
	if (!para && (!ok || !hechos)) { sfPor.fallo = true; Sf2hdVersusLog("portada: no se puede leer sf2hd/portada/portada.mp4; queda la entrada de siempre"); }
}
}
void Sf2hdPortadaAbre()
{
	if (sfPor.abierta || sfPor.fallo) return; { std::lock_guard<std::mutex> l(sfPor.m); sfPor.para = false; sfPor.quiere = -1; for (auto& c : sfPor.anillo) c.n = -1; } sfPor.abierta = true; sfPor.hilo = std::thread(PortadaHilo);
}
void Sf2hdPortadaCierra()
{
	if (!sfPor.abierta) return; { std::lock_guard<std::mutex> l(sfPor.m); sfPor.para = true; } sfPor.cv.notify_all(); if (sfPor.hilo.joinable()) sfPor.hilo.join(); sfPor.abierta = false;
	std::lock_guard<std::mutex> l(sfPor.m); for (auto& c : sfPor.anillo) { c.n = -1; std::vector<BYTE>().swap(c.px); } sfPor.pcm.reset();
}
bool Sf2hdPortadaLista() { std::lock_guard<std::mutex> l(sfPor.m); for (auto& c : sfPor.anillo) if (c.n >= 0) return true; return false; }
bool Sf2hdPortadaFallo() { return sfPor.fallo; }
static PortadaCuadro* PortadaBusca(int want, int have) { sfPor.quiere = want; PortadaCuadro* q = nullptr; for (auto& c : sfPor.anillo) if (c.n >= 0 && c.n <= want && (!q || c.n > q->n)) q = &c; return q && q->n != have ? q : nullptr; }
int Sf2hdPortadaHay(int want, int have) { std::lock_guard<std::mutex> l(sfPor.m); const PortadaCuadro* q = PortadaBusca(want, have); sfPor.cv.notify_one(); return q ? q->n : -1; }
int Sf2hdPortadaCuadro(int want, int have, unsigned char* y, int ypitch, unsigned char* uv, int uvpitch)
{
	std::lock_guard<std::mutex> l(sfPor.m); const PortadaCuadro* q = PortadaBusca(want, have); if (!q) return -1; const BYTE* p = q->px.data();
	for (int i = 0; i < SF_PORTADA_H; ++i, p += SF_PORTADA_W) memcpy(y + size_t(i) * ypitch, p, SF_PORTADA_W); for (int i = 0; i < SF_PORTADA_H / 2; ++i, p += SF_PORTADA_W) memcpy(uv + size_t(i) * uvpitch, p, SF_PORTADA_W);
	const int n = q->n; sfPor.cv.notify_one(); return n;
}
void Sf2hdPortadaSuena(bool on, float t) { sfPorSon.t = t; sfPorSon.on = on; sfPorSon.vivo = rate * 35 / 100; }
static void Sf2hdPortadaMezcla(short* pcm, int samples)
{
	auto& s = sfPorSon; if (s.vivo > 0) s.vivo -= samples; const bool on = s.on && s.vivo > 0; if (!on && s.gain <= 0) return;
	std::shared_ptr<const std::vector<short>> d; { std::lock_guard<std::mutex> l(sfPor.m); d = sfPor.pcm; if (sfPor.hz != rate) d.reset(); } if (!d) { s.gain = 0; return; }
	const double toca = double(s.t) * rate; if (on && (s.gain <= 0 || fabs(s.at - toca) > 0.09 * rate)) s.at = toca; const double step = 1.0 / (0.12 * rate);
	for (int i = 0; i < samples; ++i, s.at += 1) { s.gain = std::max(0.0, std::min(1.0, s.gain + (on ? step : -step))); const size_t k = size_t(s.at) * 2; if (s.gain <= 0 || k + 1 >= d->size()) continue;
		for (int c = 0; c < 2; ++c) pcm[2 * i + c] = (short)std::max(-32768, std::min(32767, pcm[2 * i + c] + int((*d)[k + c] * s.gain * SF_PORTADA_VOLUMEN))); }
}
