// ---- SF2HD: MENU DE PAUSA. Se incluye una sola vez, desde burner/win32/run.cpp, tras sf2hd_versus.h, sf2hd_volver.h, sf2hd_training.h y
// sf2hd_azar.h (usa sus ayudantes). El dibujo esta en sf2hd_pausa_draw.h.
// GESTO: mantener START 1 s de reloj (P1 o P2) abre el menu; en una partida en red, 2 s (hay mandos Bluetooth que se apagan a los 3 s) y solo con los controles del jugador 1, que son los que
// se usan en red. Hasta entonces START llega al juego como siempre. Despues hay que soltarlo para que vuelva a contar.
// SIN RED la emulacion se detiene (PausaCongela, en RunIdle): ni cuadros, ni musica, ni efectos. Al cerrar espera a que se suelte todo, y lo que
// siga pulsado se tapa hasta que se suelte: nada de lo pulsado en el menu llega al juego.
// EN RED (kNetGame) no se detiene nada: el menu es un dibujo encima y las entradas LOCALES van en neutro (PausaFiltra) antes de entregarse a
// GGPO, igual que si el jugador soltara los controles. No escribe RAM, estados, red ni reloj, y nada de lo que hace espera a nadie: las teclas
// nuevas se guardan en un hilo aparte.
// MODO ENTRENAMIENTO: START ya hacia algo en los guiones de Ulgrot (un toque carga la posicion guardada, dos la guardan...). Alli, START solo,
// se entrega como toque al SOLTARLO; si se llega a 1 s abre el menu y los guiones no lo ven. START con otra cosa pasa tal cual.
// Con uno de sus menus en pantalla START pasa tal cual y este menu no se abre: nunca hay dos a la vez.
#include "sf2hd_pausa_ui.h"
#include <vector>
#include <string>
int Sf2hdCycleView(); int Sf2hdWideWanted(); int Sf2hdOriginalView(); int Sf2hdMenuIsOpen();
INT32 Sf2hdInputSwitch(INT32 nCode); INT32 InputFind(const INT32 nFlags);
enum { PA_ARR = 1, PA_ABA = 2, PA_IZQ = 4, PA_DER = 8, PA_OK = 16, PA_VUELVE = 32, PA_START = 64 };
enum { PAUSA_SOLO = 1000, PAUSA_RED = 2000 };		// milisegundos con START mantenido
static struct {
	Sf2hdPausaUi ui; struct GameInp* gi; UINT32 n;		// tabla viva de controles que se conoce
	int idx[2][12]; UINT8* dig[96]; bool tapado[96]; int digs;		// casilla de cada accion y todas las entradas digitales del juego
	unsigned tic, cuenta, tCierra, tRep, tSuelta; bool visto, agotado, soltar, tapa, cerrado, nuevas, tragada[256]; int antes, rep, redibuja;
	int fase, codigo; unsigned desde, inicio;		// captura de una tecla (las mismas fases que el lanzador)
	int dif, toque;		// START diferido del entrenamiento
} Pa = {};
static bool PausaRed() { return kNetGame != 0; }
static void PausaNombres(); static void PausaMapa(); static int PausaCodigo(int p, int k);
const Sf2hdPausaUi* Sf2hdPausaGetUi()
{
	static const char* prueba = getenv("SF2HD_TEST_PAUSA");		// solo pruebas: dibuja cada panel sin abrirlo (el cuadro decide cual; "red" = el de las partidas en red)
	if (prueba && bDrvOkay && nCurrentFrame > 2200) { static Sf2hdPausaUi cu; PausaMapa(); PausaNombres(); cu = Pa.ui; cu.modo = nCurrentFrame / 10 % 4; cu.red = !strcmp(prueba, "red"); cu.vel = cu.red ? -1 : VelNivel(); cu.sel = cu.red ? 0 : 4; cu.cols = cu.red ? 1 : 2; cu.alMenu = 1; cu.mando = PausaCodigo(0, 10) >= 0x4000; return &cu; }		// copia: con el modo puesto en Pa el juego se para
	return &Pa.ui;
}
static bool PausaCongela() { return bDrvOkay && !PausaRed() && (Pa.ui.modo || Pa.soltar); }
int Sf2hdPausaCongelada() { return PausaCongela() ? 1 : 0; }

