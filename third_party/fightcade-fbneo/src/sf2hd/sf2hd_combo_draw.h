// ---- SF2HD: rotulo del CONTADOR DE COMBOS («3 HIT COMBO» y debajo el dano), bajo el nombre de quien pega. Solo presentacion. Se incluye una sola vez, desde
// vid_directx9.cpp. La cuenta la lleva core/sf2hd_combo.h; el tiempo es el del juego (se para con la pausa). Letras: sf2hd/versus/combo.png, las del marcador.
extern int Sf2hdCombo(int, int*, int*, int*);
static const short kCoNum[10][4] = { { 4, 4, 159, 217 }, { 173, 4, 108, 211 }, { 291, 4, 162, 214 }, { 463, 4, 153, 217 }, { 626, 4, 169, 214 }, { 805, 4, 154, 213 }, { 969, 4, 157, 217 }, { 1136, 4, 148, 211 }, { 1294, 4, 157, 218 }, { 1461, 4, 154, 217 } };
static const short kCoHit[4] = { 4, 232, 793, 147 }, kCoDano[4] = { 809, 232, 370, 88 };
static const short kCoMini[10][4] = { { 1191, 232, 70, 96 }, { 1269, 232, 48, 94 }, { 1325, 232, 72, 95 }, { 1405, 232, 68, 96 }, { 1481, 232, 74, 95 }, { 1563, 232, 68, 94 }, { 1639, 232, 69, 96 }, { 1716, 232, 65, 94 }, { 1789, 232, 69, 96 }, { 1866, 232, 68, 96 } };
static const float kCoW = 2048, kCoH = 512; static const int kCoDura = 132, kCoSale = 14;
static struct { IDirect3DTexture9* tex; IDirect3DStateBlock9* st; bool tried; } sfCb = {};
static void SfComboRelease() { RELEASE(sfCb.tex) RELEASE(sfCb.st) sfCb.tried = false; }
static IDirect3DTexture9* CoCarga(const char* path)		// con reducciones (se dibuja a menos de la mitad) y el color ya multiplicado por su transparencia, para que no quede halo
{
	int w = 0, h = 0, n = 0; unsigned char* px = stbi_load(path, &w, &h, &n, 4); if (!px) return NULL; IDirect3DTexture9 *s = NULL, *t = NULL; D3DLOCKED_RECT lr;
	if (w == int(kCoW) && h == int(kCoH) && SUCCEEDED(pD3DDevice->CreateTexture(w, h, 4, 0, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &s, NULL)) && SUCCEEDED(s->LockRect(0, &lr, NULL, 0))) {
		for (int y = 0; y < h; ++y) { DWORD* d = (DWORD*)((BYTE*)lr.pBits + y * lr.Pitch); const unsigned char* p = px + size_t(y) * w * 4; for (int x = 0; x < w; ++x, p += 4) { const int a = p[3]; d[x] = D3DCOLOR_ARGB(a, p[0] * a / 255, p[1] * a / 255, p[2] * a / 255); } }
		s->UnlockRect(0);
		if (FAILED(D3DXFilterTexture(s, NULL, 0, D3DX_FILTER_BOX)) || FAILED(pD3DDevice->CreateTexture(w, h, 4, 0, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &t, NULL)) || FAILED(pD3DDevice->UpdateTexture(s, t))) { RELEASE(t) t = NULL; }
	}
	RELEASE(s) stbi_image_free(px); return t;
}
static float CoS(float t, float a, float b) { const float k = t <= a ? 0 : t >= b ? 1 : (t - a) / (b - a); return 1 - (1 - k) * (1 - k) * (1 - k); }		// entra rapido y frena
static void CoPon(const short* r, float x, float y, float e, float a, bool blanco)		// (x, y) = esquina; e = pixeles de pantalla por pixel del dibujo
{
	if (a <= 0) return; const int k = int((a > 1 ? 1 : a) * 255); const D3DCOLOR c = blanco ? D3DCOLOR_ARGB(k, 255, 250, 225) : D3DCOLOR_ARGB(k, k, k, k);
	SfLoadQuad(sfCb.tex, x, y, x + r[2] * e, y + r[3] * e, r[0] / kCoW, r[1] / kCoH, (r[0] + r[2]) / kCoW, (r[1] + r[3]) / kCoH, c, c, c, c);
}
static void CoBlanco(bool si)
{
	pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, si ? D3DTOP_SELECTARG2 : D3DTOP_MODULATE);
	pD3DDevice->SetRenderState(D3DRS_SRCBLEND, si ? D3DBLEND_SRCALPHA : D3DBLEND_ONE); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, si ? D3DBLEND_ONE : D3DBLEND_INVSRCALPHA);
}
static void SfComboDraw(const d3dvertex* caja)		// caja: la imagen 4:3, donde va el marcador
{
	if (!sfCb.tried) { sfCb.tried = true; sfCb.tex = CoCarga("sf2hd/versus/combo.png"); } if (!sfCb.tex) return;		// al arrancar, no en el primer combo: leerla cuesta un tiron
	int n[2], d[2], t[2]; bool hay = false;		// en el entrenamiento, el sitio del 2P lo ocupa el panel de Ulgrot
	for (int j = 0; j < 2; ++j) { if (!Sf2hdCombo(j, &n[j], &d[j], &t[j]) || t[j] >= kCoDura || (j && Sf2hdTrainingAsked())) t[j] = -1; else hay = true; }
	if (!hay) return;
	if (!sfCb.st && FAILED(pD3DDevice->CreateStateBlock(D3DSBT_ALL, &sfCb.st))) { sfCb.st = NULL; return; }
	sfCb.st->Capture();
	pD3DDevice->SetPixelShader(NULL); pD3DDevice->SetVertexShader(NULL); pD3DDevice->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
	pD3DDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_ZENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_LIGHTING, FALSE); pD3DDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	pD3DDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); pD3DDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
	pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE); pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE); pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE); pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE); pD3DDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	pD3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
	pD3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
	const float X0 = caja[0].x, Y0 = caja[0].y, W = caja[1].x - X0, H = caja[2].y - Y0, u = H / 1080, e = .42f * u;
	for (int j = 0; j < 2; ++j) if (t[j] >= 0) {
		const float T = float(t[j]), lado = j ? 1.0f : -1.0f, fuera = CoS(T, float(kCoDura - kCoSale), float(kCoDura)), vis = 1 - fuera;		// entra y sale por su lado
		const int dg[2] = { n[j] / 10, n[j] % 10 }, i0 = dg[0] ? 0 : 1; float an = 0; for (int i = i0; i < 2; ++i) an += (kCoNum[dg[i]][2] - (i == 0 ? 12 : 0)) * e;
		const float hueco = 10 * e, ancho = an + hueco + kCoHit[2] * e, x = (j ? X0 + W * 347.5f / 384 - ancho : X0 + W * 37 / 384) + lado * 46 * u * fuera, y = Y0 + 224 * u;
		CoBlanco(false);
		const float p = CoS(T, 2, 11); CoPon(kCoHit, x + an + hueco + lado * 70 * u * (1 - p), y + 62 * e, e, min(p * 1.4f, 1.0f) * vis, false);
		const float q = CoS(T, 7, 16); { int v = d[j] > 999 ? 999 : d[j]; int c[3] = { v / 100, v / 10 % 10, v % 10 }, k0 = c[0] ? 0 : c[1] ? 1 : 2; float aw = (kCoDano[2] + 22) * e; for (int k = k0; k < 3; ++k) aw += (kCoMini[c[k]][2] - 4) * e;
			float xx = (j ? x + ancho - aw : x) + lado * 50 * u * (1 - q); const float yy = y + 234 * e; CoPon(kCoDano, xx, yy, e, q * vis, false); xx += (kCoDano[2] + 22) * e; for (int k = k0; k < 3; ++k) { CoPon(kCoMini[c[k]], xx, yy - 5 * e, e, q * vis, false); xx += (kCoMini[c[k]][2] - 4) * e; } }
		const float g = CoS(T, 0, 8), z = 1 + .95f * (1 - g) * (1 - g), cx = x + an / 2, cy = y + 104 * e, br = T < 4 ? 0 : max(0.0f, 1 - (T - 4) / 11);		// el numero cae desde grande y destella al clavarse
		for (int b = 0; b < 2; ++b) { if (b) { if (br <= 0) break; CoBlanco(true); } float xx = cx - an / 2 * z; for (int i = i0; i < 2; ++i) { const short* r = kCoNum[dg[i]]; CoPon(r, xx, cy - 104 * e * z, e * z, (b ? br * .85f : min(1.0f, (T + 1) / 4)) * vis, b != 0); xx += (r[2] - (i == 0 ? 12 : 0)) * e * z; } }
	}
	sfCb.st->Apply();
}
