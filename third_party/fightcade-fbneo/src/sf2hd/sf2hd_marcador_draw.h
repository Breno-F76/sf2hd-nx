// ---- SF2HD: MARCADOR NUEVO, dibujo. Se incluye una sola vez desde vid_directx9.cpp, tras sf2hd_combo_draw.h (usa CoS y su estado). Los datos los deja sf2hd_marcador.h en cada cuadro.
// Medidas en 1080 de alto y desde el centro de la imagen: negativo = lado del 1P; el 2P es el espejo. Las barras del juego van de -597 a -63 y de 97 a 142: nada las pisa.
#include "../../../sf2hd/sf2hd_marcador_tipo.h"
extern const Sf2hdMarcador* Sf2hdGetMarcador(); extern int nSf2hdMarcadorListo;
#include "../../../sf2hd/sf2hd_marcador_datos.h"
static struct { IDirect3DTexture9 *tex, *rot; IDirect3DStateBlock9* st; bool tried; float cx, y0, u, luz; } sfMa = {};
static void SfMarcadorRelease() { RELEASE(sfMa.tex) RELEASE(sfMa.rot) RELEASE(sfMa.st) sfMa.tried = false; nSf2hdMarcadorListo = 0; }
static IDirect3DTexture9* MaCarga(const char* path, int W, int H)		// con reducciones y el color ya multiplicado por su transparencia
{
	int w = 0, h = 0, n = 0; unsigned char* px = stbi_load(path, &w, &h, &n, 4); if (!px) return NULL; IDirect3DTexture9 *s = NULL, *t = NULL; D3DLOCKED_RECT lr;
	if (w == W && h == H && SUCCEEDED(pD3DDevice->CreateTexture(w, h, 4, 0, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &s, NULL)) && SUCCEEDED(s->LockRect(0, &lr, NULL, 0))) {
		for (int y = 0; y < h; ++y) { DWORD* d = (DWORD*)((BYTE*)lr.pBits + y * lr.Pitch); const unsigned char* p = px + size_t(y) * w * 4; for (int x = 0; x < w; ++x, p += 4) { const int a = p[3]; d[x] = D3DCOLOR_ARGB(a, p[0] * a / 255, p[1] * a / 255, p[2] * a / 255); } }
		s->UnlockRect(0);
		if (FAILED(D3DXFilterTexture(s, NULL, 0, D3DX_FILTER_BOX)) || FAILED(pD3DDevice->CreateTexture(w, h, 4, 0, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &t, NULL)) || FAILED(pD3DDevice->UpdateTexture(s, t))) { RELEASE(t) t = NULL; }
	}
	RELEASE(s) stbi_image_free(px); return t;
}
static D3DCOLOR MaTono(float a) { const int k = int((a < 0 ? 0 : a > 1 ? 1 : a) * 255 + .5f); const int c = int(k * sfMa.luz + .5f); return D3DCOLOR_ARGB(k, c, c, c); }
// Trozo [a,b] x [c,d] (proporcion) de una pieza, en la caja dada (unidades de 1080 desde el centro)
static void MaTrozo(const short* r, float a, float c, float b, float d, float x0, float y0, float x1, float y1, float al)
{
	const float X = sfMa.cx, Y = sfMa.y0, u = sfMa.u; const D3DCOLOR t = MaTono(al); if (al <= 0) return;
	SfLoadQuad(sfMa.tex, X + x0 * u, Y + y0 * u, X + x1 * u, Y + y1 * u, (r[0] + r[2] * a) / kMaW, (r[1] + r[3] * c) / kMaH, (r[0] + r[2] * b) / kMaW, (r[1] + r[3] * d) / kMaH, t, t, t, t);
}
static void MaPieza(const short* r, float x, float y, float w, float h, float al, bool espejo) { espejo ? MaTrozo(r, 1, 0, 0, 1, x, y, x + w, y + h, al) : MaTrozo(r, 0, 0, 1, 1, x, y, x + w, y + h, al); }
static void MaPlaca(const short* r, float li, float ld, float x, float y, float w, float h, float al, bool espejo)		// los extremos conservan su forma y se estira el centro. li, ld: ancho de los extremos en la pieza
{
	const float e = h / r[3], a = li * e, b = ld * e, p = li / r[2], q = 1 - ld / r[2];
	if (!espejo) { MaTrozo(r, 0, 0, p, 1, x, y, x + a, y + h, al); MaTrozo(r, p, 0, q, 1, x + a, y, x + w - b, y + h, al); MaTrozo(r, q, 0, 1, 1, x + w - b, y, x + w, y + h, al); }
	else { MaTrozo(r, 1, 0, q, 1, x, y, x + b, y + h, al); MaTrozo(r, q, 0, p, 1, x + b, y, x + w - a, y + h, al); MaTrozo(r, p, 0, 0, 1, x + w - a, y, x + w, y + h, al); }
}
static int MaLetra(char c) { return c >= 'A' && c <= 'Z' ? c - 'A' : c >= '0' && c <= '9' ? 26 + c - '0' : c == '.' ? 36 : c == '-' ? 37 : -1; }
// Texto: todas las letras y cifras a la misma altura (cap) y sobre la misma linea (base). lado: 0 desde x, .5 centrado, 1 hasta x. Devuelve el ancho; al <= 0 solo mide
static float MaTexto(const char* t, float x, float base, float cap, float lado, float al)
{
	const float e = cap / kMaCapL, junto = cap * .10f; float w = 0;
	for (const char* p = t; *p; ++p) { const int k = MaLetra(*p); w += k < 0 ? cap * .42f : kMaLetra[k][2] * e - junto; } w += junto; if (al <= 0) return w;
	float q = x - w * lado; for (const char* p = t; *p; ++p) { const int k = MaLetra(*p); if (k < 0) { q += cap * .42f; continue; } const short* r = kMaLetra[k]; MaPieza(r, q, base - kMaLetraSube[k] * e, r[2] * e, r[3] * e, al, false); q += r[2] * e - junto; }
	return w;
}
static float MaNumero(int n, int cifras, float x, float base, float cap, float lado, float al, float z = 1)		// cifras rectas grandes; z: crece desde su centro
{
	char t[8]; sprintf(t, cifras == 2 ? "%02d" : "%d", n); const float e = cap / kMaCapN; float w = 0; for (const char* p = t; *p; ++p) w += kMaNum[*p - '0'][2] * e + cap * .02f; if (al <= 0) return w;
	const float cx = x - w * lado + w / 2, cy = base - cap / 2; float q = cx - w / 2 * z; for (const char* p = t; *p; ++p) { const int k = *p - '0'; const short* r = kMaNum[k]; MaPieza(r, q, cy + cap / 2 * z - kMaNumSube[k] * e * z, r[2] * e * z, r[3] * e * z, al, false); q += (r[2] * e + cap * .02f) * z; }
	return w;
}
// Pieza de rotulos.png centrada en (x, y), de ancho w, girada; suma = luz
static void MaRotulo(const short* r, float x, float y, float w, float h, float giro, float al, bool suma)
{
	if (al <= 0) return; const float u = sfMa.u, X = sfMa.cx + x * u, Y = sfMa.y0 + y * u, c = cosf(giro), s = sinf(giro), a = w * u / 2, b = h * u / 2; const D3DCOLOR t = MaTono(al);
	const float q[4][2] = { { -a, -b }, { a, -b }, { -a, b }, { a, b } }; SfLoadV v[4];
	for (int i = 0; i < 4; ++i) { v[i].x = X + q[i][0] * c - q[i][1] * s - .5f; v[i].y = Y + q[i][0] * s + q[i][1] * c - .5f; v[i].z = 0; v[i].rhw = 1; v[i].c = t; v[i].u = (r[0] + (i & 1) * r[2]) / kRoW; v[i].v = (r[1] + (i >> 1) * r[3]) / kRoH; }
	pD3DDevice->SetRenderState(D3DRS_DESTBLEND, suma ? D3DBLEND_ONE : D3DBLEND_INVSRCALPHA); pD3DDevice->SetTexture(0, sfMa.rot);
	pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE); pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE); pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE); pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE); pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, v, sizeof(SfLoadV)); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
}
static const float kMaGiro = -.085f;
static void MaRonda(const Sf2hdMarcador& m)		// ROUND n: cae de golpe, se queda y se va; FIGHT!: estalla. El paso sale de la RAM del propio rotulo del juego
{
	const float Y = 510;		// user, 31-dic: un 30 % mas chicos y mas abajo
	if (m.ronda) {
		const bool num = m.fase == 6;		// 4: «ROUND»; 6: la voz dice el numero (la cuenta vuelve a empezar en 30)
		const float T = m.fase == 2 ? float(m.escala + 16) / 2 : m.fase == 8 ? 200.0f : num ? 48.0f + (30 - m.cuenta) : 8.0f + (40 - m.cuenta), golpe = num ? max(0.0f, 1 - (30 - m.cuenta) / 10.0f) : 0, sale = m.fase == 8 && m.escala < 0 ? min(1.0f, -m.escala / 9.0f) : 0, a = min(1.0f, max(0.0f, T / 4)) * (1 - sale); if (T < 0 || a <= 0) return;
		const float k = CoS(T, 0, 10), z = (1 + 1.1f * (1 - k) * (1 - k)) * (1 + .35f * sale), e = 104.0f / kRoCap * z, br = max(0.0f, 1 - fabsf(T - 8) / 12), sep = 24 * z; const short *p = m.final ? kRoFinal : kRoRound, *q = m.final ? kRoRound : kRoNum[m.ronda > 3 ? 2 : m.ronda - 1];
		const float w = (p[2] + q[2]) * e + sep, c = cosf(kMaGiro), s = sinf(kMaGiro), xa = -w / 2 + p[2] * e / 2, xb = w / 2 - q[2] * e / 2;
		MaRotulo(kRoLuz, 0, Y + 6, 1330 * (.6f + .4f * k), 105, kMaGiro * .3f, a * (.45f + .55f * br), true); MaRotulo(kRoLuz, 0, Y, 910, 532, 0, a * br * .8f, true);
		MaRotulo(p, xa * c, Y + xa * s, p[2] * e, p[3] * e, kMaGiro, a, false); const float g = 1 + .3f * golpe * golpe; if (golpe > 0) MaRotulo(kRoLuz, xb * c, Y + xb * s, 364, 294, 0, a * golpe, true); MaRotulo(q, xb * c, Y + xb * s, q[2] * e * g, q[3] * e * g, kMaGiro, a, false);
	}
	if (m.pelea) {
		const float T = m.escala < 0 ? float(m.escala + 12) / 2 : 6.0f + (48 - m.cuenta), sale = m.escala >= 0 && m.cuenta < 9 ? 1 - m.cuenta / 9.0f : 0, a = min(1.0f, (T + 1) / 3) * (1 - sale), k = CoS(T, 0, 7), z = (1 + 1.5f * (1 - k) * (1 - k)) * (1 + .5f * sale), br = T < 4 ? 0 : max(0.0f, 1 - (T - 4) / 26), tiembla = T > 5 && T < 16 ? (16 - T) * .56f * ((int(T) & 1) ? 1.0f : -1.0f) : 0;
		const float w = 616 * z; if (a <= 0 || T < 0) return; MaRotulo(kRoLuz, 0, Y + 7, 1050 * (1 + .25f * (1 - br)), 700 * (1 + .2f * (1 - br)), 0, a * (.35f + .65f * br), true); MaRotulo(kRoFight, tiembla, Y - tiembla * .6f, w, w * kRoFight[3] / kRoFight[2], kMaGiro, a, false);
	}
	sfMa.luz = m.luz; if (m.batalla >= 0) { char t[16]; sprintf(t, "BATTLE %02d", m.batalla); const float w = MaTexto(t, 0, 0, 30, 0, 0) + 110; MaPlaca(kMaCombo, 84, 84, -w / 2, 606, w, 56, 1, false); MaTexto(t, 0, 649, 30, .5f, 1); }
}
static void SfMarcadorDraw(const d3dvertex* caja, const RECT& visto)		// caja: la imagen 4:3, donde van las barras; visto: la parte de la ventana con imagen
{
	if (!sfMa.tried) { sfMa.tried = true; sfMa.tex = MaCarga("sf2hd/versus/marcador.png", int(kMaW), int(kMaH)); sfMa.rot = MaCarga("sf2hd/versus/rotulos.png", int(kRoW), int(kRoH)); nSf2hdMarcadorListo = sfMa.tex && sfMa.rot; }
	const Sf2hdMarcador* d = Sf2hdGetMarcador(); if (!d || !nSf2hdMarcadorListo) { SfComboDraw(caja); return; }
	const Sf2hdMarcador& m = *d; if (!sfMa.st && FAILED(pD3DDevice->CreateStateBlock(D3DSBT_ALL, &sfMa.st))) { sfMa.st = NULL; return; }
	if (m.luz <= 0) return; sfMa.luz = m.luz; sfMa.st->Capture();
	pD3DDevice->SetPixelShader(NULL); pD3DDevice->SetVertexShader(NULL); pD3DDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
	pD3DDevice->SetRenderState(D3DRS_ZENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_LIGHTING, FALSE); pD3DDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE); pD3DDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
	pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE); pD3DDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	pD3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
	pD3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
	pD3DDevice->SetScissorRect(&visto); pD3DDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
	sfMa.u = (caja[2].y - caja[0].y) / 1080; sfMa.cx = (caja[0].x + caja[1].x) / 2; sfMa.y0 = caja[0].y; const float borde = (sfMa.cx - visto.left) / sfMa.u, k = Sf2hdTrainingAsked() ? 0.0f : max(0.0f, min(1.0f, (borde - 720) / 240));		// en el entrenamiento, siempre la compacta: los paneles de Ulgrot ocupan los lados
	//		// k: 0 = 4:3, 1 = panoramico; entre medias, la transicion entre las dos vistas
	auto entre = [k](float a, float b) { return a + (b - a) * k; };
	static const char* const N[12] = { "RYU", "E.HONDA", "BLANKA", "GUILE", "KEN", "CHUN-LI", "ZANGIEF", "DHALSIM", "M.BISON", "SAGAT", "BALROG", "VEGA" };
	const float fl = entre(112, 172), fx = entre(-714, -780), fy = entre(62, 42), ny = entre(150, 152), nh = entre(48, 56), ncap = entre(27, 32);
	for (int j = 0; j < 2; ++j) {
		auto lado = [j](float x, float w) { return j ? -x - w : x; };		// la misma caja, del lado que toca
		if (m.nombre[j]) {
			const char* t = N[m.ch[j]];		// la placa del nombre y la del puntaje empiezan donde empieza la barra (pedido de user)
			 const float tw = MaTexto(t, 0, 0, ncap, 0, 0), nx = -601, ini = entre(20, 24), w = ini + tw + nh * 1.02f;
			MaPlaca(kMaNombre, 40, 116, lado(nx, w), ny, w, nh, 1, j == 1); MaTexto(t, lado(nx + ini, tw), ny + nh * .5f + ncap * .5f, ncap, 0, 1);
			const float fw = fl, fh = fl * kMaMarco[3] / kMaMarco[2], px = lado(fx, fw); MaPieza(kMaMarco, px, fy, fw, fh, 1, false);
			MaPieza(kMaCara[m.alt[j]][m.ch[j]], px + fw * kMaHueco[0], fy + fh * kMaHueco[1], fw * (kMaHueco[2] - kMaHueco[0]), fh * (kMaHueco[3] - kMaHueco[1]), 1, j == 1);
		}
		const char* av = m.aviso[j]; const bool pts = m.pts[j][0] != 0;
		if (pts || *av) {
			const char* et = j ? "2P" : "1P"; const float cap = 20, h = 44, y = 30, a = pts ? MaTexto(et, 0, 0, cap, 0, 0) : 0, b = MaTexto(pts ? m.pts[j] : av, 0, 0, cap, 0, 0), w = max(214.0f, pts ? a + b + 84 : b + 56), x = lado(-601, w);
			MaPlaca(kMaPuntos, 44, 44, x, y, w, h, 1, false); if (pts) { MaTexto(et, x + 26, y + h / 2 + cap / 2, cap, 0, 1); MaTexto(m.pts[j], x + w - 24, y + h / 2 + cap / 2, cap, 1, 1); } else MaTexto(av, x + w / 2, y + h / 2 + cap / 2, cap, .5f, 1);
		}
		if (m.nombre[j]) for (int i = 0; i < 2; ++i) MaPieza(m.gana[j] > i ? kMaGana : kMaVacio, lado(-186 + i * 44.0f, 40), 156, 40, 40, 1, false);
	}
	if (m.rec[0]) {
		const float cap = 24, h = 50, y = 14, a = MaTexto(m.ini, 0, 0, cap, 0, 0), b = MaTexto(m.rec, 0, 0, cap, 0, 0), w = a + b + 26 + 150, x = -w / 2;
		MaPlaca(kMaRecord, 72, 72, x, y, w, h, 1, false); MaTexto(m.ini, x + 75, y + h / 2 + cap / 2, cap, 0, 1); MaTexto(m.rec, x + w - 75, y + h / 2 + cap / 2, cap, 1, 1);
	}
	if (m.reloj >= 0) { const float z = m.suma ? .76f : 1; MaPieza(kMaReloj, -84 * z, 154, 168 * z, 104 * z, 1, false); MaNumero(m.reloj, 2, 0, 154 + 85 * z, 66 * z, .5f, 1); }		// mas chico mientras el juego suma los puntos justo debajo
	for (int j = 0; j < 2; ++j) {		// contador de combos: «3 HIT COMBO» y debajo el dano, en el borde de quien pega
		int n = 0, da = 0, ti = 0; if (!Sf2hdCombo(j, &n, &da, &ti) || ti >= kCoDura || (j && Sf2hdTrainingAsked())) continue;
		const float T = float(ti), s = j ? 1.0f : -1.0f, fuera = CoS(T, float(kCoDura - kCoSale), float(kCoDura)), a = 1 - fuera, ent = CoS(T, 0, 9), en2 = CoS(T, 5, 14), h = entre(54, 70), c1 = h * .62f, c2 = h * .41f, y = entre(212, 228), x0 = fx + entre(4, -48);
		const float wn = MaNumero(n, 1, 0, 0, c1, 0, 0), wt = MaTexto("HIT COMBO", 0, 0, c2, 0, 0), w = wn + wt + h * .16f + h * 1.36f, x = (j ? -x0 - w : x0) + s * (90 * (1 - ent) + 70 * fuera);
		MaPlaca(kMaCombo, 84, 84, x, y, w, h, a * ent, false); const float g = CoS(T, 2, 10), z = 1 + .9f * (1 - g) * (1 - g); MaTexto("HIT COMBO", x + h * .68f + wn + h * .16f, y + h / 2 + c2 / 2, c2, 0, a * ent); MaNumero(n, 1, x + h * .68f, y + h / 2 + c1 / 2, c1, 0, a * ent, z);
		char t[8]; sprintf(t, "%d", da > 999 ? 999 : da); const float h2 = h * .8f, c3 = h2 * .38f, c4 = h2 * .5f, wd = MaTexto("DAMAGE", 0, 0, c3, 0, 0), wv = MaTexto(t, 0, 0, c4, 0, 0), w2 = wd + wv + h2 * .3f + h2 * 1.36f, x2 = (j ? -x0 - w2 : x0) + s * (90 * (1 - en2) + 70 * fuera), y2 = y + h + 3;
		MaPlaca(kMaCombo, 84, 84, x2, y2, w2, h2, a * en2, false); MaTexto("DAMAGE", x2 + h2 * .68f, y2 + h2 / 2 + c3 / 2, c3, 0, a * en2); MaTexto(t, x2 + w2 - h2 * .68f, y2 + h2 / 2 + c4 / 2, c4, 1, a * en2);
	}
	sfMa.luz = 1; MaRonda(m);		// ROUND y FIGHT brillan aunque la escena siga oscura
	sfMa.st->Apply();
}
