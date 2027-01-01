// SF2HD v31 STAGE 3D: los rayos y la cadena de destellos del sol (ocaso_ps) con la misma cuenta y mucho menos trabajo. Lo incluye sf2hd_stage3d_sun.h.
// ocaso_ps hace 18 haces, 7 destellos y un anillo en cada punto del lienzo, dos veces por cuadro: 10 ms en una tarjeta integrada. Aqui:
//  - rombo_ps:  lo que solo depende del angulo (los haces, lo que los tapa y su vaiven) va a una tabla de 2048 x 1. Los haces finos miden 1 o 2 puntos cerca del sol: en una textura a 1/2 o a 1/4 salian a escalones.
//  - cadena_ps: los destellos de la lente, difusos, a media resolucion y una sola vez (no se pintan si el escenario no lleva "cadena").
//  - ocaso2_ps: a tamano completo, lo que tiene borde duro (luchadores, marcador, lo macizo de delante) y la mezcla de siempre.
// Si algo de esto no se puede crear, se dibuja con ocaso_ps como antes. SF2HD_OCASO=0 (solo pruebas): lo mismo.
#pragma once
static const char* const sfOcasoHlsl =      // se compila detras de sfSunHlsl, que no cambia: sus sombreadores ya guardados siguen valiendo
"sampler2D rombo : register(s5); sampler2D cadena : register(s6);\n"
// x = angulo en "rombo" (-2..2: se saca de la direccion sin atan2); r = haces, g = fuerza de la cadena (igual en toda la tabla)
"float4 rombo_ps(float2 v : VPOS) : COLOR { float p = (v.x + 0.5) / 512.0 - 2.0, t = 1.0 - abs(p); float2 u = normalize(float2((p < 0 ? -1.0 : 1.0) * (1.0 - abs(t)), t)); float an = atan2(u.x, u.y);\n"
"  float2 ve = tex2Dlod(ver, float4(0.5, 0.5, 0, 0)).rg, tb = tex2Dlod(haces, float4(an / 6.2831853 + 0.5, 0.00390625, 0, 0)).rg; float lejos = length(max(max(-sol.xy, sol.xy - float2(384, 224)), 0)), sale = exp(-lejos / 60.0), ve2 = smoothstep(0.0, 0.8, ve.g);\n"
"  float ray = 0.04; [unroll] for (int i = 0; i < 18; ++i) { float4 h = HZ[i]; float e = (an - h.x - (i < 6 ? 0.030 : 0.018) * sin(oc.x * h.w + i * 2.4)) / h.y; ray += h.z * (0.80 + 0.20 * sin(oc.x * (h.w + 1.0) + i * 1.7)) * exp(-e * e); }\n"
"  ray *= pow(saturate(max(tb.g, 0.8 * tb.r) * 0.85 + 0.15 * ve.r), 0.6) * lerp(0.35, 1.0, ve2) * lerp(1.0 - 0.9 * ve2, 1.0, smoothstep(-0.55, 0.10, u.y)) * sale * oc.y; return float4(ray, oc.z * ve2 * sale, 0, 1); }\n"
"float4 cadena_ps(float2 v : VPOS) : COLOR { float2 D = ((v + 0.5) * 0.5 - sol.xy) * float2(4.0, 5.142857), C = (float2(192, 126) - sol.xy) * float2(4.0, 5.142857); float3 g = 0;\n"
"  g += hexagono(D - C * 0.34, 32.0, float3(1.00, 0.62, 0.24)) + punto(D - C * 0.55, 12.0, float3(1.30, 1.00, 0.60)) + hexagono(D - C * 0.79, 70.0, float3(0.34, 0.40, 0.12)) + hexagono(D - C * 1.05, 42.0, float3(1.00, 0.56, 0.22));\n"
"  { float3 e = (length(D - C * 1.36) - float3(157.0, 147.0, 137.0)) / 12.0; g += exp(-e * e) * float3(0.405, 0.28, 0.295); }\n"
"  g += punto(D - C * 1.54, 10.0, float3(1.20, 0.80, 0.50)) + hexagono(D - C * 1.72, 90.0, float3(0.38, 0.17, 0.42)) + hexagono(D - C * 2.02, 50.0, float3(0.28, 0.46, 0.20)); return float4(g, 1); }\n"
"float4 ocaso2_ps(float2 v : VPOS) : COLOR {\n"
"  float2 uv = (v + 0.5) / float2(2048, 1024); float4 q = tex2Dlod(aux, float4(uv, 0, 0)); float m = floor(q.a * 255.0 + 0.5); clip(abs(m - 1.0) > 0.5 || q.r < 0.25 ? 1 : -1); float macizo = m > 1.5 ? 0.0 : si.x * tex2Dlod(silueta, float4(uv, 0, 0)).a, luch = m > 1.5 ? f2.w : lerp(1.0, f2.w, macizo);\n"
"  float2 D = ((v + 0.5) * 0.25 - sol.xy) * float2(4.0, 5.142857); float r = length(D) + 0.001, R = sol.z * 5.142857, k = D.y / (abs(D.x) + abs(D.y) + 0.0001); float2 a = tex2Dlod(rombo, float4((D.x < 0 ? k - 1.0 : 1.0 - k) * 0.25 + 0.5, 0.5, 0, 0)).rg;\n"
"  float ray = a.r * smoothstep(R * 1.05, R * 2.6, r) * exp(-r / 560.0) * (1.0 - macizo); float3 g = 0;\n"
"  [branch] if (oc.z > 0) g = (tex2Dlod(cadena, float4((v + 0.5) / float2(1536, 896), 0, 0)).rgb + (exp(-D.y * D.y / 14.0) + 0.30 * exp(-D.y * D.y / 110.0)) * exp(-abs(D.x) / 130.0) * smoothstep(R * 0.8, R * 1.6, r) * float3(0.90, 0.52, 0.22)) * a.g;\n"      // el brillo horizontal es fino: aqui, nitido
"  if (oc.w > 0.5) return float4((1.0 - exp(-luch * (ray * 0.46 * float3(1.0, 0.76, 0.40) + g * 0.45))) * 0.95, 1);\n"
"  return float4((1.0 - exp(-(ray * 0.27 * float3(1.0, 0.58, 0.17) + g * 0.55) * luch)) * f3.x, 1); }\n";

