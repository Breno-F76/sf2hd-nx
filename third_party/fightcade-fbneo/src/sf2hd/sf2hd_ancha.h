// SF2HD v31 (pedido de user, 31-dic): el 4:3 es solo para la pelea. Portada, titulo, seleccion, VS, derrota y Continue van en 16:9 con las dos vistas,
// salvo que la ventana o el monitor sean 4:3: ahi se quedan como estaban, que llenan mas. Lo incluye sf2hd_fbneo.cpp.
static int Sf2hdAncha() {
#ifdef __SWITCH__
	return (nView == 1 || nView == 0) ? 1 : 0;
#else
	if (nView == 1) return 1; if (nView != 0) return 0; RECT r; if (!hVidWnd || !GetClientRect(hVidWnd, &r) || r.bottom <= r.top) return 0;
	return (r.right - r.left) * 2 >= (r.bottom - r.top) * 3;
#endif
}
// Titulo azul: color del fondo de este cuadro, para seguirlo hasta los bordes de la pantalla (0 = no es el titulo). Sale de la imagen original, asi que sigue sus fundidos.
static unsigned nTituloFondo = 0;
static void Sf2hdTituloMira(int g, int r) {
	nTituloFondo = 0; const bool sola = g == 2 && r == 8 && Ram8(NULL, 0xff82d6); if (!(sola || g == 4) || !pBurnDraw || !Sf2hdAncha()) return;
	UINT32 c = 0; Convert(pBurnDraw + 2 * nBurnPitch + 2 * nBurnBpp, nBurnPitch, &c, false, 0, 0, 1, 1); const auto k = [&](int s) { return ((c >> s & 255) * 85 + 57) / 115 << s; };		// el fondo HD del titulo es algo mas oscuro que el del juego: 85 por 115
	nTituloFondo = (sola ? 0xff000000u : 0xfe000000u) | k(16) | k(8) | k(0);		// g == 4: titulo con creditos, ya sin letras que entren desde fuera
}
