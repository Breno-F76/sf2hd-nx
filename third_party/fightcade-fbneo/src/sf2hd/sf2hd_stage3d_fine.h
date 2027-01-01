// SF2HD v31 STAGE 3D: detalle fino. Lo incluye sf2hd_stage3d_gpu.h.
// El lienzo HD mide 1536x896 y se estira a la ventana: a 1080p o mas, la malla sale borrosa aunque su textura tenga detalle. Aqui se dibuja otra vez la malla
// del mismo cuadro, solo lo visible y a la resolucion de la ventana, y al presentar se le suma al cuadro ya iluminado lo que el lienzo perdio:
//     pantalla = cuadro + (malla fina - malla del lienzo) * cuanto la ilumino la luz,   solo donde el lienzo sigue ensenando la malla.
// Luchadores, marcador, efectos y todo lo pintado encima salen igual que siempre. Sin estado; si algo falla, se presenta como siempre.
#pragma once
static const char* SfFineHlsl() { return
"sampler2D luz : register(s0); sampler2D baja : register(s1); sampler2D lienzo : register(s2); sampler2D fina : register(s3); sampler2D aux : register(s4); sampler2D delante : register(s5);\n"
"float4 sitio : register(c0); float4 modo : register(c1);\n"      // sitio = de la textura del lienzo a la fina; modo.x = hay aux (material por pixel), modo.y = fuerza, modo.z = hay algo delante, modo.w = material del fondo 3D (MAT_UNLIT = 1)
"float4 main(float2 t : TEXCOORD0) : COLOR {\n"
"  float4 s = tex2D(luz, t); float3 b = tex2D(baja, t).rgb, c = tex2D(lienzo, t).rgb, h = tex2D(fina, t * sitio.xy + sitio.zw).rgb;\n"
"  float k = min(dot(c, b) / max(dot(b, b), 0.0005), 1); float3 e = abs(c - b * k); float m = saturate(2 - max(e.r, max(e.g, e.b)) * 127.5);\n"      // k < 1: sombra sobre la malla
"  m *= lerp(saturate((k - 0.96) * 50), saturate((k - 0.2) * 8) * saturate(1 - abs(tex2D(aux, t).a * 255 - modo.w)), modo.x) * (1 - modo.z * tex2D(delante, t).a);\n"
"  const float3 w = float3(0.30, 0.59, 0.11); float g = saturate((dot(s.rgb, w) + 0.02) / (dot(b, w) + 0.02));\n"
"  s.rgb += (h - b) * (m * g * modo.y); return s; }\n"; }