static void PausaMapa()		// que casilla de GameInp es cada accion; se rehace si cambia de juego
{
	if (Pa.gi == GameInp && Pa.n == nGameInpCount) return;
	Pa.gi = GameInp; Pa.n = nGameInpCount; Pa.digs = 0; Pa.ui.modo = 0; Pa.soltar = Pa.tapa = false; Pa.dif = Pa.toque = 0; memset(Pa.tapado, 0, sizeof(Pa.tapado));
	for (int p = 0; p < 2; p++) for (int k = 0; k < 12; k++) Pa.idx[p][k] = -1;
	struct BurnInputInfo bii;
	for (UINT32 i = 0; i < nGameInpCount; i++) {
		memset(&bii, 0, sizeof(bii)); if (BurnDrvGetInputInfo(&bii, i) || bii.szName == NULL) continue;
		if (bii.nType == BIT_DIGITAL && GameInp[i].Input.pVal && Pa.digs < 96) Pa.dig[Pa.digs++] = GameInp[i].Input.pVal;
		for (int p = 0; p < 2; p++) for (int k = 0; k < 12; k++) { char want[32]; sprintf(want, "P%d %s", p + 1, kVsIn[k]); if (!strcmp(bii.szName, want)) Pa.idx[p][k] = int(i); }
	}
}
static int PausaCodigo(int p, int k) { const int i = Pa.idx[p][k]; return i >= 0 && GameInp[i].nInput == GIT_SWITCH && GameInp[i].Input.Switch.nCode ? GameInp[i].Input.Switch.nCode : -1; }
static bool PausaCambio() { const bool r = Pa.nuevas; Pa.nuevas = false; return r; }		// para quien guarde una copia de las teclas
static bool PausaPulsa(int code) { return code > 0 && Sf2hdInputSwitch(code) != 0; }

// ---- nombre visible de una tecla o boton (como el lanzador: ctl::Nombre y KeyLabel)
static std::wstring PausaCon(SfTxt t, const wchar_t* s) { wchar_t b[64]; _snwprintf(b, 63, SfT(t), s); b[63] = 0; return b; }
static std::wstring PausaNombre(int code)
{
	if (code <= 0) return SfT(SFT_PA_NADA);
	wchar_t n[16];
	if (code >= 0x4000 && code < 0x8000) {
		static const wchar_t* const eje[4] = { L"\x2190", L"\x2192", L"\x2191", L"\x2193" };		// izquierda, derecha, arriba, abajo
		const int m = (code >> 8) & 0x3f, s = code & 0xff; std::wstring r;
		if (m) { _snwprintf(n, 15, L"%d", m + 1); n[15] = 0; r = PausaCon(SFT_PA_MANDO, n) + L" \x00b7 "; }
		if (s < 4) return r + PausaCon(SFT_PA_PALANCA, eje[s]);
		if (s < 0x10) { _snwprintf(n, 15, L"%d %c", (s >> 1) + 1, s & 1 ? L'+' : L'-'); n[15] = 0; return r + PausaCon(SFT_PA_EJE, n); }
		if (s < 0x20) { const int c = (s - 0x10) >> 2; if (c) _snwprintf(n, 15, L"%d %s", c + 1, eje[s & 3]); else _snwprintf(n, 15, L"%s", eje[s & 3]); n[15] = 0; return r + PausaCon(SFT_PA_CRUCETA, n); }
		if (s >= 0x80) { _snwprintf(n, 15, L"%d", s - 0x7f); n[15] = 0; return r + PausaCon(SFT_PA_BOTON, n); }
	}
	static const struct { short dik; wchar_t c[2]; } num[] = { { 0x52, L"0" }, { 0x4f, L"1" }, { 0x50, L"2" }, { 0x51, L"3" }, { 0x4b, L"4" }, { 0x4c, L"5" }, { 0x4d, L"6" }, { 0x47, L"7" }, { 0x48, L"8" }, { 0x49, L"9" },
		{ 0x4e, L"+" }, { 0x4a, L"-" }, { 0x37, L"*" }, { 0xb5, L"/" }, { 0x53, L"." }, { 0x8d, L"=" } };
	static const struct { short dik, t; } fija[] = { { 0x39, 0 }, { 0x1c, 1 }, { 0x0f, 2 }, { 0x0e, 3 }, { 0x01, 4 }, { 0x2a, 5 }, { 0x36, 6 }, { 0x1d, 7 }, { 0x9d, 8 }, { 0x38, 9 }, { 0xb8, 10 }, { 0x3a, 11 }, { 0x45, 12 }, { 0x46, 13 },
		{ 0xd2, 14 }, { 0xd3, 15 }, { 0xc7, 16 }, { 0xcf, 17 }, { 0xc9, 18 }, { 0xd1, 19 }, { 0xdb, 20 }, { 0xdc, 21 }, { 0xdd, 22 }, { 0xb7, 23 }, { 0xc5, 24 } };		// el orden de las filas SFT_PA_TECLAS
	switch (code) { case 0xc8: return L"\x2191"; case 0xd0: return L"\x2193"; case 0xcb: return L"\x2190"; case 0xcd: return L"\x2192"; case 0x9c: return PausaCon(SFT_PA_NUM, L"Enter"); case 0x57: return L"F11"; case 0x58: return L"F12"; }
	for (int i = 0; i < int(sizeof(num) / sizeof(num[0])); i++) if (num[i].dik == code) return PausaCon(SFT_PA_NUM, num[i].c);
	for (int i = 0; i < int(sizeof(fija) / sizeof(fija[0])); i++) if (fija[i].dik == code) return SfT(SfTxt(SFT_PA_TECLAS + fija[i].t));
	if (code >= 0x3b && code <= 0x44) { _snwprintf(n, 15, L"F%d", code - 0x3a); n[15] = 0; return n; }
	if (code < 0x100) {
		HKL kl = GetKeyboardLayout(0); const UINT vk = MapVirtualKeyExW(code < 0x80 ? code : (0xe000 | (code & 0x7f)), MAPVK_VSC_TO_VK_EX, kl), ch = vk ? MapVirtualKeyExW(vk, MAPVK_VK_TO_CHAR, kl) & 0x7fffffff : 0;
		if (ch > 32) { wchar_t c[2] = { wchar_t(ch), 0 }; CharUpperBuffW(c, 1); return c; }
		wchar_t b[40] = {}; if (GetKeyNameTextW((LONG(code & 0x7f) << 16) | (code & 0x80 ? 1L << 24 : 0), b, 40) > 0) return b;
	}
	_snwprintf(n, 15, L"%d", code); n[15] = 0; return PausaCon(SFT_PA_TECLA, n);
}
const wchar_t* Sf2hdPausaBoton(int k)
{
	static wchar_t n[2][40]; static int i = 0; if (!bDrvOkay || GameInp == NULL) return L""; PausaMapa(); i ^= 1;
	const int p = PausaCodigo(0, k) < 0x4000 && PausaCodigo(1, k) >= 0x4000 ? 1 : 0; wcsncpy(n[i], PausaNombre(PausaCodigo(p, k)).c_str(), 39); n[i][39] = 0; return n[i];
}
static void PausaNombres() { for (int p = 0; p < 2; p++) for (int k = 0; k < 12; k++) { wcsncpy(Pa.ui.nombre[p][k], PausaNombre(PausaCodigo(p, k)).c_str(), 39); Pa.ui.nombre[p][k][39] = 0; } }

