// MUSICA PROPIA (1.0.7): el jugador elige una carpeta suya y el juego toma de ahi un MP3 por escenario: Stage-Ryu.mp3, Stage-Ken.mp3...
// Lo usan el menu (lista de nombres con marca) y el motor (que cancion abre). Los tres jefes que cambian de nombre segun el pais van con el neutral:
// Boxer = Balrog, Claw = Vega, Dictator = M. Bison. sf2hd.ini: music_custom=0|1 y music_folder=<ruta en UTF-8>.
#pragma once
#include <windows.h>
#include <string>
struct SfPropia { int id; const wchar_t *nombre, *quien; };		// id = cancion del programa de sonido del juego
static const SfPropia kSfPropia[12] = { { 1, L"Stage-Ryu.mp3", L"" }, { 4, L"Stage-Ken.mp3", L"" }, { 6, L"Stage-Chun-Li.mp3", L"" }, { 5, L"Stage-Guile.mp3", L"" }, { 3, L"Stage-Blanka.mp3", L"" }, { 2, L"Stage-Honda.mp3", L"" },
	{ 8, L"Stage-Dhalsim.mp3", L"" }, { 7, L"Stage-Zangief.mp3", L"" }, { 9, L"Stage-Boxer.mp3", L"Balrog" }, { 10, L"Stage-Claw.mp3", L"Vega" }, { 11, L"Stage-Sagat.mp3", L"" }, { 12, L"Stage-Dictator.mp3", L"M. Bison" } };
// Sin contar mayusculas, espacios, guiones ni un ".mp3" repetido (Windows esconde la extension y es facil escribirla dos veces)
static std::wstring SfPropiaClave(const wchar_t* f)
{
	std::wstring s; for (; *f; ++f) if (*f != L' ' && *f != L'-' && *f != L'_') s += (wchar_t)(*f >= L'A' && *f <= L'Z' ? *f + 32 : *f);
	bool mp3 = false; while (s.size() > 4 && s.compare(s.size() - 4, 4, L".mp3") == 0) { s.resize(s.size() - 4); mp3 = true; } return mp3 ? s : L"";
}
static int SfPropiaCual(const wchar_t* f)		// 0..11 o -1
{
	static const struct { const wchar_t* s; int i; } otros[] = { { L"stageehonda", 5 }, { L"stagee.honda", 5 }, { L"stageboxeador", 8 }, { L"stagegarra", 9 }, { L"stagedictador", 11 } };
	const std::wstring s = SfPropiaClave(f); if (s.empty()) return -1;
	for (int i = 0; i < 12; ++i) if (s == SfPropiaClave(kSfPropia[i].nombre)) return i;
	for (auto& o : otros) if (s == o.s) return o.i;
	return -1;
}
static int SfPropiaMira(const std::wstring& dir, std::wstring (&ruta)[12])		// cuantas hay; ruta[i] vacia = falta
{
	for (auto& r : ruta) r.clear(); int n = 0; if (dir.empty()) return 0;
	WIN32_FIND_DATAW d; HANDLE h = FindFirstFileW((dir + L"\\*.mp3").c_str(), &d); if (h == INVALID_HANDLE_VALUE) return 0;
	do { if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue; const int i = SfPropiaCual(d.cFileName); if (i >= 0 && ruta[i].empty()) { ruta[i] = dir + L"\\" + d.cFileName; ++n; } } while (FindNextFileW(h, &d));
	FindClose(h); return n;
}
static std::wstring SfDeUtf8(const std::string& s) { int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0); std::wstring w(n, 0); if (n) MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n); return w; }
static std::string SfAUtf8(const std::wstring& w) { int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr); std::string s(n, 0); if (n) WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &s[0], n, nullptr, nullptr); return s; }
