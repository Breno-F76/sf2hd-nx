// ---- SF2HD: PANTALLAS DE DERROTA Y DE CONTINUE, lectura del juego. Se incluye una sola vez, desde sf2hd_fbneo.cpp. Solo lee.
// El juego: r4 m12-14 pose de victoria; si gana el que sigue jugando, la frase es r4 m18 s6-s10; si pierde el unico jugador, r8 m4-m8 y despues el
// Continue (m10-14 cuenta, m16 Start, m18 fundido) y, si llega a cero, GAME OVER (r10; en m6, FF800E baja de 150 a 1). Al llegar a la frase el juego ya borro la ficha del vencido: ganador y vencido estan en
// FF8A42/FF8A43 y el traje del vencido en FF8A14. El fundido es el brillo (4 bits altos) de la paleta de la capa de texto.
const Sf2hdFinal* Sf2hdFinalGet() {
	static Sf2hdFinal c;
	if (!bEnabled || bRanked || !pCompositor || nView == 2 || nFrameDriver != nBurnDrvActive || strcmp(BurnDrvGetTextA(DRV_NAME), "sf2ce")) return NULL;
	auto b = [](unsigned a) { return int(Ram8(NULL, a)); }; auto w = [&](unsigned a) { return b(a) << 8 | b(a + 1); };
	const int r = w(0xff8004), m = w(0xff8008), sub = w(0xff800c), won0 = b(0xff864e), won1 = b(0xff894e);
	if (w(0xff8000) != 2 || b(0xff82d6) || won0 == won1 || (won0 < 2 && won1 < 2)) return NULL;
	const bool pose = r == 4 && (m == 12 || m == 14), next = r == 4 && m == 18, lost = r == 8 || r == 10; if (!pose && !next && !lost) return NULL;
	const int side = won1 > won0, L = side ? 0 : 0x300, V = side ? 0x300 : 0; memset(&c, 0, sizeof(c));		// side: lado del ganador; L y V, sitio de las fichas del vencido y del ganador
	if (pose) { c.win = b(0xff864f + V); c.los = b(0xff864f + L); c.losAlt = b(0xff8672 + L) != 0; } else { c.win = b(0xff8a42); c.los = b(0xff8a43); c.losAlt = b(0xff8a14) != 0; }
	c.winAlt = b(0xff8672 + V) != 0; if (c.win > 11 || c.los > 11) return NULL;
	static int saw[3] = { -1, -1, -1 };		// v31 (user): el fondo es el escenario de la pelea, no el del vencido. Al llegar a la frase con otro rival por delante, FF89BF ya es el siguiente: vale el que se vio en la pose de victoria
	if (pose) { saw[0] = b(0xff89bf); saw[1] = c.win; saw[2] = c.los; }
	c.stage = next ? (saw[1] == c.win && saw[2] == c.los ? saw[0] : c.los) : b(0xff89bf); if (c.stage < 0 || c.stage > 11) c.stage = c.los;
	if (c.win == c.los && c.winAlt == c.losAlt) { if (side) c.winAlt ^= 1; else c.losAlt ^= 1; }		// mismo personaje: el segundo jugador lleva el otro traje
	c.wide = Sf2hdAncha(); c.both = lost || (pose && b(0xff864c + L) && !b(0xff864c + V)); c.digit = -1; c.count = b(0xff8647 + L); c.coin = b(0xff82d9) != 0;
	if (nPaletteValid & 2) { for (int i = 0x200; i < 0x400; ++i) if ((PaletteRaw[i] & 0xfff) && (PaletteRaw[i] >> 12) > c.light) c.light = PaletteRaw[i] >> 12; } else c.light = 15;
	if (r == 10) { if (m > 6) return NULL; c.scene = 2; c.digit = 0; c.count = 1; c.light = 15; c.over = m < 6 ? 1 : max(2, 152 - w(0xff800e)); }		// el juego corta sin fundido
	else if ((next && sub >= 6 && sub <= 10) || (lost && m >= 4 && m <= 8)) { c.scene = 1; if (next && !Sf2hdVersusOn() && c.count && !(c.count == 1 && b(0xff8645 + L) == 9)) c.digit = b(0xff8645 + L); }		// 9 y 1 = lo que queda de un Continue anterior; en VERSUS LOCAL no hay Continue
	else if (lost && m >= 10 && m <= 20) { c.scene = 2; c.digit = m == 10 ? -1 : b(0xff8645 + L); c.start = m == 16 ? max(1, 64 - b(0xff800f)) : (m > 16 ? 99 : 0); }
	if (c.digit > 9) c.digit = -1;
	return &c;
}