// ---- guardar. En un hilo aparte: el disco puede tardar y aqui no se espera a nadie. Cada archivo se escribe al lado y se cambia entero.
// config\games\sf2ce.ini: solo cambian las lineas de las acciones distintas (el mismo archivo que leen y escriben el emulador al salir y el
// lanzador). sf2hd\sf2hd.ini: solo la linea view=, que es de donde sale la vista al abrir el juego, y la misma proporcion en lanzador.ini.
static struct { CRITICAL_SECTION cs; bool lista, mapaPend, vistaPend, velPend, corre; int codigo[2][12], vista, vel; std::wstring mapa, sf2hd; HANDLE hilo; } PaG = {};
static bool PausaLeeArchivo(const std::wstring& ruta, std::string& t)
{
	FILE* f = _wfopen(ruta.c_str(), L"rb"); if (!f) return false;
	t.clear(); char b[4096]; size_t n; while ((n = fread(b, 1, sizeof(b), f)) > 0) t.append(b, n); const bool ok = !ferror(f); fclose(f); return ok;
}
static bool PausaEscribe(const std::wstring& ruta, const std::string& t)
{
	const std::wstring tmp = ruta + L".tmp"; HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL); if (h == INVALID_HANDLE_VALUE) return false;
	DWORD n = 0; bool ok = WriteFile(h, t.data(), DWORD(t.size()), &n, NULL) && n == t.size(); CloseHandle(h);
	if (!ok || !MoveFileExW(tmp.c_str(), ruta.c_str(), MOVEFILE_REPLACE_EXISTING)) { DeleteFileW(tmp.c_str()); return false; }
	return true;
}
static bool PausaEscribeMapa(const std::wstring& ruta, const int (*codigo)[12])		// lineas:  input  "P1 Up"  switch 0xC8
{
	std::string t, s; if (!PausaLeeArchivo(ruta, t)) return false;
	for (size_t p = 0; p < t.size();) {
		size_t e = t.find('\n', p); if (e == std::string::npos) e = t.size(); else ++e;
		std::string l = t.substr(p, e - p); p = e; size_t a = l.find('"'), b = a == std::string::npos ? a : l.find('"', a + 1); const size_t i = l.find_first_not_of(" \t");
		if (b != std::string::npos && i != std::string::npos && !l.compare(i, 5, "input") && b - a > 4 && l[a + 1] == 'P' && (l[a + 2] == '1' || l[a + 2] == '2') && l[a + 3] == ' ')
			for (int k = 0; k < 12; k++) if (!l.compare(a + 4, b - a - 4, kVsIn[k])) {
				const int c = codigo[l[a + 2] - '1'][k]; const size_t v = l.find_first_not_of(" \t", b + 1); size_t f = l.find_last_not_of(" \t\r\n"); if (v == std::string::npos) break;
				int antes = -1; if (!l.compare(v, 6, "switch")) antes = int(strtol(l.c_str() + v + 6, NULL, 0)); else if (c < 0) break;		// lo que no es una tecla solo se cambia si ahora lo es
				if (antes != c) { char n[24]; if (c < 0) strcpy(n, "undefined"); else sprintf(n, "switch 0x%.2X", unsigned(c)); l.replace(v, f + 1 - v, n); } break;
			}
		s += l;
	}
	return s == t || PausaEscribe(ruta, s);
}
static bool PausaEscribeVista(const std::wstring& ruta, int vista)
{
	std::string t, s, quiere = vista ? "view=1" : "view=0"; bool hecho = false; if (!PausaLeeArchivo(ruta, t)) return false;
	for (size_t p = 0; p < t.size();) { size_t e = t.find('\n', p); if (e == std::string::npos) e = t.size(); else ++e; const std::string l = t.substr(p, e - p); p = e; if (!l.compare(0, 5, "view=")) { s += quiere + l.substr(l.find_last_not_of("\r\n") + 1); hecho = true; } else s += l; }
	if (!hecho) { if (!s.empty() && s[s.size() - 1] != '\n') s += "\r\n"; s += quiere + "\r\n"; }
	return s == t || PausaEscribe(ruta, s);
}
static void PausaLanzador(int vista)		// SF2HD.exe pone al abrirse la proporcion que tiene apuntada (graficos=estilo,luz,ancho): se le apunta la nueva
{
	const std::wstring ini = PaG.sf2hd.substr(0, PaG.sf2hd.find_last_of(L'\\') + 1) + L"lanzador\\lanzador.ini"; if (GetFileAttributesW(ini.c_str()) == INVALID_FILE_ATTRIBUTES) return;
	wchar_t v[32] = L""; GetPrivateProfileStringW(L"lanzador", L"graficos", L"", v, 32, ini.c_str()); int e = 0, l = 1, a = -1; if (swscanf(v, L"%d,%d,%d", &e, &l, &a) != 3) { e = 0; l = 1; a = -1; }
	if (a == vista) return; _snwprintf(v, 31, L"%d,%d,%d", e, l, vista); v[31] = 0; WritePrivateProfileStringW(L"lanzador", L"graficos", v, ini.c_str()); WritePrivateProfileStringW(L"lanzador", L"pantalla_ancha", vista ? L"1" : L"0", ini.c_str());
}
static void PausaLanzadorVel(int vel)
{
	const std::wstring ini = PaG.sf2hd.substr(0, PaG.sf2hd.find_last_of(L'\\') + 1) + L"lanzador\\lanzador.ini"; wchar_t v[8]; _snwprintf(v, 7, L"%d", vel); v[7] = 0; WritePrivateProfileStringW(L"lanzador", L"velocidad", v, ini.c_str());
}
static DWORD WINAPI PausaHilo(LPVOID)
{
	for (;;) {
		EnterCriticalSection(&PaG.cs); const bool m = PaG.mapaPend, v = PaG.vistaPend, ve = PaG.velPend; PaG.mapaPend = PaG.vistaPend = PaG.velPend = false; const int vel = PaG.vel; int c[2][12]; memcpy(c, PaG.codigo, sizeof(c)); const int vista = PaG.vista; if (!m && !v && !ve) PaG.corre = false; LeaveCriticalSection(&PaG.cs);
		if (!m && !v && !ve) return 0;
		if (ve) PausaLanzadorVel(vel);
		if (m) PausaEscribeMapa(PaG.mapa, c); if (v) { PausaEscribeVista(PaG.sf2hd, vista); PausaLanzador(vista); }
	}
}
static void PausaGuarda(bool mapa, int vista, int vel = -1)		// vista: 0, 1 o -1 (no se toca); vel: 0..5 o -1
{
	if (!PaG.lista) { PaG.lista = true; InitializeCriticalSection(&PaG.cs); wchar_t r[MAX_PATH];		// las rutas, una vez y completas: los guiones cambian la carpeta actual un momento
		if (GetFullPathNameW(L"config\\games\\sf2ce.ini", MAX_PATH, r, NULL)) PaG.mapa = r; if (GetFullPathNameW(L"sf2hd\\sf2hd.ini", MAX_PATH, r, NULL)) PaG.sf2hd = r; }
	if (mapa && !PausaRed() && GetFileAttributesW(PaG.mapa.c_str()) == INVALID_FILE_ATTRIBUTES) ConfigGameSave(true);		// aun no hay archivo: el emulador lo escribe entero (en red lo hara al salir)
	EnterCriticalSection(&PaG.cs);
	if (mapa) { for (int p = 0; p < 2; p++) for (int k = 0; k < 12; k++) PaG.codigo[p][k] = PausaCodigo(p, k); PaG.mapaPend = true; } if (vista >= 0) { PaG.vista = vista; PaG.vistaPend = true; } if (vel >= 0) { PaG.vel = vel; PaG.velPend = true; }
	const bool nuevo = !PaG.corre; PaG.corre = true; LeaveCriticalSection(&PaG.cs);
	if (nuevo) { if (PaG.hilo) CloseHandle(PaG.hilo); PaG.hilo = CreateThread(NULL, 0, PausaHilo, NULL, 0, NULL); if (!PaG.hilo) PausaHilo(NULL); }
}
static void PausaFin() { if (PaG.hilo) { WaitForSingleObject(PaG.hilo, 1500); CloseHandle(PaG.hilo); PaG.hilo = NULL; } }		// al cerrar el juego: que acabe de guardar

