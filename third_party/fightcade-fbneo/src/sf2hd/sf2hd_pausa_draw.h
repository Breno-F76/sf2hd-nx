// ---- SF2HD: MENU DE PAUSA, dibujo (solo presentacion). Se incluye una sola vez, desde vid_directx9.cpp, tras sf2hd_versus_draw.h (usa sus
// ayudantes). Negro y dorado como los menus del entrenamiento (sf2hd_lua_kit.h) y a la resolucion de la ventana. La logica: sf2hd_pausa.h.
#include "sf2hd_pausa_ui.h"
enum { PF_TITULO, PF_FILA, PF_CELDA, PF_CHICA, PF_MINI, PF_N };
static struct { ID3DXFont *f[PF_N], *flecha[PF_N]; int px[PF_N]; float u; IDirect3DStateBlock9* st; } sfPa = {};
static void SfPausaFonts() { for (int i = 0; i < PF_N; ++i) { RELEASE(sfPa.f[i]) RELEASE(sfPa.flecha[i]) } }
static void SfPausaRelease() { SfPausaFonts(); RELEASE(sfPa.st) sfPa.u = 0; }
#define PA_ORO     0xFFF4B746
#define PA_TINTA   0xFF1A1106
#define PA_CLARO   0xFFF1ECE1
#define PA_CUERPO  0xFFD9D3C7
#define PA_GRIS    0xFFB9B3A8
#define PA_APAGADO 0xFF8C857A
static inline bool SfPaFlecha(wchar_t c) { return c >= 0x2190 && c <= 0x2193; }		// la letra del menu no trae flechas: van con Arial
// Escribe (o solo mide) una linea que puede llevar flechas. Devuelve el ancho.
static float SfPaRun(int f, const wchar_t* s, float x, float y0, float y1, D3DCOLOR c, bool draw)
{
	float w = 0; wchar_t b[128];
	for (int i = 0; s[i];) {
		const bool a = SfPaFlecha(s[i]); int n = 0; while (s[i] && SfPaFlecha(s[i]) == a && n < 127) b[n++] = s[i++]; b[n] = 0;
		int fin = 0; if (!a) while (fin < n && b[n - 1 - fin] == L' ') ++fin;		// DrawText no cuenta los espacios del final
		ID3DXFont* k = a ? sfPa.flecha[f] : sfPa.f[f]; const float e = SfVsWidth(k, b) + fin * sfPa.px[f] * .20f; if (draw) SfVsText(k, b, x + w, y0, x + w + e, y1, DT_LEFT | DT_VCENTER, c); w += e;
	}
	return w;
}
static float SfPaText(int f, const wchar_t* s, float x0, float x1, float y0, float y1, int align, D3DCOLOR c)		// align 0 izquierda, 1 centro, 2 derecha. Si no cabe, con una letra menor
{
	float w = SfPaRun(f, s, 0, 0, 0, 0, false); while (w > x1 - x0 && f + 1 < PF_N) w = SfPaRun(++f, s, 0, 0, 0, 0, false);
	SfPaRun(f, s, floorf(align == 0 ? x0 : align == 1 ? (x0 + x1 - w) * .5f : x1 - w), y0, y1, c, true); return w;
}
static void SfPaBox(float x0, float y0, float x1, float y1, D3DCOLOR a, D3DCOLOR b) { SfVsBox(floorf(x0 + .5f), floorf(y0 + .5f), floorf(x1 + .5f), floorf(y1 + .5f), a, b); }
static void SfPaEdge(float x0, float y0, float x1, float y1, float e, D3DCOLOR c) { SfPaBox(x0, y0, x1, y0 + e, c, c); SfPaBox(x0, y1 - e, x1, y1, c, c); SfPaBox(x0, y0 + e, x0 + e, y1 - e, c, c); SfPaBox(x1 - e, y0 + e, x1, y1 - e, c, c); }
static void SfPaFoco(float x0, float y0, float x1, float y1) { SfPaBox(x0, y0, x1, y1, 0xFFFECC6E, 0xFFECA12A); }
// Pie: parejas tecla + texto, centradas. Con la letra chica o, si no caben, con la menor.
struct SfPaTecla { const wchar_t* tecla; const wchar_t* texto; };
static void SfPaPie(const SfPaTecla* t, int n, float x0, float x1, float yc, float U)
{
	for (int f = PF_CHICA; f < PF_N; ++f) {
		const float h = sfPa.px[f] * .62f, pad = 12 * U, e = 10 * U, sep = 30 * U; float w = -sep; for (int i = 0; i < n; ++i) w += SfPaRun(f, t[i].tecla, 0, 0, 0, 0, false) + 2 * pad + e + SfPaRun(f, t[i].texto, 0, 0, 0, 0, false) + sep;
		if (w > x1 - x0 && f + 1 < PF_N) continue;
		float x = floorf((x0 + x1 - w) * .5f);
		for (int i = 0; i < n; ++i) {
			const float a = SfPaRun(f, t[i].tecla, 0, 0, 0, 0, false) + 2 * pad; SfPaBox(x, yc - h, x + a, yc + h, 0xC0221C16, 0xC0221C16); SfPaEdge(x, yc - h, x + a, yc + h, max(1.0f, floorf(1.6f * U + .5f)), 0xFF968F84);
			SfPaRun(f, t[i].tecla, floorf(x + pad), yc - h, yc + h, PA_CLARO, true); x += a + e; x += SfPaRun(f, t[i].texto, floorf(x), yc - h, yc + h, PA_GRIS, true) + sep;
		}
		return;
	}
}
static void SfPausaDraw()
{
	const Sf2hdPausaUi* ui = Sf2hdPausaGetUi(); if (!ui->modo && !ui->previo) return;
	IDirect3DSurface9* bb = NULL; D3DSURFACE_DESC d = {}; if (FAILED(pD3DDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &bb))) return;
	bb->GetDesc(&d); bb->Release(); RECT box; GetClientRect(hVidWnd, &box); const float W = float(min(int(d.Width), int(box.right - box.left))), H = float(min(int(d.Height), int(box.bottom - box.top))); if (W <= 0 || H <= 0) return;		// la misma caja en la que se pinta la imagen
	const float u = min(H, W * .75f) / 1080.0f * (ui->red ? .64f : 1.0f);		// la medida sale de la caja 4:3, que cabe en las dos vistas: el panel no salta al cambiar
	if (sfPa.u != u) { SfPausaFonts(); sfPa.u = u; }
	for (int i = 0; i < PF_N; ++i) if (!sfPa.f[i]) {		// mientras se mantiene START, un tamano por cuadro; al abrir, los que falten
		if (!sfLoad.fontsAdded) { sfLoad.fontsAdded = true; AddFontResourceExA("sf2hd/lanzador/fuentes/BarlowCondensed-SemiBold.ttf", FR_PRIVATE, 0); AddFontResourceExA("sf2hd/lanzador/fuentes/BarlowCondensed-ExtraBoldItalic.ttf", FR_PRIVATE, 0); }
		static const float alto[PF_N] = { 62, 50, 40, 32, 26 }; int px = int(alto[i] * u + .5f); if (px < 11) px = 11; sfPa.px[i] = px;
		D3DXCreateFontW(pD3DDevice, px, 0, FW_SEMIBOLD, 1, FALSE, DEFAULT_CHARSET, OUT_TT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, SfFuente(L"Barlow Condensed SemiBold"), &sfPa.f[i]);
		D3DXCreateFontW(pD3DDevice, px * 9 / 10, 0, FW_BOLD, 1, FALSE, DEFAULT_CHARSET, OUT_TT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial", &sfPa.flecha[i]);
		if (!sfPa.f[i] || !sfPa.flecha[i]) return;
		sfPa.f[i]->PreloadCharacters(32, 126);
		if (!ui->modo) return;
	}
	if (!ui->modo) return;
	if (!sfPa.st && FAILED(pD3DDevice->CreateStateBlock(D3DSBT_ALL, &sfPa.st))) { sfPa.st = NULL; return; }
	sfPa.st->Capture();
	pD3DDevice->SetPixelShader(NULL); pD3DDevice->SetVertexShader(NULL); pD3DDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
	pD3DDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_ZENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_LIGHTING, FALSE); pD3DDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	pD3DDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE); pD3DDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	const bool red = ui->red != 0, ctl = ui->modo == 2; const float e = max(1.0f, floorf(2 * u + .5f)), cab = 104 * u, pie = red ? 68 * u : 128 * u, sigue = red ? 50 * u : 0, fila = ctl ? 54 * u : 92 * u;
	const float w = (ctl ? (ui->cols == 2 ? 1240 : 760) : ui->modo == 3 ? 960 : 860) * u, cuerpo = ctl ? (ui->cols == 2 ? 58 * u : 14 * u) + 12 * fila + 14 * u : ui->modo == 3 ? 290 * u : Sf2hdPausaFilas(ui) * fila + 36 * u, h = cab + sigue + cuerpo + pie;
	if (!red) SfVsBox(0, 0, W, H, 0x9A000000, 0xB4000000);
	const float x0 = floorf(red ? max(W * .012f, 12.0f) : (W - w) * .5f), y0 = floorf(red ? max(H * .20f, min(H * .26f, H * .97f - h)) : (H - h) * .5f), x1 = floorf(x0 + w), y1 = floorf(y0 + h);
	SfPaBox(x0 - 3 * e, y0 - 2 * e, x1 + 3 * e, y1 + 4 * e, 0x50000000, 0x50000000);
	SfPaBox(x0, y0, x1, y1, red ? 0xE6171310 : 0xFA171310, red ? 0xE80C0907 : 0xFB0C0907);
	SfPaBox(x0, y0, x1, y0 + cab, 0xFF2E2419, 0xFF1D1610); SfPaBox(x0, y0 + cab - 2 * e, x1, y0 + cab, PA_ORO, PA_ORO); SfPaEdge(x0, y0, x1, y1, e, 0xFF4B4136); SfPaBox(x0, y1 - pie, x1, y1 - pie + e, 0xFF4B4136, 0xFF4B4136);
	const float m = 40 * u, a0 = x0 + 16 * u, a1 = x1 - 16 * u; float y = y0 + cab;
	const wchar_t* titulo = ctl ? SfT(SFT_PA_CONTROLES) : ui->modo == 3 ? SfT(ui->alMenu ? SFT_PA_PREG_MENU : SFT_PA_PREG_JUEGO) : SfT(red ? SFT_PA_TITULO_RED : SFT_PA_TITULO);
	SfPaText(PF_TITULO, titulo, x0 + m, x1 - m, y0, y0 + cab - 2 * e, 1, PA_CLARO);
	if (red) { SfPaBox(x0 + e, y, x1 - e, y + sigue, 0x2EFFC872, 0x2EFFC872); SfPaText(PF_CHICA, SfT(SFT_PA_SIGUE), x0 + m * .5f, x1 - m * .5f, y, y + sigue, 1, PA_ORO); y += sigue; }
	if (ui->modo == 1) {
		y += 18 * u;
		for (int q = 0; q < Sf2hdPausaFilas(ui); ++q, y += fila) {
			const int i = Sf2hdPausaFila(ui, q); const bool on = ui->sel == i; const float r0 = y + 4 * u, r1 = y + fila - 4 * u; const D3DCOLOR c = on ? PA_TINTA : PA_CUERPO; if (on) SfPaFoco(a0, r0, a1, r1); else SfPaBox(a0, r0, a1, r1, 0x0BFFF0D8, 0x0BFFF0D8);
			static const SfTxt t[5] = { SFT_PA_CONTINUAR, SFT_PA_PANTALLA, SFT_PA_CONTROLES, SFT_PA_SALIR_MENU, SFT_PA_VELOCIDAD }; float room = a1 - m;
			if (i == 1) {		// 16:9 y 4:3 a la vista; la elegida, marcada
				static const wchar_t* const v[2] = { L"16:9", L"4:3" }; const float bw = 128 * u, bh = 28 * u, yc = (r0 + r1) * .5f; const int hoy = ui->vista == 1 ? 0 : ui->vista == 0 ? 1 : -1; float bx = a1 - 22 * u - 2 * bw - 10 * u; room = bx - 20 * u;
				for (int k = 0; k < 2; ++k, bx += bw + 10 * u) {
					const bool si = hoy == k; if (si) SfPaBox(bx, yc - bh, bx + bw, yc + bh, on ? PA_TINTA : 0xFF3A2D1A, on ? PA_TINTA : 0xFF2A2013); SfPaEdge(bx, yc - bh, bx + bw, yc + bh, e, si ? (on ? PA_TINTA : PA_ORO) : on ? 0xFF8A5C17 : 0xFF4B4136);
					SfPaText(PF_CELDA, v[k], bx, bx + bw, yc - bh, yc + bh, 1, si ? PA_ORO : on ? 0xFF5A3A0C : PA_APAGADO); }
			}
			if (i == 4) {		// velocidad: el valor entre flechas; la que no lleva a ningun sitio, apagada
				const float bw = 266 * u, bh = 28 * u, fw = 44 * u, yc = (r0 + r1) * .5f, b1 = a1 - 22 * u, b0 = b1 - bw; room = b0 - 20 * u; wchar_t n[24]; if (ui->vel > 0) _snwprintf(n, 23, L"+%d %%", ui->vel * 10); else wcsncpy(n, SfT(SFT_PA_NORMAL), 23); n[23] = 0;
				SfPaBox(b0, yc - bh, b1, yc + bh, on ? PA_TINTA : 0xFF3A2D1A, on ? PA_TINTA : 0xFF2A2013); SfPaEdge(b0, yc - bh, b1, yc + bh, e, on ? PA_TINTA : PA_ORO); SfPaText(PF_CELDA, n, b0 + fw, b1 - fw, yc - bh, yc + bh, 1, PA_ORO);
				SfPaText(PF_CHICA, L"\x2190", b0, b0 + fw, yc - bh, yc + bh, 1, ui->vel > 0 ? PA_ORO : 0xFF6B5A3A); SfPaText(PF_CHICA, L"\x2192", b1 - fw, b1, yc - bh, yc + bh, 1, ui->vel < 5 ? PA_ORO : 0xFF6B5A3A);
			}
			SfPaText(PF_FILA, SfT(i == 3 && !ui->alMenu ? SFT_PA_SALIR_JUEGO : t[i]), a0 + m * .7f, room, r0, r1, 0, c);
		}
	} else if (ctl) {
		const bool dos = ui->cols == 2; const float n1 = a0 + (dos ? 340 : 290) * u, cw = (a1 - n1) / ui->cols;
		if (dos) { for (int p = 0; p < 2; ++p) SfPaText(PF_CHICA, SfT(p ? SFT_PA_J2 : SFT_PA_J1), n1 + p * cw, n1 + (p + 1) * cw, y + 12 * u, y + 56 * u, 1, ui->col == p ? PA_ORO : PA_GRIS); y += 58 * u; } else y += 14 * u;
		for (int k = 0; k < 12; ++k, y += fila) {
			const float r0 = y + 2 * u, r1 = y + fila - 2 * u; const bool mia = ui->fila == k; SfPaBox(a0, r0, a1, r1, mia ? 0x2EFFC872 : 0x0BFFF0D8, mia ? 0x2EFFC872 : 0x0BFFF0D8);
			SfPaText(PF_CELDA, SfT(SfTxt(SFT_PA_ACCION + k)), a0 + 20 * u, n1 - 10 * u, r0, r1, 0, mia ? PA_CLARO : PA_CUERPO);
			for (int p = 0; p < ui->cols; ++p) {
				const bool on = mia && ui->col == p, espera = on && ui->espera; const float c0 = n1 + p * cw + 5 * u, c1 = n1 + (p + 1) * cw - 5 * u; const unsigned t = ui->ahora - ui->tCambio; const bool nueva = !espera && (ui->cambio[0] == p * 12 + k || ui->cambio[1] == p * 12 + k) && t < 1600;
				if (espera) { const unsigned q = (ui->ahora - ui->tEspera) % 900; const float l = q < 450 ? q / 450.0f : (900 - q) / 450.0f; SfPaBox(c0, r0, c1, r1, 0xFF2A2013, 0xFF1D1610); SfPaEdge(c0, r0, c1, r1, 2 * e, D3DCOLOR_ARGB(int(110 + 145 * l), 0xFE, 0xCC, 0x6E)); SfPaText(PF_CHICA, SfT(SFT_PA_PULSA), c0 + 8 * u, c1 - 8 * u, r0, r1, 1, 0xFFFECC6E); continue; }
				if (on) SfPaFoco(c0, r0, c1, r1); else SfPaEdge(c0, r0, c1, r1, e, nueva ? 0xFFF4B746 : 0xFF3D352C);
				SfPaText(PF_CELDA, ui->nombre[p][k], c0 + 8 * u, c1 - 8 * u, r0, r1, 1, on ? PA_TINTA : nueva ? PA_ORO : PA_CLARO);
			}
		}
	} else {
		SfPaText(PF_CELDA, SfT(red ? SFT_PA_AVISO_RED : SFT_PA_AVISO), x0 + m, x1 - m, y + 36 * u, y + 116 * u, 1, red ? 0xFFFFBE48 : PA_CUERPO);
		const float bw = (w - 2 * m - 24 * u) * .5f, b0 = y + 152 * u, b1 = b0 + 88 * u;
		for (int i = 0; i < 2; ++i) { const float bx = x0 + m + i * (bw + 24 * u); const bool on = ui->si == i; if (on) SfPaFoco(bx, b0, bx + bw, b1); else { SfPaBox(bx, b0, bx + bw, b1, 0x14FFF0D8, 0x14FFF0D8); SfPaEdge(bx, b0, bx + bw, b1, e, 0xFF4B4136); }
			SfPaText(PF_FILA, SfT(i ? SFT_VS_SI : SFT_VS_NO), bx, bx + bw, b0, b1, 1, on ? PA_TINTA : PA_CUERPO); }
	}
	// pie: las teclas que valen ahora
	const wchar_t *intro = SfT(SfTxt(SFT_PA_TECLAS + 1)), *esc = SfT(SfTxt(SFT_PA_TECLAS + 4)); const float p0 = y1 - pie, yc = red ? p0 + pie * .52f : p0 + 38 * u;
	if (ui->espera) { const SfPaTecla t[1] = { { esc, SfT(SFT_PA_CANCELAR) } }; SfPaPie(t, 1, x0 + 14 * u, x1 - 14 * u, yc, u); }
	else {
		SfPaTecla t[3] = { { ctl && ui->cols == 2 ? L"\x2191\x2193\x2190\x2192" : ui->modo == 3 ? L"\x2190\x2192" : L"\x2191\x2193", SfT(SFT_PA_ELEGIR) }, { red && ui->mando ? ui->nombre[0][7] : intro, SfT(ctl ? SFT_PA_CAMBIAR : SFT_PA_ACEPTAR) }, { red && ui->mando ? ui->nombre[0][8] : esc, SfT(ui->modo == 1 ? SFT_PA_CERRAR : SFT_PA_VOLVER) } };
		SfPaPie(t, 3, x0 + 14 * u, x1 - 14 * u, yc, u);
	}
	if (!red && !ui->espera) {		// los mismos pasos con los controles del juego: el boton que cada uno tiene puesto en patada debil (A de fabrica), patada media (B) y START, como en el menu principal
		const wchar_t (*b)[40] = ui->nombre[ui->quien]; const SfPaTecla t[3] = { { b[7], SfT(ctl ? SFT_PA_CAMBIAR : SFT_PA_ACEPTAR) }, { b[8], SfT(ui->modo == 1 ? SFT_PA_CERRAR : SFT_PA_VOLVER) }, { b[10], SfT(SFT_PA_CERRAR) } };
		SfPaPie(t, ui->modo == 1 ? 2 : 3, x0 + 14 * u, x1 - 14 * u, p0 + 92 * u, u); }
	sfPa.st->Apply();
}
