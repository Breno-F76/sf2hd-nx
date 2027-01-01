// ---- SF2HD: PORTADA EN 16:9, dibujo (v31, solo presentacion). Lo incluye vid_directx9.cpp tras sf2hd_cine_draw.h y usa su lienzo (1080 de alto). En 4:3 se ve el centro de la pelicula:
// el logo final cae en el mismo pixel que el del juego en las dos vistas, asi que el paso al titulo no salta.
#include "sf2hd_portada.h"
static struct { IDirect3DTexture9 *y, *uv; IDirect3DPixelShader9* ps; int have; bool tried, ok, open; } sfPt = {};
static void SfPortadaSuelta() { RELEASE(sfPt.y) RELEASE(sfPt.uv) RELEASE(sfPt.ps) sfPt.tried = sfPt.ok = false; sfPt.have = -1; }
static void SfPortadaRelease() { SfPortadaSuelta(); Sf2hdPortadaCierra(); sfPt.open = false; }
static bool SfPortadaRecursos()
{
	if (sfPt.tried) return sfPt.ok; sfPt.tried = true; sfPt.have = -1; std::string code, err;
	static const char src[] = "sampler2D sY : register(s0); sampler2D sC : register(s1);\n"
		"float4 main_ps(float2 u : TEXCOORD0, float4 d : COLOR0) : COLOR { float y = (tex2D(sY, u).r * 255.0 - 16.0) / 219.0; float4 q = tex2D(sC, u); float2 c = (float2(q.r, q.a) * 255.0 - 128.0) / 224.0;\n"
		"	return float4(saturate(float3(y + 1.5748 * c.y, y - 0.1873 * c.x - 0.4681 * c.y, y + 1.8556 * c.x)) * d.rgb, 1); }\n";
	sfPt.ok = SUCCEEDED(pD3DDevice->CreateTexture(SF_PORTADA_W, SF_PORTADA_H, 1, D3DUSAGE_DYNAMIC, D3DFMT_L8, D3DPOOL_DEFAULT, &sfPt.y, NULL)) && SUCCEEDED(pD3DDevice->CreateTexture(SF_PORTADA_W / 2, SF_PORTADA_H / 2, 1, D3DUSAGE_DYNAMIC, D3DFMT_A8L8, D3DPOOL_DEFAULT, &sfPt.uv, NULL)) &&
		SfCompile(src, "main_ps", "ps_2_0", code, err) && SUCCEEDED(pD3DDevice->CreatePixelShader((const DWORD*)code.data(), &sfPt.ps));
	if (!sfPt.ok) { SfPortadaSuelta(); sfPt.tried = true; SfLitLog(("portada: la tarjeta no puede con ella; queda la entrada de siempre " + err).c_str()); }
	return sfPt.ok;
}
// Titulo azul en 16:9: el mismo azul del juego a los lados y un borde suave encima, para que las letras que entran desde fuera no salgan de un corte
unsigned Sf2hdTituloFondo();
static void SfTituloLados()
{
	const unsigned f = Sf2hdTituloFondo(); if (!f || !SfCineBegin(true)) return; const D3DCOLOR n = f & 0xffffff, c = n | 0xff000000u; const float a = (sfCi.W - 1440) / 2;
	pD3DDevice->SetTexture(0, NULL); pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2); pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE); pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2); pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	for (int k = 0; k < 2; ++k) { const float x0 = k ? sfCi.W : 0, x1 = k ? sfCi.W - a - 1 : a + 1, x2 = !k && f >> 24 == 255 ? x1 + 110 : x1;
		const SfLoadV q[6] = { CiV(x0, 0, c, 0, 0), CiV(x0, 1080, c, 0, 0), CiV(x1, 0, c, 0, 0), CiV(x1, 1080, c, 0, 0), CiV(x2, 0, n, 0, 0), CiV(x2, 1080, n, 0, 0) }; pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 4, q, sizeof(SfLoadV)); }
	if (f >> 24 == 255) { const float x1 = sfCi.W - a - 1, x2 = x1 - 110;		// a la derecha solo en la franja de CHAMPION EDITION: mas arriba esta la cola del logotipo
		const SfLoadV q[4] = { CiV(x1, 685, c, 0, 0), CiV(x1, 775, c, 0, 0), CiV(x2, 685, n, 0, 0), CiV(x2, 775, n, 0, 0) }; pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof(SfLoadV)); }
	sfCi.st->Apply();
}
static void SfPortadaNegro()
{
	if (!SfCineBegin(true)) return; const D3DCOLOR n = 0xff000000u; const SfLoadV q[4] = { CiV(0, 0, n, 0, 0), CiV(sfCi.W, 0, n, 0, 0), CiV(0, 1080, n, 0, 0), CiV(sfCi.W, 1080, n, 0, 0) };
	pD3DDevice->SetTexture(0, NULL); pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2); pD3DDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE); pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2); pD3DDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE); pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof(SfLoadV)); sfCi.st->Apply();
}
static void SfPortadaDraw()
{
	SfTituloLados();
	const Sf2hdPortada* g = Sf2hdPortadaGet(); const bool wants = g && g->fase && !Sf2hdPortadaFallo();
	if (!wants) { if (sfPt.open) SfPortadaRelease(); return; }
	if (!SfPortadaRecursos()) return; if (!sfPt.open) { Sf2hdPortadaAbre(); sfPt.open = true; sfPt.have = -1; }
	if (g->fase != 2) { if (g->calle) SfPortadaNegro(); return; } const int want = min(int(g->t * SF_PORTADA_FPS), 299);
	if (Sf2hdPortadaHay(want, sfPt.have) >= 0) { D3DLOCKED_RECT a, b;
		if (SUCCEEDED(sfPt.y->LockRect(0, &a, NULL, D3DLOCK_DISCARD))) { if (SUCCEEDED(sfPt.uv->LockRect(0, &b, NULL, D3DLOCK_DISCARD))) { const int n = Sf2hdPortadaCuadro(want, sfPt.have, (BYTE*)a.pBits, a.Pitch, (BYTE*)b.pBits, b.Pitch); if (n >= 0) sfPt.have = n; sfPt.uv->UnlockRect(0); } sfPt.y->UnlockRect(0); } }
	if (sfPt.have < 0) { if (g->t < 5) SfPortadaNegro(); return; }		// todavia no hay ninguno: negro, y si en 5 s no llega, la entrada de siempre
	Sf2hdPortadaSuena(true, g->t); if (!SfCineBegin(g->wide != 0)) return;
	pD3DDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_NONE); pD3DDevice->SetSamplerState(1, D3DSAMP_SRGBTEXTURE, FALSE);
	pD3DDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
	const float x0 = (sfCi.W - 1920) / 2; const D3DCOLOR w = 0xffffffff; const SfLoadV q[4] = { CiV(x0, 0, w, 0, 0), CiV(x0 + 1920, 0, w, 1, 0), CiV(x0, 1080, w, 0, 1), CiV(x0 + 1920, 1080, w, 1, 1) };
	pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE); pD3DDevice->SetTexture(0, sfPt.y); pD3DDevice->SetTexture(1, sfPt.uv); pD3DDevice->SetPixelShader(sfPt.ps); pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, sizeof(SfLoadV));
	pD3DDevice->SetTexture(1, NULL); pD3DDevice->SetPixelShader(NULL); sfCi.st->Apply();
}
