// SF2HD v31: en que momento de la entrada esta el juego (lo incluye sf2hd_fbneo.cpp). Modo demostracion (FF82D6): g == 2, r = 2 calle y golpe (312 cuadros), 4 sube la camara (256),
// 6 letrero, fundido y logo solo sobre negro (180, con cuenta atras en FF800A); con r == 8 empieza el titulo azul, que sigue siendo el del juego. La calle aparece 3 cuadros despues de r == 2.
const Sf2hdPortada* Sf2hdPortadaGet() {
	static Sf2hdPortada p = {}; static unsigned start = 0; static int last = 0;
	p.fase = p.calle = 0; if (!bEnabled || bRanked || !pCompositor || nView == 2 || nFrameDriver != nBurnDrvActive || strcmp(BurnDrvGetTextA(DRV_NAME), "sf2ce")) { last = 0; return NULL; }
	const int g = Ram8(NULL, 0xff8000) << 8 | Ram8(NULL, 0xff8001), r = Ram8(NULL, 0xff8004) << 8 | Ram8(NULL, 0xff8005); const unsigned now = nCurrentFrame; p.wide = Sf2hdAncha();
	if (!Ram8(NULL, 0xff82d6)) { last = 0; return &p; }
	if (g == 2 && (r == 2 || r == 4 || r == 6)) {
		const int first = r == 2 ? 0 : r == 4 ? 312 : 568; if (r != last || now < start) start = now - first; last = r;
		p.fase = 2; p.t = (int(now - start) - 3) / 59.637405f; if (p.t < 0) p.fase = 1;
	} else { last = 0; if (g == 0 || g == 14 || g == 16 || g == 18 || (g == 2 && r == 0)) p.fase = 1; }
	p.calle = p.fase && g == 2;
	return &p;
}
