// SF2HD: MARCADOR NUEVO (fotos, placas, letras y numeros nuestros). Solo presentacion. Se incluye una sola vez, desde sf2hd_fbneo.cpp.
// Lee los objetos que el juego pone en la parte alta (puntaje, reloj, nombres, rondas ganadas, INSERT COIN, ROUND n, FIGHT) en la MISMA lista del cuadro que se compone, los esconde
// y deja apuntado lo que decian; lo dibuja sf2hd_marcador_draw.h. Las barras de vida y el KO no se tocan. No se recuerda nada de un cuadro a otro (el retroceso del online sale gratis).
static void MarcadorArma(const sf2hd::frame_source& s, bool toca, bool previo)		// previo: los cuadros en que el round se esta armando (aun sin encuadre de pelea): se esconden los textos del juego y no se dibuja nada
{
	Sf2hdMarcador& m = Marcador; m = Sf2hdMarcador(); memset(MarcadorHide, 0, sizeof(MarcadorHide)); if (!toca || !nSf2hdMarcadorListo || s.obj_count > 256) return;
	struct Letra { int x; char c; }; Letra arriba[3][16]; int na[3] = {}, barras = 0, d10 = -1, d1 = -1, b10 = -1, b1 = -1; m.reloj = m.batalla = -1; int hide[256], nh = 0, nom[2] = { -1, -1 }; bool rot = false;
	auto pon = [](char* t, int cap, const char* q) { strncpy(t, q, cap - 1); t[cap - 1] = 0; };
	for (int i = 0; i < s.obj_count; ++i) {
		auto const& o = s.objs[i]; if (o.mapped < 0) continue; int x = o.x & 511, y = o.y & 511; if (x >= 448) x -= 512; if (y >= 256) y -= 512; x -= 64; y -= 16; const int r = o.attr & 31, c = o.code;
		if (y == 20 && r == 12 && c >= 0x81de && c <= 0x81ff) { ++barras; continue; }
		if (r != 13 && r != 0 && r != 14 && r != 15) continue;
		bool es = false;
		if (y == 0 && c >= 0x80a0 && c <= 0x80df) { const char g = c >= 0x80b0 && c <= 0x80b9 ? char('0' + c - 0x80b0) : c >= 0x80c1 && c <= 0x80da ? char('A' + c - 0x80c1) : c == 0x80ba ? '.' : c == 0x80ad ? '-' : ' '; es = true;
			if (r == 13) { if (x <= 20 || (x >= 262 && x <= 284)) ; else { const int z = x < 114 ? 0 : x < 262 ? 1 : 2; if (na[z] < 16) { arriba[z][na[z]].x = x; arriba[z][na[z]++].c = g; } } }
			else { char* t = m.aviso[x >= 192]; const size_t n = strlen(t); if (n < 18) { t[n] = g; t[n + 1] = 0; } } }
		else if (y == 0 && r == 0 && ((c >= 0x8118 && c <= 0x812e) || (c >= 0x8138 && c <= 0x813e))) { es = true; char* t = m.aviso[x >= 192]; if (c == 0x8118) pon(t, 20, "GAME OVER"); else if (c == 0x8120) pon(t, 20, "INSERT COIN"); else if (c == 0x8128) pon(t, 20, "CONTINUE"); else if (c == 0x8138) pon(t, 20, "PUSH START"); }
		else if (y == 0 && c >= 0x8100 && c <= 0x8109 && r == 0) { es = true; char* t = m.aviso[x >= 192]; const size_t n = strlen(t); if (n && n < 17) { t[n] = ' '; t[n + 1] = char('0' + c - 0x8100); t[n + 2] = 0; } }
		else if (y == 16 && c == 0x815f) { es = true; ++m.gana[x >= 192]; }
		else if (y == 32 && c >= 0x8100 && c <= 0x8109 && x >= 170 && x <= 200) { es = true; (x < 184 ? d10 : d1) = c - 0x8100; }
		else if (y == 32 && (r == 13 || r == 14) && c < 0x8000 && ((x >= 24 && x < 150) || (x > 234 && x < 360))) { es = true; const int j = x >= 192; m.nombre[j] = true;		// el personaje sale del propio nombre: la RAM ya puede ser la del rival siguiente. Paleta 14: el traje alterno
			static const int N[12] = { 0x1008, 0x7e0c, 0x100a, 0x7fc0, 0x100e, 0x1018, 0x101c, 0x103b, 0x1028, 0x7fd0, 0x102c, 0x1038 }; for (int k = 0; k < 12; ++k) if (c == N[k]) nom[j] = k; }
		else if (r == 13 && y > 40 && y <= 130 && c >= 0x8100 && c <= 0x8109) m.suma = true;
		else if (r == 13 && c >= 0x8000 && c <= 0x8009 && y >= 100 && y <= 140) { es = true; (x < 220 ? b10 : b1) = c - 0x8000; }
		else if (r == 13 && y >= 100 && y <= 140 && (c == 0x8041 || c == 0x8042 || c == 0x8045 || c == 0x804c || c == 0x8054)) es = true;
		else if (r == 13 && ((c >= 0x8164 && c <= 0x8168) || (c >= 0x8174 && c <= 0x8178) || (c >= 0x81d4 && c <= 0x81d9) || (c >= 0x81e4 && c <= 0x81e9)) && y >= 60 && y <= 116) { es = rot = true; if (c == 0x8164) m.final = true; if (c >= 0x81d5 && c <= 0x81d9) m.ronda = c - 0x81d4; }
		else if (r == 13 && ((c >= 0x81d0 && c <= 0x81d3) || (c >= 0x81e0 && c <= 0x81e3)) && y >= 60 && y <= 116) es = true;
		if (es) hide[nh++] = i;
	}
	if (barras < 10) { m = Sf2hdMarcador(); return; }      // sin las dos barras no es una pelea normal (bonus, pantallas): el juego se ensena tal cual
	for (int i = 0; i < nh; ++i) MarcadorHide[hide[i]] = 1;
	auto junta = [&](int z, int a, int b, char* t, int cap) { Letra q[16]; int n = 0; for (int i = 0; i < na[z]; ++i) if (arriba[z][i].x >= a && arriba[z][i].x < b) q[n++] = arriba[z][i]; std::sort(q, q + n, [](const Letra& u, const Letra& v) { return u.x < v.x; }); int k = 0; for (; k < n && k < cap - 1; ++k) t[k] = q[k].c; t[k] = 0; };
	junta(0, 21, 114, m.pts[0], 10); junta(2, 285, 400, m.pts[1], 10); junta(1, 114, 160, m.ini, 6); junta(1, 160, 262, m.rec, 10);
	if (!strcmp(m.ini, "NIN")) strcpy(m.ini, "ALE");      // pedido de user: las iniciales de fabrica
	if (d10 >= 0 || d1 >= 0) m.reloj = max(d10, 0) * 10 + max(d1, 0); if (b10 >= 0 || b1 >= 0) m.batalla = max(b10, 0) * 10 + max(b1, 0);
	for (int j = 0; j < 2; ++j) { const unsigned d = j ? 0x300u : 0u; m.ch[j] = nom[j] >= 0 ? nom[j] : Ram8(NULL, 0xff864f + d); m.alt[j] = Ram8(NULL, 0xff8672 + d) != 0; if (m.ch[j] > 11) m.nombre[j] = false; }
	if (m.ch[0] == m.ch[1] && m.alt[0] == m.alt[1]) m.alt[Ram8(NULL, 0xff894c) && !Ram8(NULL, 0xff864c) ? 0 : 1] ^= 1;      // como en la pantalla de VS
	if (rot && m.final) m.ronda = 4; else if (!rot) m.ronda = 0; else if (!m.ronda) m.ronda = 1;
	auto r16 = [](unsigned a) { return int(short((Ram8(NULL, a) << 8) | Ram8(NULL, a + 1))); }; const unsigned p = (unsigned(r16(0xffd110) & 0xffff) << 16) | unsigned(r16(0xffd112) & 0xffff);
	m.escala = r16(0xffd10c); m.cuenta = Ram8(NULL, 0xffd114); m.fase = Ram8(NULL, 0xffd0f9); m.pelea = Ram8(NULL, 0xffd106) == 2 && p == 0x25e92; if (m.pelea) m.ronda = 0;
	int n = -1; for (int i = 0; i < 15; ++i) { const int v = s.palette_raw ? s.palette_raw[13 * 16 + i] : 0xffff; if (v & 0xfff) n = max(n, (v >> 12) & 15); } m.luz = previo || n < 0 ? 0.0f : float(15 + 2 * n) / 45.0f;      // el fundido del juego baja el brillo de la paleta de las letras
	m.on = true;
}
