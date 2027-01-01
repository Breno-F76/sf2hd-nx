// SF2HD v31 STAGE 3D: grupos con "delante": 1. Lo incluye sf2hd_stage3d_gpu.h.
// Son partes del escenario que van entre los luchadores y el marcador (la reja y el cabrestante de Zangief, la cadena de Ken). Se dibujan aparte, sobre
// transparente, y se ponen encima del cuadro ya iluminado: los poderes las alumbran como al resto de la malla. Sin estado; un escenario que no las usa no crea nada.
#pragma once
static const char* SfFrontHlsl() { return
"sampler2D fr : register(s0); sampler2D aux : register(s1); float4 modo : register(c0);\n"      // modo.x = hay aux: 1 con color o 9 = marcador (el escenario es 1 en negro)
"float4 main(float2 t : TEXCOORD0) : COLOR { float4 c = tex2Dlod(fr, float4(t, 0, 0)); clip(c.a - 0.5 / 255);\n"
"  float4 q = tex2Dlod(aux, float4(t, 0, 0)); float m = floor(q.a * 255 + 0.5), hud = (abs(m - 1) < 0.5 && q.r >= 0.25 && t.y < 720.0 / 1024) || abs(m - 9) < 0.5 ? modo.x : 0; return c * (1 - hud); }\n"; }