static struct { IDirect3DSurface9 *color, *depth; IDirect3DTexture9 *fine, *low; int w, h, samples; } sfFine;
static void SfFineRelease() { RELEASE(sfFine.color) RELEASE(sfFine.depth) RELEASE(sfFine.fine) RELEASE(sfFine.low) sfFine.w = sfFine.h = 0; }
static bool SfFineTargets(int w, int h)
{
	auto& s = sfFine; if (s.color && s.w == w && s.h == h) return true; SfFineRelease();
	if (FAILED(pD3DDevice->CreateTexture(2048, 1024, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &s.low, NULL)) || FAILED(pD3DDevice->CreateTexture(w, h, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &s.fine, NULL))) { SfFineRelease(); return false; }
	for (int n = sfStage.samples; ; n = n > 2 ? n / 2 : 0) { const D3DMULTISAMPLE_TYPE ms = D3DMULTISAMPLE_TYPE(n);
		if (SUCCEEDED(pD3DDevice->CreateRenderTarget(w, h, D3DFMT_A8R8G8B8, ms, 0, FALSE, &s.color, NULL)) && SUCCEEDED(pD3DDevice->CreateDepthStencilSurface(w, h, D3DFMT_D24S8, ms, 0, TRUE, &s.depth, NULL))) { s.w = w; s.h = h; s.samples = n; return true; }
		RELEASE(s.color) RELEASE(s.depth) if (!n) break; }
	SfFineRelease(); return false;
}
void Sf2hdVersusLog(const char* text);
// En una PC lenta el detalle fino se apaga solo: dos tramos seguidos de 2 s por debajo de 50 cuadros dibujados por segundo.
static bool SfFineSlow(int w, int h)
{
	static struct { long long t0, last; int n, bad, w, h; bool off; } s; static int least = -1; if (least < 0) { const char* e = getenv("SF2HD_NITIDEZ_MIN"); least = e && *e ? atoi(e) : 50; } if (!least) return false;
	if (w != s.w || h != s.h) { s.t0 = s.last = 0; s.n = s.bad = 0; s.off = false; s.w = w; s.h = h; } if (s.off) return true;
	LARGE_INTEGER q, f; QueryPerformanceCounter(&q); QueryPerformanceFrequency(&f);
	if (!s.t0 || q.QuadPart - s.last > f.QuadPart / 4) { s.t0 = s.last = q.QuadPart; s.n = s.bad = 0; return false; }      // pausa o carga: se cuenta de nuevo
	s.last = q.QuadPart; ++s.n; const long long d = q.QuadPart - s.t0; if (d < 2 * f.QuadPart) return false;
	const int fps = int(s.n * f.QuadPart / d); s.bad = s.n * f.QuadPart < least * d ? s.bad + 1 : 0; s.t0 = q.QuadPart; s.n = 0; if (s.bad < 2) return false;
	s.off = true; SfFineRelease(); char z[160]; sprintf(z, "sf2hd stage3d: detalle fino apagado, la PC dibuja %d cuadros por segundo (minimo %d) a %dx%d", fps, least, w, h); Sf2hdVersusLog(z); return true;
}
// Presenta el cuadro (lit) en v con el detalle fino. crop: lo que se ve de la ventana. canvas: el cuadro antes de iluminarlo. false = que lo presente quien llama, como siempre.
static bool SfStage3dFine(const d3dvertex* v, const RECT& crop, IDirect3DTexture9* lit, IDirect3DTexture9* canvas, IDirect3DTexture9* aux)
{
	const sf2hd::stage3d_frame* f = Sf2hdStage3dFrame(); SfStage3dGpu& g = sfStage; const int want = Sf2hdStage3dFine(); if (!want || sfFineBad || !f || g.state != 3 || !g.painted || !g.fine || !lit || !canvas || (!f->lit && want < 2)) return false;
	RECT box; if (!GetClientRect(hVidWnd, &box)) return false; const int cw = crop.right - crop.left, ch = crop.bottom - crop.top, ww = max(int(box.right), cw), wh = max(int(box.bottom), ch); if (cw < 64 || ch < 64) return false;
	const float tw = v[1].x - v[0].x, th = v[2].y - v[0].y, x0 = v[0].x + 0.5f, y0 = v[0].y + 0.5f, s = min(1.0f, 2560.0f / ww); if (tw * s < SF3D_VW * 1.16f && th * s < SF3D_VH * 1.16f) return false;      // la ventana no da para mas que el lienzo
	if (want < 2 && SfFineSlow(ww, wh)) return false;
	if (!SfFineTargets(int(ceilf(ww * s)), int(ceilf(wh * s)))) { sfFineBad = true; return false; }
	SfStage3dView w = { sfFine.color, sfFine.depth, UINT(min(sfFine.w, int(cw * s + 0.5f))), UINT(min(sfFine.h, int(ch * s + 0.5f))) }; const float rw = float(cw), rh = float(ch);
	w.kx = tw / rw; w.ox = (2 * (x0 - crop.left) + tw) / rw - 1; w.ky = th / rh; w.oy = 1 - (2 * (y0 - crop.top) + th) / rh;
	w.esc[0] = SF3D_VW * rw / (tw * w.w); w.esc[1] = SF3D_VH * rh / (th * w.h); w.esc[2] = (crop.left - x0) * SF3D_VW / tw; w.esc[3] = (crop.top - y0) * SF3D_VH / th;
	const RECT all = { 0, 0, SF3D_VW, SF3D_VH }, part = { 0, 0, LONG(w.w), LONG(w.h) }; IDirect3DSurface9* to = NULL;
	bool ok = SfStage3dCopy(sfFine.low, all) && SfStage3dDraw(*f, part, g.how, &w) && SUCCEEDED(sfFine.fine->GetSurfaceLevel(0, &to)) && SUCCEEDED(pD3DDevice->StretchRect(sfFine.color, &part, to, &part, D3DTEXF_NONE)); RELEASE(to) if (!ok) { sfFineBad = true; SfFineRelease(); return false; }
	const float um = float(SF3D_VW) / 2048, vm = float(SF3D_VH) / 1024, px = float(w.w) / rw / sfFine.w, py = float(w.h) / rh / sfFine.h, c[8] = { tw * px / um, th * py / vm, (x0 - crop.left) * px, (y0 - crop.top) * py, aux ? 1.0f : 0.0f, 1, sfFront.on ? 1.0f : 0.0f, 1.0f };
	g.saved->Capture(); IDirect3DTexture9* const tex[6] = { lit, sfFine.low, canvas, sfFine.fine, aux, sfFront.on ? sfFront.tex : NULL };
	for (int i = 0; i < 6; ++i) { pD3DDevice->SetTexture(i, tex[i]); const DWORD how = i == 4 ? D3DTEXF_POINT : D3DTEXF_LINEAR; pD3DDevice->SetSamplerState(i, D3DSAMP_MINFILTER, how); pD3DDevice->SetSamplerState(i, D3DSAMP_MAGFILTER, how); pD3DDevice->SetSamplerState(i, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
		if (i) { pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(i, D3DSAMP_SRGBTEXTURE, FALSE); } }
	pD3DDevice->SetFVF(D3DFVF_LVERTEX2); pD3DDevice->SetPixelShader(g.fine); pD3DDevice->SetPixelShaderConstantF(0, c, 2); ok = SUCCEEDED(pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, v, sizeof(d3dvertex)));
	for (int i = 0; i < 6; ++i) pD3DDevice->SetTexture(i, NULL); g.saved->Apply(); return ok;
}
