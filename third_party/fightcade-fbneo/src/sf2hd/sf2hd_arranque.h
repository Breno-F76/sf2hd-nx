// ---- SF2HD: ARRANQUE DIRECTO (v31). Se incluye una sola vez, desde run.cpp. Al jugar solo desde el menu, el juego pasa a toda velocidad, sin dibujar ni sonar,
// la prueba de memoria, la version y el aviso del arcade (unos 14 s) y se queda esperando en la puerta de la portada hasta que la pelicula tenga su primer cuadro.
// Se emulan los mismos cuadros de siempre: solo cambia lo que tardan. Nunca en red, con una repeticion, con guiones de Lua, en los otros modos ni en la vista original.
#include "sf2hd_portada.h"
static struct { int fase; unsigned t0, n0, t1; } Arr = { 0, 0, 0, 0 };		// fase: 0 sin empezar, 1 a toda velocidad, 2 esperando la pelicula, 3 hecho
static bool ArranqueLlego() { return VsB(0xff82d6) && VsW(0xff8000) == 2; }
static bool ArranqueTick()		// true = esta vuelta de RunIdle termina aqui
{
	if (Arr.fase == 3 || nFramesRendered <= 0 || bRunPause) return false;
	const unsigned now = timeGetTime();
	if (Arr.fase == 0) {
		static const char* prueba = getenv("SF2HD_TEST_ARRANQUE");		// solo pruebas: 1 = tambien sin el menu
		const bool solo = prueba ? atoi(prueba) != 0 : VolverPide(0) == 1 && !FBA_LuaRunning();
		if (!solo || !bDrvOkay || kNetGame || nReplayStatus || nCurrentFrame > 300 || Sf2hdVersusOn() || Sf2hdTrainingAsked() || !Sf2hdPortadaGet()) { Arr.fase = 3; return false; }
		Arr.fase = 1; Arr.t0 = now; Arr.n0 = nCurrentFrame;
	}
	Sf2hdPortadaAbre();		// no hace nada si ya lo esta; si la ventana se rehace al abrir, la pelicula se cierra y hay que volver a pedirla
	if (Arr.fase == 1) {
		const int fast = bAppDoFast; bAppDoFast = 1;
		while (!ArranqueLlego() && nCurrentFrame - Arr.n0 < 1500 && timeGetTime() - now < 100) RunFrame(0, 0, 1);		// a ratos de 0,1 s: la ventana sigue respondiendo
		bAppDoFast = fast;
		if (ArranqueLlego()) { Arr.fase = 2; Arr.t1 = timeGetTime(); }
		else if (nCurrentFrame - Arr.n0 >= 1500 || now - Arr.t0 > 20000) Arr.fase = 3;
	} else if (Sf2hdPortadaLista() || Sf2hdPortadaFallo() || now - Arr.t1 > 3000) {
		VsLog("sf2hd arranque directo: %u cuadros en %u ms; la pelicula, %u ms mas", (unsigned)nCurrentFrame - Arr.n0, Arr.t1 - Arr.t0, now - Arr.t1); Arr.fase = 3;
	} else Sleep(4);
	AudBlankSound(); nFrameLast = timeGetTime();
	return true;
}