static struct { IDirect3DSurface9* color; IDirect3DTexture9* tex; bool on, bad; } sfFront;      // on: este cuadro las lleva (la pasada fina no pinta fondo encima)
static void SfBordesRelease();
static void SfFrontRelease() { SfBordesRelease(); RELEASE(sfFront.color) RELEASE(sfFront.tex) sfFront.on = sfFront.bad = false; }
static bool SfFrontAny(const Sf2hdStage3d& d) { for (auto const& q : d.groups) if (q.front) return true; return false; }
// La silueta de los grupos con "rayos": 0 en sfFront.tex (alfa), antes de que SfStage3dFront lo use. false = este cuadro no lleva ninguno.
static bool SfFrontSolid(const sf2hd::stage3d_frame& f, const RECT& rows)
{
	SfStage3dGpu& g = sfStage; auto& s = sfFront; if (s.bad || g.state != 3 || !g.def || f.config != &g.def->core) return false; const Sf2hdStage3d& d = Sf2hdStage3dNow(*g.def, f);
	bool any = false; for (auto const& q : d.groups) any = any || (q.solid && (!q.conds || (q.conds & f.conds)) && !(q.nots & f.conds) && !(q.round && q.round != (f.second ? 2 : 1))); if (!any) return false;
	D3DSURFACE_DESC z; if (!s.color && (FAILED(g.color->GetDesc(&z)) || FAILED(pD3DDevice->CreateRenderTarget(SF3D_VW, SF3D_VH, D3DFMT_A8R8G8B8, z.MultiSampleType, z.MultiSampleQuality, FALSE, &s.color, NULL)) || FAILED(pD3DDevice->CreateTexture(2048, 1024, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &s.tex, NULL)))) { SfFrontRelease(); s.bad = true; return false; }
	SfStage3dView w = { s.color, g.depth, SF3D_VW, SF3D_VH, 1, 0, 1, 0, { 1, 1, 0, 0 }, true, true }; IDirect3DSurface9* t = NULL;
	pD3DDevice->BeginScene(); const bool ok = SfStage3dDraw(f, rows, 0, &w) && SUCCEEDED(s.tex->GetSurfaceLevel(0, &t)) && SUCCEEDED(pD3DDevice->StretchRect(s.color, &rows, t, &rows, D3DTEXF_NONE)); RELEASE(t) pD3DDevice->EndScene(); sfFrontTex = s.tex; return ok;
}
// Las pone encima de `to` (el cuadro iluminado, o el lienzo si no hay luz). aux = NULL: sin luz nada separa el marcador, asi que solo se dibuja por debajo de el (fila 48).
static void SfStage3dFront(IDirect3DTexture9* to, IDirect3DTexture9* aux)
{
	SfRainFront(to, aux);      // lluvia: los trazos cercanos
	const sf2hd::stage3d_frame* f = Sf2hdStage3dFrame(); SfStage3dGpu& g = sfStage; auto& s = sfFront; s.on = false; if (!to || s.bad || !f || !g.front || g.state != 3 || !g.def || f->config != &g.def->core) return;
	bool any = false; for (auto const& q : g.def->groups) any = any || (q.front && (!q.conds || (q.conds & f->conds)) && (q.piece < 0 || SfCarAny(q))); if (!any) return;
	D3DSURFACE_DESC d; if (!s.color && (FAILED(g.color->GetDesc(&d)) || FAILED(pD3DDevice->CreateRenderTarget(SF3D_VW, SF3D_VH, D3DFMT_A8R8G8B8, d.MultiSampleType, d.MultiSampleQuality, FALSE, &s.color, NULL)) || FAILED(pD3DDevice->CreateTexture(2048, 1024, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &s.tex, NULL)))) { SfFrontRelease(); s.bad = true; return; }
	RECT rows = { 0, 0, SF3D_VW, SF3D_VH }; if (aux) rows = SfFilas(0); else rows.top = 192; SfStage3dView w = { s.color, g.depth, SF3D_VW, SF3D_VH, 1, 0, 1, 0, { 1, 1, 0, 0 }, true };
	pD3DDevice->BeginScene(); IDirect3DSurface9 *back = NULL, *old = NULL, *t = NULL, *o = NULL; bool ok = SfStage3dDraw(*f, rows, 0, &w) && SUCCEEDED(s.tex->GetSurfaceLevel(0, &t)) && SUCCEEDED(pD3DDevice->StretchRect(s.color, &rows, t, &rows, D3DTEXF_NONE)) && SUCCEEDED(to->GetSurfaceLevel(0, &o)); RELEASE(t)
	if (ok) { pD3DDevice->GetRenderTarget(0, &back); pD3DDevice->GetDepthStencilSurface(&old); g.saved->Capture(); pD3DDevice->SetDepthStencilSurface(NULL); pD3DDevice->SetRenderTarget(0, o); const D3DVIEWPORT9 vp = { 0, 0, SF3D_VW, SF3D_VH, 0.0f, 1.0f }; pD3DDevice->SetViewport(&vp); pD3DDevice->SetScissorRect(&rows);
		static const DWORD rs[][2] = { { D3DRS_ZENABLE, FALSE }, { D3DRS_CULLMODE, D3DCULL_NONE }, { D3DRS_FILLMODE, D3DFILL_SOLID }, { D3DRS_ALPHATESTENABLE, FALSE }, { D3DRS_STENCILENABLE, FALSE }, { D3DRS_FOGENABLE, FALSE }, { D3DRS_SRGBWRITEENABLE, FALSE }, { D3DRS_COLORWRITEENABLE, 7 }, { D3DRS_BLENDOP, D3DBLENDOP_ADD }, { D3DRS_SEPARATEALPHABLENDENABLE, FALSE }, { D3DRS_SRCBLEND, D3DBLEND_ONE }, { D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA }, { D3DRS_ALPHABLENDENABLE, TRUE }, { D3DRS_SCISSORTESTENABLE, TRUE } };
		for (auto const& r : rs) pD3DDevice->SetRenderState(D3DRENDERSTATETYPE(r[0]), r[1]); SfSunSampler(0, s.tex, false); SfSunSampler(1, aux, false); pD3DDevice->SetVertexDeclaration(g.quadDecl); pD3DDevice->SetVertexShader(g.quadVs); pD3DDevice->SetPixelShader(g.front); const float c[4] = { aux ? 1.0f : 0.0f, 0, 0, 0 }; pD3DDevice->SetPixelShaderConstantF(0, c, 1);
		const float px = 1.0f / SF3D_VW, py = 1.0f / SF3D_VH, u = 0.75f, v = 0.875f, q[16] = { -1 - px, 1 + py, 0, 0, 1 - px, 1 + py, u, 0, -1 - px, -1 + py, 0, v, 1 - px, -1 + py, u, v }; s.on = SUCCEEDED(pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16));
		for (int i = 0; i < 2; ++i) pD3DDevice->SetTexture(i, NULL); pD3DDevice->SetRenderTarget(0, back); pD3DDevice->SetDepthStencilSurface(old); RELEASE(back) RELEASE(old) g.saved->Apply(); }
	else s.bad = true; RELEASE(o) pD3DDevice->EndScene();
}
