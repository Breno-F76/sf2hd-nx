// SF2HD v31: RECORDATORIO al empezar el primer round. Una frase corta abajo, en el centro, que aparece y se va sola: una al azar cada pelea, sin repetir la anterior.
// Lo incluye sf2hd_fbneo.cpp. Solo mira la RAM y solo se dibuja en esta pantalla: en red cada jugador ve la suya y la partida no se entera.
struct Sf2hdConsejo { int cual; float t, fin; };		// cual: 0 Alt+F11, 1 Alt+F12, 2 START, 3 creditos; t = segundos desde que se ve el escenario; fin = segundos desde que se puede pelear (-1 = aun no)
enum { SF_CONSEJOS = 4 };
const Sf2hdConsejo* Sf2hdConsejoGet() {
	static Sf2hdConsejo c = { -1, 0, -1 }; static unsigned start = 0, lucha = 0; static bool visto = false;
	static int fijo = -2; if (fijo == -2) { char e[8] = ""; fijo = GetEnvironmentVariableA("SF2HD_CONSEJO", e, 8) ? atoi(e) : -1; }		// solo pruebas: 0..3 = siempre esa, 9 = ninguna
	if (fijo > 3 || nFrameDriver != nBurnDrvActive || strcmp(BurnDrvGetTextA(DRV_NAME), "sf2ce")) { visto = false; return NULL; }
	auto w = [](unsigned a) { return Ram8(NULL, a) << 8 | Ram8(NULL, a + 1); };
	const int m = w(0xff8008), sub = w(0xff800c); const unsigned now = nCurrentFrame;
	const bool pelea = w(0xff8000) == 2 && w(0xff8004) == 4 && !Ram8(NULL, 0xff82d6) && !Ram8(NULL, 0xff89d4) && ((m == 8 && sub == 4) || m == 10);
	if (!pelea || Ram8(NULL, 0xff8a41)) { visto = false; return NULL; }
	if (!visto) {
		if (m != 8) return NULL;		// se entro a media pelea (guardado, espectador): no hay principio que anunciar
		LARGE_INTEGER q; QueryPerformanceCounter(&q); const unsigned r = (unsigned(q.QuadPart) ^ unsigned(q.QuadPart >> 17)) * 2654435761u >> 8;
		const int antes = c.cual; c.cual = fijo >= 0 ? fijo : antes < 0 ? int(r % SF_CONSEJOS) : (antes + 1 + int(r % (SF_CONSEJOS - 1))) % SF_CONSEJOS; start = now; lucha = 0; visto = true;
	}
	if (now < start) start = now; if (m == 8 || now < lucha) lucha = 0; if (m == 10 && !lucha) lucha = now;		// pedido de user: se queda durante ROUND 1 y FIGHT, y se va al empezar la pelea
	c.t = (now - start) / 59.637405f; c.fin = lucha ? (now - lucha) / 59.637405f : -1; return c.fin < 1.2f ? &c : NULL;
}
