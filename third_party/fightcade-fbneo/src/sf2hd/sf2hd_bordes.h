// SF2HD v31: BORDES DE LOS LUCHADORES SUAVIZADOS (solo modo 3D). Lo incluye sf2hd_stage3d_gpu.h.
// Con luz, cada luchador se pinta en el lienzo de 1536x896 con la silueta dura (un punto es suyo o no lo es) y al ampliarlo se ven los escalones. Aqui, ya iluminado
// el cuadro, se mira que puntos son suyos (material 2 o 3 de aux), se calcula por donde pasa de verdad el borde y se mezclan solo los puntos de esa linea con los de
// al lado. Ni sprites ni memoria nueva por personaje: una copia de la caja de los dos y una pasada en esa caja. Sin estado; si algo falla, el cuadro queda como estaba.
#pragma once
static const char* SfBordesHlsl() { return
"sampler2D luz : register(s0); sampler2D aux : register(s1); static const float2 px = float2(1.0 / 2048, 1.0 / 1024);\n"
"float mat(float2 t) { float m = floor(tex2Dlod(aux, float4(t, 0, 0)).a * 255 + 0.5); return m == 2 || m == 3 ? m : 0; }\n"
"float4 main(float2 t : TEXCOORD0) : COLOR {\n"
"  float m = mat(t); float4 v = float4(mat(t + float2(px.x, 0)), mat(t - float2(px.x, 0)), mat(t + float2(0, px.y)), mat(t - float2(0, px.y)));\n"
"  clip(dot(abs(v - m), 1) - 0.5); float dentro = m > 0 ? 1 : 0, quien = m > 0 ? m : max(max(v.x, v.y), max(v.z, v.w));\n"      // solo los puntos de la linea
"  float s = 0, w = 0, n = 0; float3 otro = 0;\n"
"  [unroll] for (int y = -2; y <= 2; ++y) [unroll] for (int x = -2; x <= 2; ++x) if (x * x + y * y < 7) {\n"
"    float2 q = t + float2(x, y) * px; float g = exp(-0.36 * (x * x + y * y)), es = abs(mat(q) - quien) < 0.5 ? 1 : 0; s += g * es; w += g;\n"      // la silueta, difuminada: su mitad es el borde liso
"    if (x * x + y * y < 3) { float k = g * abs(es - dentro); otro += tex2Dlod(luz, float4(q, 0, 0)).rgb * k; n += k; } }\n"      // el color del otro lado
"  float c = saturate((s / w - 0.5) * 2.1 + 0.5); c = dentro > 0 ? max(c, 0.5) : min(c, 0.5);\n"      // un mechon de un punto de ancho no desaparece
"  float4 yo = tex2Dlod(luz, float4(t, 0, 0)); return float4(lerp(otro / max(n, 0.001), yo.rgb, dentro > 0 ? c : 1 - c), yo.a); }\n"; }

static struct { IDirect3DTexture9* copia; IDirect3DPixelShader9* ps; bool bad; } sfBordes;
static void SfBordesRelease() { RELEASE(sfBordes.copia) RELEASE(sfBordes.ps) sfBordes.bad = false; }
// to = el cuadro ya iluminado; aux = su material por punto. Antes de lo que va por delante (rejas, cadenas, lluvia cercana).
static void SfBordesSuaves(IDirect3DTexture9* to, IDirect3DTexture9* aux)
{
	static int quiere = -1; if (quiere < 0) { const char* e = getenv("SF2HD_BORDES"); quiere = e && *e == '0' ? 0 : 1; }      // SF2HD_BORDES=0: como antes, para comparar
	SfStage3dGpu& g = sfStage; auto& s = sfBordes; if (!quiere || !to || !aux || s.bad || g.state != 3 || !g.quadVs || !Sf2hdStage3dFrame()) return;
	const RECT r = { max(0L, sfLuchCaja.left - 2), max(0L, sfLuchCaja.top - 2), min(LONG(SF3D_VW), sfLuchCaja.right + 2), min(LONG(SF3D_VH), sfLuchCaja.bottom + 2) }; if (r.left >= r.right || r.top >= r.bottom) return;
	if (!s.ps) { std::string code, err; if (!SfCompile(SfBordesHlsl(), "main", "ps_3_0", code, err) || FAILED(pD3DDevice->CreatePixelShader((const DWORD*)code.data(), &s.ps))) { SfLitLog(("bordes: " + err).c_str()); SfBordesRelease(); s.bad = true; return; } }
	if (!s.copia && FAILED(pD3DDevice->CreateTexture(2048, 1024, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &s.copia, NULL))) { SfBordesRelease(); s.bad = true; return; }
	IDirect3DSurface9 *o = NULL, *c = NULL, *back = NULL, *old = NULL; pD3DDevice->BeginScene();
	if (SUCCEEDED(to->GetSurfaceLevel(0, &o)) && SUCCEEDED(s.copia->GetSurfaceLevel(0, &c)) && SUCCEEDED(pD3DDevice->StretchRect(o, &r, c, &r, D3DTEXF_NONE))) {
		pD3DDevice->GetRenderTarget(0, &back); pD3DDevice->GetDepthStencilSurface(&old); g.saved->Capture(); pD3DDevice->SetDepthStencilSurface(NULL); pD3DDevice->SetRenderTarget(0, o); const D3DVIEWPORT9 vp = { 0, 0, SF3D_VW, SF3D_VH, 0.0f, 1.0f }; pD3DDevice->SetViewport(&vp); pD3DDevice->SetScissorRect(&r);
		static const DWORD rs[][2] = { { D3DRS_ZENABLE, FALSE }, { D3DRS_CULLMODE, D3DCULL_NONE }, { D3DRS_FILLMODE, D3DFILL_SOLID }, { D3DRS_ALPHATESTENABLE, FALSE }, { D3DRS_STENCILENABLE, FALSE }, { D3DRS_FOGENABLE, FALSE }, { D3DRS_SRGBWRITEENABLE, FALSE }, { D3DRS_COLORWRITEENABLE, 7 }, { D3DRS_ALPHABLENDENABLE, FALSE }, { D3DRS_SCISSORTESTENABLE, TRUE } };
		for (auto const& e : rs) pD3DDevice->SetRenderState(D3DRENDERSTATETYPE(e[0]), e[1]); SfSunSampler(0, s.copia, false); SfSunSampler(1, aux, false); pD3DDevice->SetVertexDeclaration(g.quadDecl); pD3DDevice->SetVertexShader(g.quadVs); pD3DDevice->SetPixelShader(s.ps);
		const float px = 1.0f / SF3D_VW, py = 1.0f / SF3D_VH, u = 0.75f, v = 0.875f, q[16] = { -1 - px, 1 + py, 0, 0, 1 - px, 1 + py, u, 0, -1 - px, -1 + py, 0, v, 1 - px, -1 + py, u, v }; pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16);
		for (int i = 0; i < 2; ++i) pD3DDevice->SetTexture(i, NULL); pD3DDevice->SetRenderTarget(0, back); pD3DDevice->SetDepthStencilSurface(old); RELEASE(back) RELEASE(old) g.saved->Apply(); }
	RELEASE(o) RELEASE(c) pD3DDevice->EndScene();
}