enum { SFOC_ROMBO, SFOC_CADENA, SFOC_SUMA, SFOC_N, SFOC_W = 768, SFOC_H = 448 };
static struct SfOcasoGpu { IDirect3DPixelShader9* ps[SFOC_N]; IDirect3DTexture9 *rombo, *cadena; bool ok; } sfOcaso = {};
static void SfOcasoRelease() { for (auto& p : sfOcaso.ps) RELEASE(p) RELEASE(sfOcaso.rombo) RELEASE(sfOcaso.cadena) sfOcaso.ok = false; }
static void SfOcasoCompile(std::string (&code)[SFOC_N]) { static const char* const e[SFOC_N] = { "rombo_ps", "cadena_ps", "ocaso2_ps" }; const std::string src = std::string(sfSunHlsl) + sfOcasoHlsl; std::string err; for (int k = 0; k < SFOC_N; ++k) if (!SfCompile(src, e[k], "ps_3_0", code[k], err)) { SfLitLog((std::string("ocaso: no compila ") + e[k] + ", se pinta como antes: " + err).c_str()); code[k].clear(); return; } }
static void SfOcasoInit(const std::string (&code)[SFOC_N])
{
	SfOcasoRelease(); const char* off = getenv("SF2HD_OCASO"); if (off && *off && !atoi(off)) return; for (auto const& c : code) if (c.empty()) return;
	D3DDEVICE_CREATION_PARAMETERS cp; D3DDISPLAYMODE dm; if (FAILED(pD3DDevice->GetCreationParameters(&cp)) || FAILED(pD3D->GetAdapterDisplayMode(cp.AdapterOrdinal, &dm)) || FAILED(pD3D->CheckDeviceFormat(cp.AdapterOrdinal, cp.DeviceType, dm.Format, D3DUSAGE_RENDERTARGET | D3DUSAGE_QUERY_FILTER, D3DRTYPE_TEXTURE, D3DFMT_A16B16G16R16F))) return;
	auto tex = [](UINT w, UINT h, IDirect3DTexture9** o) { return SUCCEEDED(pD3DDevice->CreateTexture(w, h, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16F, D3DPOOL_DEFAULT, o, NULL)); }; bool ok = tex(2048, 1, &sfOcaso.rombo) && tex(SFOC_W, SFOC_H, &sfOcaso.cadena);
	for (int k = 0; k < SFOC_N && ok; ++k) ok = SUCCEEDED(pD3DDevice->CreatePixelShader((const DWORD*)code[k].data(), &sfOcaso.ps[k])); if (!ok) SfOcasoRelease(); sfOcaso.ok = ok;
}
static void SfSunSampler(int i, IDirect3DTexture9* t, bool linear);
// La tabla y los destellos de este cuadro, antes de tocar el lienzo. Con las constantes c2..c7 y las texturas 2 y 3 de SfStage3dSunOver ya puestas; rows: lo que se ve. false = con ocaso_ps, como antes.
static bool SfOcasoPre(float turn, float fan, float chain, const RECT& rows)
{
	SfOcasoGpu& g = sfOcaso; if (!g.ok) return false; pD3DDevice->SetTexture(5, NULL); pD3DDevice->SetTexture(6, NULL); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 15); bool ok = true;
	for (int k = 0; k < 2 && ok; ++k) { if (k && chain <= 0) break; IDirect3DSurface9* s = NULL; const LONG w = k ? SFOC_W : 2048, h = k ? SFOC_H : 1; const RECT r = { 0, k ? max(0L, rows.top / 2 - 1) : 0, w, k ? min(h, rows.bottom / 2 + 2) : 1 }; const D3DVIEWPORT9 vp = { 0, 0, DWORD(w), DWORD(h), 0.0f, 1.0f }; const float oc[4] = { turn, fan, chain, 0 };
		ok = SUCCEEDED((k ? g.cadena : g.rombo)->GetSurfaceLevel(0, &s)) && SUCCEEDED(pD3DDevice->SetRenderTarget(0, s)); RELEASE(s) pD3DDevice->SetViewport(&vp); pD3DDevice->SetScissorRect(&r); pD3DDevice->SetPixelShaderConstantF(8, oc, 1); pD3DDevice->SetPixelShader(g.ps[k]);
		static const float q[16] = { -1, 1, 0, 0, 1, 1, 0, 0, -1, -1, 0, 0, 1, -1, 0, 0 }; ok = ok && SUCCEEDED(pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16)); }
	pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); pD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 7); return ok;
}