// ---- abrir, cerrar y acciones
static int PausaLee()		// lo que manda en el menu: teclas fijas y los controles de los jugadores
{
	static const short fija[][2] = { { 0xc8, PA_ARR }, { 0xd0, PA_ABA }, { 0xcb, PA_IZQ }, { 0xcd, PA_DER }, { 0x1c, PA_OK }, { 0x9c, PA_OK }, { 0x01, PA_VUELVE } };
	static const short pad[][2] = { { 0, PA_ARR }, { 1, PA_ABA }, { 2, PA_IZQ }, { 3, PA_DER }, { 7, PA_OK }, { 8, PA_VUELVE }, { 10, PA_START } };
	int s = 0; const bool alt = PausaPulsa(0x38) || PausaPulsa(0xb8);
	for (int i = 0; i < 7; i++) if (PausaPulsa(fija[i][0]) && !(alt && fija[i][1] == PA_OK)) s |= fija[i][1];		// Alt+Intro es pantalla completa
	for (int p = 0; p < (PausaRed() ? 1 : 2); p++) for (int i = 0; i < 7; i++) {
		const int c = PausaCodigo(p, pad[i][0]); bool es = false; for (int j = 0; j < 7; j++) if (fija[j][0] == c) es = true;		// una tecla fija manda sobre lo que tenga asignado
		if (!es && PausaPulsa(c)) s |= pad[i][1];
	}
	return s;
}
static bool PausaAlgo() { if (PausaLee()) return true; for (int p = 0; p < 2; p++) for (int k = 0; k < 12; k++) if (PausaPulsa(PausaCodigo(p, k))) return true; return false; }
static int PausaVistaHoy() { return Sf2hdWideWanted() ? 1 : Sf2hdOriginalView() ? 2 : 0; }
static void PausaAbre(unsigned ahora)
{
	Sf2hdPausaUi& u = Pa.ui; u.red = PausaRed(); u.modo = 1; u.previo = u.sel = u.si = u.espera = u.col = u.fila = 0; u.cols = u.red ? 1 : 2; u.vista = PausaVistaHoy(); u.vel = VelPermitida() ? VelNivel() : -1; u.tAbre = u.ahora = ahora; u.cambio[0] = u.cambio[1] = -1;
	u.alMenu = !u.red && VolverPide(0) == 1; Pa.antes = ~0; Pa.rep = 0; Pa.redibuja = 0; Pa.agotado = true; Pa.dif = Pa.toque = 0; PausaNombres();
	u.quien = !PausaPulsa(PausaCodigo(0, 10)) && (PausaPulsa(PausaCodigo(1, 10)) || PausaCodigo(1, 10) >= 0x4000 && PausaCodigo(0, 10) < 0x4000) && !u.red ? 1 : 0; u.mando = PausaCodigo(u.quien, 10) >= 0x4000;
	VsLog("sf2hd pausa: abierta en el cuadro %u tras %u ms (red=%d)", (unsigned)nCurrentFrame, Pa.cuenta, u.red);
}
static void PausaCierra(unsigned ahora)
{
	Pa.ui.modo = Pa.ui.espera = 0; Pa.tCierra = ahora; Pa.cerrado = true; Pa.soltar = !PausaRed(); Pa.tapa = true; Pa.agotado = true;
	VsLog("sf2hd pausa: cerrada en el cuadro %u", (unsigned)nCurrentFrame);
}
static void PausaVista()		// 16:9 <-> 4:3 con lo mismo que Alt+F11, que da la vuelta por 4:3, 16:9 y original
{
	const int v = PausaVistaHoy(), pasos = v == 0 ? 1 : 2; int r = -1; for (int i = 0; i < pasos; i++) r = Sf2hdCycleView();
	if (r < 0) return;
	Pa.ui.vista = r; Pa.redibuja = 28; if (r < 2) PausaGuarda(false, r);		// 24 cuadros dura el paso de una a otra
}
static void PausaVel(int n) { if (n == nVelNivel) return; nVelNivel = Pa.ui.vel = n; PausaGuarda(false, -1, n); VsLog("sf2hd pausa: velocidad %d %%", kVelPct[n]); }		// la aplica VelTick
static void PausaPon(int p, int k, int code) { const int i = Pa.idx[p][k]; if (i < 0) return; if (code > 0) { GameInp[i].nInput = GIT_SWITCH; GameInp[i].Input.Switch.nCode = UINT16(code); } else GameInp[i].nInput = 0; }
static void PausaAsigna(int p, int k, int code, unsigned ahora)
{
	const int viejo = PausaCodigo(p, k); Pa.ui.cambio[0] = p * 12 + k; Pa.ui.cambio[1] = -1; Pa.ui.tCambio = ahora; if (code == viejo || Pa.idx[p][k] < 0) return;
	for (int j = 0; j < 12; j++) if (j != k && PausaCodigo(p, j) == code) { PausaPon(p, j, viejo); Pa.ui.cambio[1] = p * 12 + j; }		// ya la usaba otra accion suya: se intercambian
	PausaPon(p, k, code); GameInpCheckLeftAlt(); Pa.nuevas = true; PausaNombres(); PausaGuarda(true, -1);
	VsLog("sf2hd pausa: P%d %s = 0x%02X (antes 0x%02X)%s", p + 1, kVsIn[k], code, viejo & 0xffff, Pa.ui.cambio[1] >= 0 ? ", intercambiada" : "");
}
static void PausaCaptura(unsigned ahora)		// un paso por cuadro: 0 espera a que se suelte todo, 1 espera la tecla, 2 espera a que se suelte. Nunca bloquea
{
	int hay = -1; if (Pa.fase == 0 && ahora - Pa.desde < 150) InputFind(2); else { hay = InputFind(4); if (hay >= 0x8000) hay = -1; }		// 2: posicion de reposo de los ejes. El raton no cuenta
	int listo = 0;
	if (hay == 0x01 || (Pa.fase < 2 && ahora - Pa.inicio > 10000)) listo = -1;		// Esc, o diez segundos sin pulsar nada (quien juega con mando no tiene Esc)
	else if (Pa.fase == 0) { if (hay < 0 && ahora - Pa.desde >= 150) Pa.fase = 1; }
	else if (Pa.fase == 1) { if (hay >= 0) { Pa.codigo = hay; Pa.fase = 2; Pa.desde = ahora; } }
	else if (hay < 0 || ahora - Pa.desde >= 2000) listo = 1;
	if (!listo) return;
	Pa.ui.espera = 0; Pa.antes = ~0; Pa.rep = 0; if (listo > 0) PausaAsigna(Pa.ui.col, Pa.ui.fila, Pa.codigo, ahora);
}
static void PausaMenu(unsigned ahora)
{
	Sf2hdPausaUi& u = Pa.ui; if (u.espera) { PausaCaptura(ahora); return; }
	const int hay = PausaLee(); int pulsa = hay & ~Pa.antes; Pa.antes = hay;
	if (pulsa & (PA_ARR | PA_ABA)) { Pa.rep = pulsa & (PA_ARR | PA_ABA); Pa.tRep = ahora + 350; }
	else if (Pa.rep && (hay & Pa.rep) == Pa.rep) { if (int(ahora - Pa.tRep) >= 0) { pulsa |= Pa.rep; Pa.tRep = ahora + 90; } } else Pa.rep = 0;
	const int dy = (pulsa & PA_ABA ? 1 : 0) - (pulsa & PA_ARR ? 1 : 0), dx = (pulsa & PA_DER ? 1 : 0) - (pulsa & PA_IZQ ? 1 : 0); const bool ok = (pulsa & PA_OK) != 0, vuelve = !ok && (pulsa & PA_VUELVE) != 0;
	if (pulsa & PA_START) { PausaCierra(ahora); return; }
	if (u.modo == 1) {
		if (vuelve) { PausaCierra(ahora); return; }
		{ const int n = Sf2hdPausaFilas(&u); int i = 0; for (int j = 0; j < n; j++) if (Sf2hdPausaFila(&u, j) == u.sel) i = j; u.sel = Sf2hdPausaFila(&u, (i + dy + n) % n); }
		if (u.sel == 1 && !dy && (dx || ok)) PausaVista();
		else if (u.sel == 4 && !dy && (dx || ok)) PausaVel(dx ? max(0, min(5, u.vel + dx)) : (u.vel + 1) % 6);		// Aceptar da la vuelta; las flechas paran en los extremos
		else if (ok && u.sel == 0) PausaCierra(ahora);
		else if (ok && u.sel == 2) { u.modo = 2; u.col = u.fila = 0; u.cambio[0] = u.cambio[1] = -1; }
		else if (ok && u.sel == 3) { u.modo = 3; u.si = 0; }
	} else if (u.modo == 2) {
		if (vuelve) { u.modo = 1; return; }
		u.fila = (u.fila + dy + 12) % 12; if (dx) u.col = (u.col + dx + u.cols) % u.cols;
		if (ok) { u.espera = 1; u.tEspera = ahora; Pa.fase = 0; Pa.codigo = -1; Pa.desde = Pa.inicio = ahora; }
	} else {
		if (vuelve || (ok && !u.si)) { u.modo = 1; return; }
		if (dx || dy) u.si = !u.si;
		else if (ok) { VsLog("sf2hd pausa: salir (menu=%d, red=%d)", u.alMenu, u.red); PostMessage(hScrnWnd, WM_CLOSE, 0, 0); }
	}
}
static bool PausaMenuLua()		// uno de los menus de Ulgrot esta en pantalla: START es suyo (lo cierra o confirma) y aqui no cuenta
{
	const SfLuaList* l = Sf2hdTrainingOn() ? Sf2hdLuaList() : NULL; if (l) for (size_t i = 0; i < l->cmd.size(); i++) if (l->cmd[i].kind == SLK_PANEL || l->cmd[i].kind == SLK_CABECERA) return true; return false;
}
static bool PausaPuede()		// se puede abrir ahora
{
	return nVidSelect == 4 && nReplayStatus != 2 && !kNetSpectator && !bEditActive && !Sf2hdVersusBooting() && !Sf2hdVersusStageOpen() && !Sf2hdMenuIsOpen() && !(Tr.state == 1 && Tr.ui.card) && !strcmp(BurnDrvGetTextA(DRV_NAME), "sf2ce");
}
static void PausaTick()		// una vez por cuadro dibujado, tambien con la emulacion detenida
{
	if (!bDrvOkay || GameInp == NULL) { Pa.ui.modo = 0; Pa.soltar = false; return; }
	PausaMapa(); const unsigned ahora = timeGetTime(); unsigned dt = ahora - Pa.tic; if (dt > 100) dt = 100; Pa.tic = ahora; Pa.ui.ahora = ahora;		// una carga o un tiron no cuentan como tiempo pulsado
	if (Pa.ui.modo) {
		if (Pa.ui.red != int(PausaRed())) { Pa.ui.red = PausaRed(); Pa.ui.cols = Pa.ui.red ? 1 : 2; Pa.ui.col = 0; }
		Pa.ui.vel = VelPermitida() ? VelNivel() : -1; if (Pa.ui.vel < 0 && Pa.ui.sel == 4) Pa.ui.sel = 0;		// la partida en red se acabo con el menu abierto
		PausaMenu(ahora); Pa.ui.vista = PausaVistaHoy();
	}
	else if (Pa.soltar && (!PausaAlgo() || ahora - Pa.tCierra > 1000)) Pa.soltar = false;		// lo que siga pulsado lo tapa PausaFiltra
	if (Pa.redibuja > 0) { Pa.redibuja--; if (PausaCongela() || bRunPause) VidRedraw(); }		// con el juego detenido, el paso de una vista a otra se ve igual: un cuadro cada vez
	const bool red = PausaRed(); bool start = PausaPulsa(PausaCodigo(0, 10)) || (!red && PausaPulsa(PausaCodigo(1, 10)));
	if (start && !red && Sf2hdTrainingOn()) for (int k = 0; k < 12; k++) if (k != 10 && PausaPulsa(PausaCodigo(0, k))) start = false;		// entrenamiento: START con una direccion es colocar a los personajes
	if (Pa.ui.modo) return;
	if (!start) { Pa.visto = Pa.agotado = false; Pa.cuenta = 0; Pa.ui.previo = 0; return; }
	if (Sf2hdVersusStageOpen() || Sf2hdMenuIsOpen() || (!red && PausaMenuLua())) Pa.agotado = true;		// ese START era de otra pantalla: hay que soltarlo
	if (Pa.agotado) return;
	if (!PausaPuede()) { Pa.visto = false; Pa.cuenta = 0; return; }
	if (!Pa.visto) { Pa.visto = true; return; }
	Pa.cuenta += dt; Pa.ui.previo = Pa.cuenta > 300; Pa.ui.red = red;
	if (Pa.cuenta >= unsigned(red ? PAUSA_RED : PAUSA_SOLO)) PausaAbre(ahora);
}

