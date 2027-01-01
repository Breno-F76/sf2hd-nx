// SF2HD v31: sonido de la lluvia (bloque "lluvia" > "sonido" de escena.json). Lo incluye sf2hd_music.cpp, que es quien mezcla nuestra musica.
//  - Solo presentacion: lo que suena depende del cuadro que se acaba de ENSENAR (si llueve y en que segundo del round esta). No lee ni escribe la RAM del juego, no entra
//    en los estados guardados ni en lo que se envia por la red, y los cuadros que el online vuelve a emular no suenan (igual que la musica).
//  - Se suma al sonido del juego dentro del mismo bloque: respeta el volumen y el silencio, y en pausa no hay bloques, asi que calla.
//  - El bucle va en MP3 con un trozo de mas antes y despues: como el contenido es periodico, se corta por dentro justo la duracion del bucle y no queda hueco en la union.
#pragma once
#include <memory>
struct Sf2hdRainPcm { std::vector<short> loop, roll[4]; double loopVolume = 1, rollVolume[4] = { 1, 1, 1, 1 }; int rolls = 0, rate = 0; };
static std::mutex sfRainSoundMutex; static std::shared_ptr<const Sf2hdRainPcm> sfRainSoundNew; static std::atomic<bool> sfRainSoundFresh(false);      // lo deja el hilo que carga el escenario
// Cuando empieza el rayo numero n (segundos del round). El dibujo usa la misma cuenta.
float Sf2hdRainFlashAt(int n) { return n * 14 + 4.5f + sinf(n * 2.4f + 0.7f); }
// Lee un MP3 entero a 16 bits estereo en la frecuencia del juego.
static bool Sf2hdRainRead(const std::string& file, int hz, std::vector<short>& out)
{
	std::vector<BYTE> bytes; if (!readWhole(std::wstring(file.begin(), file.end()), bytes)) return false; const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED), mf = MFStartup(MF_VERSION, MFSTARTUP_LITE); bool ok = false;
	if (SUCCEEDED(mf)) {
		ComPtr<IStream> mem; mem.Attach(SHCreateMemStream(bytes.data(), (UINT)bytes.size())); ComPtr<IMFByteStream> bs; ComPtr<IMFSourceReader> reader;
		if (mem && SUCCEEDED(MFCreateMFByteStreamOnStream(mem.Get(), &bs))) { ComPtr<IMFAttributes> a; if (SUCCEEDED(bs.As(&a))) a->SetString(MF_BYTESTREAM_CONTENT_TYPE, L"audio/mpeg");
			if (SUCCEEDED(MFCreateSourceReaderFromByteStream(bs.Get(), nullptr, &reader))) { ComPtr<IMFMediaType> type; MFCreateMediaType(&type); type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio); type->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
				type->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, 2); type->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, hz); type->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16); type->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, 4); type->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, hz * 4);
				ok = SUCCEEDED(reader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_AUDIO_STREAM, nullptr, type.Get()));
				while (ok) { DWORD flags = 0; ComPtr<IMFSample> s; if (FAILED(reader->ReadSample(MF_SOURCE_READER_FIRST_AUDIO_STREAM, 0, nullptr, &flags, nullptr, &s)) || (flags & MF_SOURCE_READERF_ERROR)) { ok = false; break; }
					if (s) { ComPtr<IMFMediaBuffer> b; BYTE* p = nullptr; DWORD n = 0; if (SUCCEEDED(s->ConvertToContiguousBuffer(&b)) && SUCCEEDED(b->Lock(&p, nullptr, &n))) { out.insert(out.end(), (short*)p, (short*)p + n / 4 * 2); b->Unlock(); } }
					if ((flags & MF_SOURCE_READERF_ENDOFSTREAM) || out.size() > size_t(hz) * 240) break; } } }
	}
	if (SUCCEEDED(mf)) MFShutdown(); if (SUCCEEDED(co)) CoUninitialize(); return ok && !out.empty();
}
// Desde el hilo que carga el escenario. seconds = duracion exacta del bucle. Si un archivo falta, eso no suena y el juego sigue.
void Sf2hdRainSoundLoad(const std::string& loop, double seconds, double volume_, const std::string* rolls, const float* volumes, int n)
{
	const int hz = rate; if (hz <= 0) return; std::string key = std::to_string(hz) + "|" + loop + "|" + std::to_string(seconds) + "|" + std::to_string(volume_); for (int k = 0; k < n; ++k) key += "|" + rolls[k] + std::to_string(volumes[k]);
	static std::string had; { std::lock_guard<std::mutex> l(sfRainSoundMutex); if (key == had && sfRainSoundNew) return; had = key; }      // ya esta en memoria
	auto d = std::make_shared<Sf2hdRainPcm>(); d->rate = hz; d->loopVolume = volume_; std::vector<short> all; const size_t want = size_t(seconds * hz + 0.5) * 2;
	if (!Sf2hdRainRead(loop, hz, all) || all.size() < want + 2) Sf2hdVersusLog(("lluvia: no se lee el sonido " + loop).c_str()); else { const size_t from = (all.size() - want) / 4 * 2; d->loop.assign(all.begin() + from, all.begin() + from + want); }
	for (int k = 0; k < n && k < 4; ++k) { d->rollVolume[k] = volumes[k]; if (!Sf2hdRainRead(rolls[k], hz, d->roll[k])) Sf2hdVersusLog(("lluvia: no se lee el sonido " + rolls[k]).c_str()); d->rolls = k + 1; }
	std::lock_guard<std::mutex> l(sfRainSoundMutex); sfRainSoundNew = d; sfRainSoundFresh = true;
}
// Lo que suena: solo lo toca el hilo del juego.
static struct { std::shared_ptr<const Sf2hdRainPcm> data; bool on = false; int alive = 0, last = -1, roll = -1; float t = 0; double gain = 0; size_t at = 0, rollAt = 0; } sfRainSound;
// Una vez por cuadro ensenado: si llueve y el segundo del round.
void Sf2hdRainSoundFrame(bool rain, float t)
{
	auto& s = sfRainSound; s.on = rain; s.alive = rate * 35 / 100; if (!rain) return; if (t < s.t - 3) s.last = -1; s.t = t;
	const int n = t > 0 ? int(t / 14) : 0; if (n == s.last || n % 4 == 2 || !s.data || !s.data->rolls) return;      // de cada cuatro rayos, uno queda sin trueno
	const float due = Sf2hdRainFlashAt(n) + 0.25f + 0.6f * (0.5f + 0.5f * sinf(n * 1.9f)); if (t < due || t > due + 0.5f) return; s.last = n; s.roll = n % s.data->rolls; s.rollAt = 0;      // el retumbo crece solo: su golpe llega 1,7 s despues
}
// Se suma a lo ya mezclado (juego y musica). Entra y sale en medio segundo.
// Golpe de un letrero: la misma muestra que usa el juego para la caja de Guile, leida del chip de voz que ya esta en memoria (no viaja en ningun archivo nuestro). Se suma igual que la lluvia.
extern UINT8* CpsAd; extern UINT32 nCpsAdLen;
static struct { std::vector<short> pcm; int id = -1, hz = 0; double at = 0, volume = 0; bool on = false; } sfSignSound;
void Sf2hdSignSound(int sample, float volume)
{
	auto& s = sfSignSound; if (!CpsAd || nCpsAdLen < 0x400 || sample < 1 || sample > 127) return;
	if (s.id != sample) { static const signed char walk[8] = { -1, -1, -1, -1, 2, 4, 6, 8 }; const UINT8* h = CpsAd + sample * 8; const unsigned a = (h[0] << 16 | h[1] << 8 | h[2]) & 0x3ffff, z = (h[3] << 16 | h[4] << 8 | h[5]) & 0x3ffff; s.pcm.clear(); s.id = sample; int v = -2, k = 0;
		for (unsigned i = a; i <= z && i < nCpsAdLen; ++i) for (int e = 4; e >= 0; e -= 4) { const int n = CpsAd[i] >> e & 15, step = int(16.0 * pow(1.1, k)); int q = step / 8; if (n & 1) q += step / 4; if (n & 2) q += step / 2; if (n & 4) q += step; v = std::max(-2048, std::min(2047, v + (n & 8 ? -q : q))); k = std::max(0, std::min(48, k + walk[n & 7])); s.pcm.push_back(short(v)); } }
	s.at = 0; s.volume = volume * 4.8; s.on = !s.pcm.empty();      // 4,8: lo que suma FBNeo por esa voz a todo volumen
}
static void Sf2hdSignSoundMix(short* pcm, int samples)
{
	auto& s = sfSignSound; if (!s.on || rate <= 0) return; const double step = 7576.0 / rate; for (int i = 0; i < samples; ++i, s.at += step) { const size_t k = size_t(s.at); if (k + 1 >= s.pcm.size()) { s.on = false; return; } const double u = s.at - k, v = (s.pcm[k] * (1 - u) + s.pcm[k + 1] * u) * s.volume; for (int c = 0; c < 2; ++c) pcm[2 * i + c] = (short)std::max(-32768, std::min(32767, pcm[2 * i + c] + int(v))); }
}
static void Sf2hdRainSoundMix(short* pcm, int samples)
{
	Sf2hdSignSoundMix(pcm, samples);
	auto& s = sfRainSound; if (s.alive > 0) s.alive -= samples; else s.on = false;      // si deja de ensenarse el escenario, calla
	if (sfRainSoundFresh) { std::lock_guard<std::mutex> l(sfRainSoundMutex); s.data = sfRainSoundNew; s.at = 0; s.roll = -1; s.gain = 0; sfRainSoundFresh = false; }
	const auto* d = s.data.get(); if (!d || d->rate != rate || (!s.on && s.gain <= 0)) return; const double step = 1.0 / (0.5 * rate); const auto* r = s.roll >= 0 ? &d->roll[s.roll] : nullptr;
	for (int i = 0; i < samples; ++i) { s.gain = std::max(0.0, std::min(1.0, s.gain + (s.on ? step : -step))); if (s.gain <= 0) { if (!s.on) break; continue; }
		for (int c = 0; c < 2; ++c) { double v = 0; if (!d->loop.empty()) v += d->loop[s.at + c] * d->loopVolume; if (r && s.rollAt + 1 < r->size()) v += (*r)[s.rollAt + c] * d->rollVolume[s.roll]; const int q = pcm[2 * i + c] + int(v * s.gain); pcm[2 * i + c] = (short)std::max(-32768, std::min(32767, q)); }
		if (!d->loop.empty()) s.at = (s.at + 2) % d->loop.size(); if (r) { s.rollAt += 2; if (s.rollAt + 1 >= r->size()) { r = nullptr; s.roll = -1; } } }
	if (!s.on && s.gain <= 0) { s.roll = -1; s.last = -1; s.at = 0; s.t = 0; }      // siguiente vez, desde el principio
}