// Justo despues de leer los controles del cuadro y antes de que los vean la red, la grabacion, los guiones y el juego. Solo puede SOLTAR
// entradas locales (y, en el entrenamiento, retrasar START).
static void PausaFiltra()
{
	if (GameInp == NULL) return; PausaMapa();
	if (Pa.ui.modo) { for (int i = 0; i < Pa.digs; i++) *Pa.dig[i] = 0; return; }		// en red, con el menu abierto: controles en neutro
	if (Pa.tapa) { Pa.tapa = false; for (int i = 0; i < Pa.digs; i++) Pa.tapado[i] = *Pa.dig[i] != 0; }		// lo que siga pulsado al cerrar no llega hasta que se suelte
	for (int i = 0; i < Pa.digs; i++) if (Pa.tapado[i]) { if (*Pa.dig[i]) *Pa.dig[i] = 0; else Pa.tapado[i] = false; }
	if (PausaRed() || !Sf2hdTrainingOn() || Pa.idx[0][10] < 0) return;
	UINT8* s = GameInp[Pa.idx[0][10]].Input.pVal; bool otra = !Pa.dif && *s && PausaMenuLua(); if (otra) Pa.agotado = true; for (int k = 0; k < 12; k++) if (k != 10 && Pa.idx[0][k] >= 0 && *GameInp[Pa.idx[0][k]].Input.pVal) otra = true;
	if (*s) { if (!Pa.dif || (Pa.dif == 1 && otra)) Pa.dif = otra ? 2 : 1; if (Pa.dif == 1) *s = 0; } else { if (Pa.dif == 1) Pa.toque = 3; Pa.dif = 0; }		// dif: 1 retenido, 2 pasa tal cual
	if (Pa.toque > 0) { Pa.toque--; *s = 1; }
}

// Teclas de la ventana: con el menu abierto, y un momento despues, no hacen nada mas (ni estados guardados, ni atajos, ni ESC). 1 = tragada.
static bool PausaTecla(const MSG& m)
{
	if (m.message != WM_KEYDOWN && m.message != WM_SYSKEYDOWN) return false; const int vk = int(m.wParam) & 255; const bool repite = (m.lParam & 0x40000000) != 0;
	if (Pa.ui.modo || Pa.soltar || (Pa.cerrado && timeGetTime() - Pa.tCierra < 400)) {
		if (m.message == WM_SYSKEYDOWN && (vk == VK_F4 || vk == VK_RETURN || vk == VK_F11) && !Pa.ui.espera) { if (vk != VK_F4) Pa.redibuja = 28; return false; }		// Alt+F4, Alt+Intro y Alt+F11 siguen como siempre
		Pa.tragada[vk] = true; return true;
	}
	if (repite && Pa.tragada[vk]) return true; Pa.tragada[vk] = false; return false;
}
