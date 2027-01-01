// SF2HD v31 STAGE 3D: la malla de un escenario, pintada en la tarjeta debajo de los luchadores (lo incluye vid_directx9.cpp antes del pintor).
//  - Todo lo del escenario viene de su carpeta (FORMATO-STAGE3D.txt); la posicion de camara, las franjas que giran, el brillo y las luces, del cuadro
//    (sf2hd::stage3d_frame). Aqui no se recuerda nada de un cuadro a otro.
//  - Con el pintor de la tarjeta: se dibuja con antialias en su propia superficie y se copia al lienzo del mundo antes de la primera orden.
//    Sin el (gpu_compose=0, o un cuadro que pinto el procesador): el lienzo del procesador, que llega con alfa, se pone encima.
//  - Si algo falla se avisa al adaptador y ese escenario vuelve a ser el 2D de siempre hasta cerrar el juego.
#pragma once
#include "sf2hd_stage3d.h"
#include <memory>
#include <atomic>
#include <algorithm>
#include "sf2hd_stage3d_rain_hlsl.h"

#include "sf2hd_stage3d_piel.h"
#include "sf2hd_stage3d_pool.h"
static const char* const sfStage3dHlsl =
"float4 cam : register(c0); float4 prj : register(c1); float4 giro : register(c2); float4 med : register(c3); float4 sitio[3] : register(c4); float4 dia[2] : register(c7);\n"      // sitio = matriz del grupo; dia = hacia donde esta el sol y su color; cam = x, distancia, altura, horizonte + temblor; prj = escala x, z = a*w + b
"struct I { float3 p : POSITION; float4 n : NORMAL; float2 t : TEXCOORD0; float2 m : TEXCOORD1; float4 c : COLOR0; };\n"
"struct O { float4 p : POSITION; float4 t : TEXCOORD0; float4 n : TEXCOORD1; float3 w : TEXCOORD2; float4 c : TEXCOORD3; };\n"
"O vs_main(I i) { O o; float4 q = float4(i.p, 1); i.p = float3(dot(sitio[0], q), dot(sitio[1], q), dot(sitio[2], q)); float3 n = i.n.xyz - 0.50196; i.n.xyz = float3(dot(sitio[0].xyz, n), dot(sitio[1].xyz, n), dot(sitio[2].xyz, n)) + 0.50196;\n"
"  i.c.rgb *= 1 + dia[1].rgb * saturate(2 * dot(i.n.xyz - 0.50196, dia[0].xyz)); float w = cam.y + i.p.y; o.p = float4((i.p.x - cam.x) * prj.x + med.x * w, (w * (1 - cam.w / 112) - (giro.w == 0 ? cam.z - i.p.z * (1 - 2 * giro.z) : i.p.z - cam.z + giro.w * w) * cam.y / 112) * (1 + med.z) + med.y * w, w * prj.y + prj.z, w);\n"
"  o.t = float4(i.t + giro.xy, i.m); o.n = i.n; o.w = i.p; o.c = i.c; o.c.a *= 1 - med.w; return o; }\n"      // med.w: lo que se borra una sombra de "en"
SF3D_PIEL_VS
"struct Q { float4 p : POSITION; float2 t : TEXCOORD0; }; Q quad_vs(float4 p : POSITION) { Q o; o.p = float4(p.xy, 0.5, 1); o.t = p.zw; return o; }\n"
"#if COLOR_PODER\n#define LAMINA max(par.w, 0)\n#define FOCO nl *= lerp(1, nl, saturate(-par.w));\n#else\n#define LAMINA par.w\n#define FOCO\n#endif\n"
"sampler2D tex : register(s0); sampler2D mapa : register(s1); sampler2D rel : register(s2);\n"
"float4 quad_ps(float2 t : TEXCOORD0) : COLOR { return tex2Dlod(tex, float4(t, 0, 0)); }\n"
"float4 par : register(c0); float4 ojo : register(c1); float4 lp[8] : register(c4); float4 lc[8] : register(c12);\n"      // par = brillo, tope del mapa, fuerza, lamina; ojo = camara, profundidad; lp = posicion, 1/alcance^2; lc = color*intensidad
"float3 lin(float3 c) { return c * (c * (c * 0.305306011 + 0.682171111) + 0.012522878); } float3 srgb(float3 c) { return max(1.055 * pow(max(c, 1e-6), 0.416666667) - 0.055, 0); }\n"
// AGUA: lamina fina sobre el relieve del suelo. Altura = mapa (r: ondulacion del terreno) + alfa de la losa (piedra y junta); donde el nivel la pasa hay agua, cerca hay humedad.
// mapa: g = calle, b = rizo, a = tono. ag = nivel, reflejo, vaiven del rizo; ac = caja del mapa (1/ancho, desplazamiento, s0, 1/alto); at = tono sin reflejo vivo, numero de ondas; an = ondas
"#if AGUA\nsampler2D espejo : register(s3); float4 ag : register(c2); float4 ac : register(c3); float4 at : register(c20); float4 an[6] : register(c21); float4 esc : register(c27);\n#endif\n"
"#if PULIDO\nfloat4 pu[2] : register(c54);\n#endif\n"
"#if ESTELAS\nfloat4 es[6] : register(c42);\n#endif\n"      // estelas de los faroles
// MOJADO: piel que siempre parece humeda. t.zw = raya de reflejo que calcula sf2hd_stage3d_follow.h (seno y coseno por su fuerza); alfa de la textura = altura de las escamas, que la parte en puntos; c.a = cuanta luz le llega.
// mo[0] = cuanto la tuerce cada escama, cuanto la parte, ancho, fuerza; mo[1] = velo (ancho, fuerza), borde del lado del sol, sin uso; mo[2] = reflejo bajo (angulo, ancho, fuerza); mo[3], mo[4] = color del brillo flojo y del fuerte, paso de la textura
"#if MOJADO\nfloat4 mo[5] : register(c20);\n#endif\n"
"#if TONO\nfloat4 gr[5] : register(c48);\n#endif\n"      // gr = tono del grupo: 3 filas de color, aire (color y fuerza) y donde empieza
SF_LLUVIA_ANTES      // lluvia: sf2hd_stage3d_rain.h
SF3D_PIEL
"float4 main_ps(float4 t : TEXCOORD0, float4 n : TEXCOORD1, float3 w : TEXCOORD2, float4 c : TEXCOORD3\n"
"#if AGUA\n  , float2 v : VPOS\n#endif\n"
"  ) : COLOR {\n"
"  float4 a = tex2D(tex, t.xy) * c;\n"
SF3D_PIEL_USA
"#if MOJADO\n"
"  float h = a.a / max(c.a, 0.004); h = c.a > 0.004 ? h : 0.5; float hu = tex2D(tex, t.xy + float2(mo[3].w, 0)).a - h, hv = tex2D(tex, t.xy + float2(0, mo[4].w)).a - h, an = t.z / max(t.w, 1e-4), fu = t.w > 1e-3 ? length(t.zw) : 0;\n"
"  float4 x = float4(an + hv * mo[0].x, an + hv * mo[0].x * 1.6, an + mo[2].x + hv * mo[0].x, 0) / float4(mo[0].z, mo[1].x, mo[2].y, 1); x = exp(-x * x); float pu = clamp(1 - hu * mo[0].y, 0, 1.7);\n"
"  float3 pi = normalize(n.xyz * 2.0 - 1.0039216); float bo = pow(1 - min(abs(dot(pi, normalize(ojo.xyz - w))), 1), 2.6) * max(dot(pi, float3(0.62, 0.10, 0.78)), 0) * mo[1].z * c.a;\n"
"  float br = min(fu * ((x.x * mo[0].w + x.z * mo[2].z) * pu + x.y * mo[1].y * (0.4 * h + 1.7 * smoothstep(0.60, 0.84, h))) + bo, 0.92); a.rgb = 1 - (1 - a.rgb) * (1 - br * lerp(mo[3].rgb, mo[4].rgb, br * br)); a.a = 1;\n"
"#endif\n"
"#if AGUA\n"
"  float s = ojo.y / (ojo.y - w.y); t.zw = float2(w.x * ac.x + ac.y, (s - ac.z) * ac.w); float4 q = tex2D(rel, t.zw); float alto = a.a * 1.1 - 0.75, prof = ag.x - (q.r * 3.2 - 2.2) - alto;\n"
"#if PULIDO\n  float agua = a.a; a.a = 1; n.w = lerp(n.w, 0.75, agua);\n#else\n"
"  float agua = smoothstep(0, 0.28, prof) * q.g, hum = smoothstep(-0.62, 0.05, prof) * q.g; float3 seca = a.rgb * (0.9 + 0.2 * q.a);\n"
"  a.rgb = lerp(seca, pow(max(seca, 1e-4), 1.25) * float3(0.62, 0.64, 0.66), 0.8 * hum) * (1 - 0.22 * agua); a.a = 1; n.w = lerp(n.w, 0.75, agua);\n#endif\n"
"#endif\n"
"#if MAPA\n  a.rgb *= tex2D(mapa, t.zw).rgb * par.y;\n#endif\n"
"#if TONO\n  float4 g1 = float4(a.rgb, 1); a.rgb = saturate(float3(dot(gr[0], g1), dot(gr[1], g1), dot(gr[2], g1))); a.rgb = lerp(a.rgb, gr[3].rgb, gr[3].w * saturate((w.y - gr[4].x) * gr[4].y) * saturate((gr[4].z - w.z) * gr[4].w));\n#endif\n"
SF_LLUVIA_USO
"#if LUCES > 0\n"
"  float3 N = n.xyz * 2.0 - 1.0039216; float len = dot(N, N), plana = step(len, 0.1); N /= sqrt(max(len, 0.01));\n"
"#if RELIEVE\n  N = normalize(tex2D(rel, t.xy).rgb * 2.0 - 1.0039216);\n#endif\n"
"  float3 V = normalize(ojo.xyz - w), dif = 0, spe = 0; float g = n.w, ex = 6.0 + 90.0 * g * g;\n"
"  for (int k = 0; k < LUCES; ++k) { float3 d = lp[k].xyz - w; d.y *= ojo.w; float r2 = dot(d, d) + 1.0; float3 L = d / sqrt(r2);\n"
"    float v = saturate(1 - r2 * lp[k].w); v *= v; float at = v * (0.55 / (1 + r2 * CERCA) + 0.95 / (1 + r2 * LEJOS));\n"
"    float nl = lerp(saturate((dot(N, L) + 0.12) / 1.12), LAMINA, plana); FOCO dif += lc[k].rgb * (at * nl);\n"
"    spe += lc[k].rgb * (v / (1 + r2 * LEJOS) * pow(saturate(dot(N, normalize(L + V))), ex) * (1 - plana)); }\n"
"#if COLOR_PODER\n  float3 al = lin(a.rgb), am = lerp(al, dot(al, float3(0.30, 0.59, 0.11)), saturate(-par.w));\n#if LLUVIA == 2\n  am *= 1.5;\n#endif\n  dif -= min(dif.r, min(dif.g, dif.b)) * 0.85 * saturate(-par.w); float3 mas = (am + 0.012) * dif * par.z + spe * (g * g * 0.5 * par.z); a.rgb = srgb(al + max(1 - al, 0) * (1 - exp(-mas)));\n#else\n"
"  float3 al = lin(a.rgb); float3 mas = (al + 0.012) * dif * par.z + spe * (g * g * 0.5 * par.z); a.rgb = srgb(al + max(1 - al, 0) * (1 - exp(-mas)));\n#endif\n"
"#endif\n"
SF_LLUVIA_FIN
"  a.rgb *= par.x;\n"
"#if AGUA\n"
"  float2 o = float2(q.b - 0.5, tex2D(rel, t.zw + ag.zw).b - 0.5) * 7.4 + float2(alto * 4.0, 0); float brillo = 0;\n"
"  [branch] if (at.w > 0) for (int j = 0; j < 6; ++j) { float2 d = w.xy - an[j].xy; float r = length(d) + 0.01, e = (r - an[j].z) / 3.2, f = an[j].w * exp(-e * e) * cos(e * 2.6); o += d / r * f * 9; brillo += f; }\n"
"  float lejos = saturate((ac.z + 1 / ac.w - s) * ac.w), kr = agua * (0.46 + 0.28 * lejos) * (0.55 + 0.45 * smoothstep(0.1, 0.7, prof)) * ag.y;\n"
"#if REFLEJO\n"
"  float2 p = ((v + 0.5) * esc.xy + esc.zw + o) / float2(2048, 1024); p.x = clamp(p.x, 0.0006, 0.7494); float2 h = float2(0.0007, 0); float3 r3 = 0; float4 yy = float4(-6, -2, 2, 6) / 1024;\n"
"  r3 = tex2Dlod(espejo, float4(p.x - h.x, min(p.y + yy.x, 0.873), 0, 0)).rgb * 0.2 + tex2Dlod(espejo, float4(p.x + h.x, min(p.y + yy.y, 0.873), 0, 0)).rgb * 0.3 + tex2Dlod(espejo, float4(p.x - h.x, min(p.y + yy.z, 0.873), 0, 0)).rgb * 0.3 + tex2Dlod(espejo, float4(p.x + h.x, min(p.y + yy.w, 0.873), 0, 0)).rgb * 0.2;\n"
"#else\n"
"  float3 r3 = at.rgb * par.x * (0.8 + 0.4 * lejos + o.y * 0.02);\n"
"#endif\n"
"#if PULIDO\n#if REFLEJO\n  { float fi = pu[1].x + ojo.z * s, dd = max((fi - pu[0].x) * 5, 0), tt = clamp((dd - 20) / 110, 1, 3), sv = tt < 2 ? lerp(4, 11.2, tt - 1) : lerp(11.2, 27.2, tt - 2), sh = tt < 2 ? lerp(1.6, 4, tt - 1) : lerp(4, 8, tt - 2), sw = 0; float2 c0 = (v + 0.5) * esc.xy + esc.zw; float3 b = 0;\n"
"  for (int j = -4; j <= 4; ++j) for (int i = -1; i <= 1; ++i) { float k = exp(-(i * i * 0.72 + j * j * 0.125)); float2 u = c0 + float2(i * 1.2 * sh, j * 0.5 * sv); u.y = max(u.y, c0.y - (fi - pu[0].x - 0.5) * 4); b += lin(tex2Dlod(espejo, float4(clamp(u, 1, float2(1535, 893)) / float2(2048, 1024), 0, 0)).rgb) * k; sw += k; }\n"
"  float4 f = tex2Dlod(espejo, float4(clamp(c0, 1, float2(1535, 893)) / float2(2048, 1024), 0, 0)); b = lerp(b / sw * exp(-dd * pu[0].z), lin(f.rgb) * exp(-max(fi - pu[1].y, 0) * 5 * pu[0].z), f.a); a.rgb = srgb(lin(a.rgb) + b * (pu[0].y * agua)); }\n#endif\n#else\n"
"  a.rgb = a.rgb * (1 - kr) + (r3 + 0.02 * par.x) * kr + saturate(brillo) * agua * 0.50 * par.x * float3(0.9, 0.97, 1);\n#endif\n"
"#if ESTELAS\n  float fi = es[5].x + (ojo.z - w.z) * s, suma = 0; for (int k = 0; k < 4; ++k) { float2 d = ((w.x - ojo.x) * s - (es[k].xz - ojo.x) * es[k].yw) * es[4].w; suma += dot(exp(-d * d), 1); }\n"
"  a.rgb = srgb(lin(a.rgb) + es[4].rgb * (suma * saturate((fi - es[5].y) * es[5].z) * exp(-max(fi - es[5].y, 0) * es[5].w) * agua * par.x));\n#endif\n"
"#endif\n"
"  return a; }\n";

static bool SfStage3dPlace(const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f);
#include "sf2hd_stage3d_sun.h"
enum { SF3D_LUCES = 8, SF3D_VW = 1536, SF3D_VH = 896 };
#include "sf2hd_stage3d_manada.h"
enum { SFRAIN_PASOS = 5 }; struct SfRainCode { std::string vs[6], ps[8], wet[2][SFRAIN_PASOS], error; };
struct SfStage3dCode { SfRainCode rain; SfHerdCode herd; std::string pool[6][SF3D_LUCES + 1], vs, quadVs, quadPs, ps[SF3D_LUCES + 1][2][2], water[SF3D_LUCES + 1][2], wet[SF3D_LUCES + 1], sun[SFSUN_N], ocaso[SFOC_N], fine, front; std::string error; };      // ya compilado (tambien sale de la cache de disco)
struct SfMarCode { std::string vs[2], ps[SF3D_LUCES + 1], drop; };
struct SfStage3dLoad { SfMarCode sea; Sf2hdStage3dData data; SfStage3dCode code; std::atomic<bool> done; SfStage3dLoad() : done(false) {} };
struct SfStage3dGpu { int stage = -1, state = 0, step = 0; bool again = false; const Sf2hdStage3d* def = NULL; std::shared_ptr<SfStage3dLoad> load; int nvert = 0, nindex = 0;      // state: 0 nada, 1 leyendo, 2 subiendo, 3 listo, 4 fallo
	std::vector<IDirect3DTexture9*> tex; IDirect3DVertexBuffer9* vb = NULL; IDirect3DIndexBuffer9* ib = NULL; IDirect3DVertexDeclaration9 *decl = NULL, *quadDecl = NULL; IDirect3DVertexShader9 *vs = NULL, *quadVs = NULL;
	IDirect3DPixelShader9 *pool[6][SF3D_LUCES + 1] = {}, *ps[SF3D_LUCES + 1][2][2] = {}, *quadPs = NULL, *water[SF3D_LUCES + 1][2] = {}, *wet[SF3D_LUCES + 1] = {}; IDirect3DTexture9* mirror = NULL; IDirect3DSurface9 *mirrorTop = NULL, *mirrorDepth = NULL, *color = NULL, *depth = NULL; IDirect3DStateBlock9* saved = NULL; IDirect3DTexture9 *canvas = NULL, *up = NULL, *aux = NULL, *behind = NULL; int samples = 0, how = 0; bool painted = false; IDirect3DPixelShader9 *fine = NULL, *front = NULL; LARGE_INTEGER t0; };      // painted: la malla de este cuadro esta en color; how: con que agua
static SfStage3dGpu sfStage; static void SfFineRelease(); static const char* SfFineHlsl(); static bool sfFineBad = false; static void SfFrontRelease(); static bool SfFrontAny(const Sf2hdStage3d& d); static const char* SfFrontHlsl(); static bool SfFrontSolid(const sf2hd::stage3d_frame& f, const RECT& rows); static IDirect3DTexture9* sfFrontTex = NULL; static void SfRainRelease(); static void SfRainCompile(SfRainCode& c, const std::string& scene, int near_, int far_);
struct SfStage3dView { IDirect3DSurface9 *color, *depth; UINT w, h; float kx, ox, ky, oy, esc[4]; bool front, solid; };      // otra superficie: su tamano, como se encoge y se corre el lienzo dentro, y de sus pixeles a los del lienzo

#include "sf2hd_stage3d_follow.h"
static int SfStage3dStep(int lights);
#include "sf2hd_stage3d_mar_gpu.h"
static bool SfSunFollow(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, float time) { return SfFollowDraw(d, size_t(&q - &d.groups[0]), time, sfStage.vb, sfStage.ib); }
static void SfStage3dFree()      // suelta todo lo de la tarjeta
{
	SfStage3dGpu& g = sfStage; for (auto& t : g.tex) RELEASE(t) g.tex.clear(); RELEASE(g.vb) RELEASE(g.ib) RELEASE(g.decl) RELEASE(g.quadDecl) RELEASE(g.vs) RELEASE(g.quadVs) RELEASE(g.quadPs) RELEASE(g.color) RELEASE(g.depth) RELEASE(g.saved) RELEASE(g.canvas) RELEASE(g.up) RELEASE(g.aux) RELEASE(g.behind) RELEASE(g.fine) RELEASE(g.front) SfFineRelease(); SfFrontRelease(); sfFineBad = g.painted = false;
	for (auto& a : g.ps) for (auto& b : a) for (auto& p : b) RELEASE(p) for (auto& a : g.water) for (auto& p : a) RELEASE(p) for (auto& p : g.wet) RELEASE(p) for (auto& a : g.pool) for (auto& p : a) RELEASE(p) RELEASE(g.mirrorTop) RELEASE(g.mirrorDepth) RELEASE(g.mirror) SfSunRelease(); SfFollowFree(); SfMarRelease(); SfHerdFree(); SfRainRelease(); g.load.reset(); g.state = g.step = 0;
}
static void SfStage3dRelease() { SfStage3dGpu& g = sfStage; if (g.state == 3) { g.again = true; Sf2hdStage3dState(g.stage, 0, NULL); } SfStage3dFree(); }      // el dispositivo se pierde o se cierra: si estaba listo, se vuelve a cargar de golpe
static void SfStage3dFail(const std::string& why) { SfStage3dGpu& g = sfStage; Sf2hdStage3dState(g.stage, -1, ("FALLO, queda el fondo 2D: " + why).c_str()); SfStage3dFree(); g.state = 4; }

struct SfStage3dJob { std::string src; const char *entry, *profile; std::string* out; std::string err; };
static void SfStage3dJobs(std::vector<SfStage3dJob>& jobs, std::string& error)      // compila a la vez, en hasta 4 hilos con la prioridad del que llama
{
	std::atomic<size_t> next(0); const int prio = GetThreadPriority(GetCurrentThread()); auto work = [&](bool own) { if (own) SetThreadPriority(GetCurrentThread(), prio); for (size_t k; (k = next++) < jobs.size(); ) { SfStage3dJob& j = jobs[k]; if (!SfCompile(j.src, j.entry, j.profile, *j.out, j.err) && j.err.empty()) j.err = "?"; } };
	std::vector<std::thread> th; const int n = min(4, max(1, int(std::thread::hardware_concurrency()) - 1)); for (int i = 1; i < n; ++i) th.emplace_back(work, true); work(false); for (auto& t : th) t.join();
	for (auto const& j : jobs) if (error.empty() && !j.err.empty()) error = std::string("no compila ") + j.entry + ": " + j.err;
}
static int SfStage3dStep(int lights) { return lights <= 2 ? lights : lights <= 4 ? 4 : SF3D_LUCES; }      // agua: variantes para 0, 1, 2, 4 y 8 luces
static bool SfSunAny(const Sf2hdStage3d& d) { return d.sun.on || (d.second && d.second->sun.on); }      // en alguno de sus rounds
static void SfStage3dCompile(const Sf2hdStage3d& def, SfStage3dCode& c, SfMarCode& sea)
{
	const double k_ = 1e9 / (def.spread * def.spread); const int near_ = int(0.0048 * k_), far_ = int(0.00034 * k_);      /* enteros: con %f el idioma pone coma decimal */ const std::string src(std::string(def.streaks ? "#define ESTELAS AGUA\n" : "") + (def.polish ? "#define PULIDO AGUA\n" : "") + (def.toned ? "#define TONO 1\n" : "") + std::string(sfStage3dHlsl)); std::vector<SfStage3dJob> jobs; bool need[2][2] = {}; int water = -1; for (const Sf2hdStage3d* e : { &def, (const Sf2hdStage3d*)def.second.get() }) if (e) for (auto const& q : e->groups) if (q.water) water = q.map >= 0; else need[q.map >= 0][q.relief >= 0] = true;
	std::string own; for (auto const& q : def.groups) if (q.clear > 0) own = "#define COLOR_PODER 1\n";
	auto make = [&](const std::string& s, const char* entry, const char* profile, std::string& out) { jobs.push_back({ own + s, entry, profile, &out, std::string() }); };
	const std::string none = "#define LUCES 0\n#define MAPA 0\n#define RELIEVE 0\n#define AGUA 0\n"; make(none + src, "vs_main", "vs_3_0", c.vs); make(none + src, "quad_vs", "vs_3_0", c.quadVs); make(none + src, "quad_ps", "ps_3_0", c.quadPs); if (SfFrontAny(def)) make(SfFrontHlsl(), "main", "ps_3_0", c.front);
	for (int n = 0; n <= SF3D_LUCES; ++n) for (int m = 0; m < 2; ++m) for (int r = 0; r < 2; ++r) if (n ? need[m][r] : (need[m][0] || need[m][1]) && !r) { char h[240]; sprintf(h, "#define LUCES %d\n#define MAPA %d\n#define RELIEVE %d\n#define AGUA 0\n#define CERCA (%d * 1e-9)\n#define LEJOS (%d * 1e-9)\n", n, m, r, near_, far_); make(h + src, "main_ps", "ps_3_0", c.ps[n][m][r]); }
	for (int n = 0; n <= SF3D_LUCES && water >= 0; ++n) for (int r = 0; r < 2 && SfStage3dStep(n) == n; ++r) { char h[240]; sprintf(h, "#define LUCES %d\n#define MAPA %d\n#define RELIEVE 0\n#define AGUA 1\n#define REFLEJO %d\n#define CERCA (%d * 1e-9)\n#define LEJOS (%d * 1e-9)\n", n, water, r, near_, far_); make(h + src, "main_ps", "ps_3_0", c.water[n][r]); }
	for (int n = 0; n <= SF3D_LUCES && def.body.on && def.body.shiny; ++n) if (SfStage3dStep(n) == n) { char h[240]; sprintf(h, "#define LUCES %d\n#define MAPA 0\n#define RELIEVE 0\n#define AGUA 0\n#define MOJADO 1\n#define CERCA (%d * 1e-9)\n#define LEJOS (%d * 1e-9)\n", n, near_, far_); make(h + src, "main_ps", "ps_3_0", c.wet[n]); }
	if (def.pool) { std::string all(src); const std::string mark = "float4 main_ps(", after = "#if LUCES > 0\n"; size_t at = all.find(mark); all.insert(at, sfPoolDefs); at = all.find(after, at); all.insert(at, sfPoolUse); bool has[6] = {}, map[6] = {};      // el agua del bano: el mismo sombreador con un trozo mas, tras el mapa de luz
		for (auto const& q : def.groups) if (q.pool) { has[q.pool] = true; map[q.pool] = q.map >= 0; } for (int k = 1; k < 6; ++k) for (int n = 0; n <= SF3D_LUCES && has[k]; ++n) if (SfStage3dStep(n) == n) make("#define LUCES " + std::to_string(n) + "\n#define MAPA " + (map[k] ? "1" : "0") + "\n#define RELIEVE 0\n#define AGUA 0\n#define PISCINA " + std::to_string(k) + "\n#define CERCA (" + std::to_string(near_) + " * 1e-9)\n#define LEJOS (" + std::to_string(far_) + " * 1e-9)\n" + all, "main_ps", "ps_3_0", c.pool[k][n]); }
	if (def.herd.on) { const std::string h = "#define MAPA 0\n#define RELIEVE 0\n#define AGUA 0\n#define PIEL 1\n#define CERCA (" + std::to_string(near_) + " * 1e-9)\n#define LEJOS (" + std::to_string(far_) + " * 1e-9)\n"; make("#define LUCES 0\n" + h + src, "manada_vs", "vs_3_0", c.herd.vs); make(none + src, "mancha_ps", "ps_3_0", c.herd.spot);
		for (int n = 0; n <= SF3D_LUCES; ++n) if (SfStage3dStep(n) == n) make("#define LUCES " + std::to_string(n) + "\n" + h + src, "main_ps", "ps_3_0", c.herd.ps[n]); }
	SfStage3dJobs(jobs, c.error); std::string no; if (Sf2hdStage3dFine() && !SfCompile(SfFineHlsl(), "main", "ps_2_0", c.fine, no)) c.fine.clear();      // sin el, se presenta como siempre
	if (def.rain.on) { SfRainCompile(c.rain, own + src, near_, far_); if (!def.rain.loop.empty()) { const Sf2hdStage3dRain r = def.rain; std::thread([r] { Sf2hdRainSoundLoad(r.loop, r.loop_seconds, r.loop_volume, r.roll, r.roll_volume, r.rolls); }).detach(); } }
	SfMarCompile(def, sea, near_, far_, c.error);
	if (SfSunAny(def)) { const bool rich = def.sun.rich() || (def.second && def.second->sun.rich()); SfSunCompile(c.sun, c.error, def.sun.dawn, rich); if (rich) SfOcasoCompile(c.ocaso); }
}
static void SfStage3dWork(std::shared_ptr<SfStage3dLoad> l, Sf2hdStage3d def, bool slow) { if (slow) SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL); Sf2hdStage3dRead(def, l->data); if (l->data.ok) SfStage3dCompile(def, l->code, l->sea); l->done = true; }

// DDS (DXT1, DXT5 o A8R8G8B8 con sus mipmaps) a una textura de la tarjeta. El dispositivo es Ex: se rellena en RAM y se sube.
static IDirect3DTexture9* SfStage3dTexture(const std::vector<unsigned char>& f, std::string& why)
{
	auto u = [&f](size_t at) { unsigned v; memcpy(&v, &f[at], 4); return v; }; if (f.size() < 128 || u(0) != 0x20534444 || u(4) != 124) { why = "no es un DDS"; return NULL; }
	const UINT h = u(12), w = u(16); UINT levels = max(1u, u(28)); const unsigned four = u(84), bits = u(88); D3DFORMAT fmt = D3DFMT_UNKNOWN; UINT block = 0;
	if (u(80) & 4) { if (four == MAKEFOURCC('D', 'X', 'T', '1')) { fmt = D3DFMT_DXT1; block = 8; } else if (four == MAKEFOURCC('D', 'X', 'T', '5')) { fmt = D3DFMT_DXT5; block = 16; } } else if (bits == 32 && u(92) == 0x00ff0000u) fmt = D3DFMT_A8R8G8B8;
	if (fmt == D3DFMT_UNKNOWN || !w || !h || w > 2048 || h > 2048 || (w & (w - 1)) || (h & (h - 1)) || (block && (w < 4 || h < 4))) { why = "formato o tamano de textura no admitido"; return NULL; }
	IDirect3DTexture9 *ram = NULL, *card = NULL; if (FAILED(pD3DDevice->CreateTexture(w, h, levels, 0, fmt, D3DPOOL_SYSTEMMEM, &ram, NULL)) || FAILED(pD3DDevice->CreateTexture(w, h, levels, 0, fmt, D3DPOOL_DEFAULT, &card, NULL))) { RELEASE(ram) why = "la tarjeta no crea la textura"; return NULL; }
	size_t at = 128; bool ok = true; levels = ram->GetLevelCount();
	for (UINT l = 0; l < levels && ok; ++l) { const UINT lw = max(1u, w >> l), lh = max(1u, h >> l), row = block ? max(1u, (lw + 3) / 4) * block : lw * 4, rows = block ? max(1u, (lh + 3) / 4) : lh; D3DLOCKED_RECT lr;
		if (at + size_t(row) * rows > f.size()) { ok = false; why = "textura incompleta"; break; } if (FAILED(ram->LockRect(l, &lr, NULL, 0))) { ok = false; break; }
		for (UINT y = 0; y < rows; ++y) memcpy((unsigned char*)lr.pBits + size_t(y) * lr.Pitch, &f[at + size_t(y) * row], row); ram->UnlockRect(l); at += size_t(row) * rows; }
	if (ok && FAILED(pD3DDevice->UpdateTexture(ram, card))) { ok = false; why = "la tarjeta no recibe la textura"; } RELEASE(ram) if (!ok) RELEASE(card) return card;
}
static bool SfStage3dMesh(const Sf2hdStage3d& def, const std::vector<unsigned char>& f, std::string& why)
{
	SfStage3dGpu& g = sfStage; unsigned hd[8]; why = "malla no valida"; if (f.size() < 32) return false; memcpy(hd, f.data(), 32); const size_t nv = hd[2], ni = hd[3];
	if (hd[0] != 0x44334653 || hd[1] != 1 || hd[4] != 40 || !nv || nv > 65535 || !ni || f.size() < 32 + nv * 40 + ni * 2) return false;
	const unsigned short* idx = (const unsigned short*)&f[32 + nv * 40]; for (size_t i = 0; i < ni; ++i) if (idx[i] >= nv) return false; for (auto const& q : def.groups) if (size_t(q.first) + q.count > ni) return false;
	void* p = NULL; why = "la tarjeta no crea la malla"; if (FAILED(pD3DDevice->CreateVertexBuffer(UINT(nv * 40), D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &g.vb, NULL)) || FAILED(g.vb->Lock(0, 0, &p, 0))) return false; memcpy(p, &f[32], nv * 40); g.vb->Unlock();
	if (FAILED(pD3DDevice->CreateIndexBuffer(UINT(ni * 2), D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT, &g.ib, NULL)) || FAILED(g.ib->Lock(0, 0, &p, 0))) return false; memcpy(p, idx, ni * 2); g.ib->Unlock(); g.nvert = int(nv); g.nindex = int(ni); return true;
}
static bool SfStage3dTargets(std::string& why)
{
	SfStage3dGpu& g = sfStage; D3DDEVICE_CREATION_PARAMETERS cp; D3DDISPLAYMODE dm; cp.AdapterOrdinal = D3DADAPTER_DEFAULT; cp.DeviceType = D3DDEVTYPE_HAL; pD3DDevice->GetCreationParameters(&cp); pD3D->GetAdapterDisplayMode(cp.AdapterOrdinal, &dm); const int ask = Sf2hdStage3dSamples();
	for (int n = ask >= 8 ? 8 : ask >= 4 ? 4 : ask >= 2 ? 2 : 0; ; n = n > 2 ? n / 2 : 0) { const D3DMULTISAMPLE_TYPE ms = D3DMULTISAMPLE_TYPE(n);
		if (!n || (SUCCEEDED(pD3D->CheckDeviceMultiSampleType(cp.AdapterOrdinal, cp.DeviceType, D3DFMT_A8R8G8B8, TRUE, ms, NULL)) && SUCCEEDED(pD3D->CheckDeviceMultiSampleType(cp.AdapterOrdinal, cp.DeviceType, D3DFMT_D24S8, TRUE, ms, NULL)))) {
			if (SUCCEEDED(pD3DDevice->CreateRenderTarget(SF3D_VW, SF3D_VH, D3DFMT_A8R8G8B8, ms, 0, FALSE, &g.color, NULL)) && SUCCEEDED(pD3DDevice->CreateDepthStencilSurface(SF3D_VW, SF3D_VH, D3DFMT_D24S8, ms, 0, TRUE, &g.depth, NULL))) { g.samples = n; return true; }
			RELEASE(g.color) RELEASE(g.depth) }
		if (!n) break; }
	why = "la tarjeta no crea la superficie"; return false;
}
static bool SfStage3dMirrorTarget(std::string& why)      // reflejo del agua: 768x448 (medio lienzo) dentro de 1024x512, sin antialias
{
	SfStage3dGpu& g = sfStage; if (!g.def->core.water) return true; why = "la tarjeta no crea el reflejo";
	return SUCCEEDED(pD3DDevice->CreateTexture(1024, 512, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &g.mirror, NULL)) && SUCCEEDED(g.mirror->GetSurfaceLevel(0, &g.mirrorTop)) && SUCCEEDED(pD3DDevice->CreateDepthStencilSurface(1024, 512, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, TRUE, &g.mirrorDepth, NULL));
}
static bool SfStage3dShaders(const SfStage3dCode& c, std::string& why)
{
	SfStage3dGpu& g = sfStage; why = "la tarjeta no admite los sombreadores"; auto vs = [](const std::string& s, IDirect3DVertexShader9** o) { return SUCCEEDED(pD3DDevice->CreateVertexShader((const DWORD*)s.data(), o)); };
	auto ps = [](const std::string& s, IDirect3DPixelShader9** o) { return SUCCEEDED(pD3DDevice->CreatePixelShader((const DWORD*)s.data(), o)); }; if (!vs(c.vs, &g.vs) || !vs(c.quadVs, &g.quadVs) || !ps(c.quadPs, &g.quadPs)) return false; if (!c.fine.empty() && !ps(c.fine, &g.fine)) g.fine = NULL; if (!c.front.empty() && !ps(c.front, &g.front)) g.front = NULL;
	for (int n = 0; n <= SF3D_LUCES; ++n) for (int m = 0; m < 2; ++m) for (int r = 0; r < 2; ++r) if (!c.ps[n][m][r].empty() && !ps(c.ps[n][m][r], &g.ps[n][m][r])) return false;
	for (int n = 0; n <= SF3D_LUCES; ++n) for (int r = 0; r < 2; ++r) if (!c.water[n][r].empty() && !ps(c.water[n][r], &g.water[n][r])) return false;
	for (int n = 0; n <= SF3D_LUCES; ++n) if (!c.wet[n].empty() && !ps(c.wet[n], &g.wet[n])) return false;
	for (int k = 0; k < 6; ++k) for (int n = 0; n <= SF3D_LUCES; ++n) if (!c.pool[k][n].empty() && !ps(c.pool[k][n], &g.pool[k][n])) return false;
	const D3DVERTEXELEMENT9 el[] = { { 0, 0, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_POSITION, 0 }, { 0, 12, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_NORMAL, 0 }, { 0, 16, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_TEXCOORD, 0 }, { 0, 24, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_TEXCOORD, 1 }, { 0, 32, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_COLOR, 0 }, D3DDECL_END() };
	const D3DVERTEXELEMENT9 eq[] = { { 0, 0, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_POSITION, 0 }, D3DDECL_END() };
	return SUCCEEDED(pD3DDevice->CreateVertexDeclaration(el, &g.decl)) && SUCCEEDED(pD3DDevice->CreateVertexDeclaration(eq, &g.quadDecl)) && SUCCEEDED(pD3DDevice->CreateStateBlock(D3DSBT_ALL, &g.saved));
}
// Luces de los poderes de un cuadro, en el plano de los luchadores (Y = 0): sitio y 1/alcance^2, color por intensidad. Devuelve cuantas.
static int SfStage3dLights(const sf2hd::stage3d_frame& f, float cx, bool mir, float lp[SF3D_LUCES][4], float lc[SF3D_LUCES][4])
{
	const Sf2hdStage3d& d = Sf2hdStage3dNow(*sfStage.def, f); float li[16] = {}, lx[16] = {}, lz[16] = {}, lr[16][3] = {}, la[16] = {}; int n = 0;      // la: alcance propio de cada luz
	for (int k = 0; k < f.nlights && !mir; ++k) { auto const& l = f.lights[k]; const float x = cx + (l.x / 4 - 192) * 7 / 9, z = d.HC - (l.y / 4 - d.H - f.dy); if (l.i <= 0) continue; int q = 0; while (q < n && (fabsf(lx[q] - x) > 26 || fabsf(lz[q] - z) > 26)) ++q; if (q == n) { if (n == 16) continue; ++n; lx[q] = x; lz[q] = z; }
		la[q] = (std::max)(la[q], l.reach > 0 ? l.reach : 1.0f); const float t = li[q] + l.i, s = l.i / t; lx[q] += (x - lx[q]) * s; lz[q] += (z - lz[q]) * s; lr[q][0] += (l.r - lr[q][0]) * s; lr[q][1] += (l.g - lr[q][1]) * s; lr[q][2] += (l.b - lr[q][2]) * s; li[q] = t; }
	while (n > SF3D_LUCES) { int w = 0; for (int q = 1; q < n; ++q) if (li[q] < li[w]) w = q; --n; li[w] = li[n]; lx[w] = lx[n]; lz[w] = lz[n]; la[w] = la[n]; for (int c = 0; c < 3; ++c) lr[w][c] = lr[n][c]; }
	if (d.peak > 0) for (int q = 0; q < n; ++q) li[q] = d.peak * (1 - expf(-li[q] / d.peak));      // tope del escenario: el lanzamiento de un Hadouken suma unas 27 veces la bola y quemaba lo cercano
	const float R = 200 * d.reach; for (int q = 0; q < n; ++q) { lp[q][0] = lx[q]; lp[q][1] = 0; lp[q][2] = lz[q]; lp[q][3] = 1 / (R * R * la[q] * la[q]); for (int c = 0; c < 3; ++c) lc[q][c] = li[q] * (lr[q][c] * 0.85f + 0.15f); }
	return n;
}
#include "sf2hd_stage3d_rain.h"
// Una vez por cuadro: carga el escenario de la pelea vigente (archivos y sombreadores en un hilo; a la tarjeta, una cosa por cuadro) y suelta el anterior.
static void SfStage3dTick()
{
	SfStage3dGpu& g = sfStage; int want = -1; const Sf2hdStage3d* def = Sf2hdStage3dWanted(&want); if (!pD3DDevice) return;
	if (want != g.stage) { if (g.state == 3) Sf2hdStage3dState(g.stage, 0, NULL); SfStage3dFree(); g.stage = want; g.again = false; } if (!def || g.state >= 3) return; g.def = def; std::string why;
	if (g.state == 0) { QueryPerformanceCounter(&g.t0); g.load = std::make_shared<SfStage3dLoad>(); g.state = 1; if (g.again) SfStage3dWork(g.load, *def, false); else std::thread(SfStage3dWork, g.load, *def, true).detach(); }
	if (g.state == 1) { if (!g.load->done) return; if (!g.load->data.ok) { SfStage3dFail(g.load->data.error); return; } if (!g.load->code.error.empty()) { SfStage3dFail(g.load->code.error); return; } g.state = 2; g.step = 0; }
	do { const int n = int(def->files.size()); bool ok = true;
		if (g.step < n) { IDirect3DTexture9* t = SfStage3dTexture(g.load->data.files[g.step], why); why += " (" + def->files[g.step] + ")"; g.tex.push_back(t); ok = t != NULL; }
		else if (g.step == n) { ok = SfStage3dMesh(*def, g.load->data.mesh, why); if (ok) SfFollowInit(*def, g.load->data.mesh, g.load->data.path); } else if (g.step == n + 1) ok = SfStage3dShaders(g.load->code, why) && SfMarInit(g.load->sea) && (!SfSunAny(*def) || (SfSunInit(g.load->code.sun) && (SfOcasoInit(g.load->code.ocaso), true))) && SfHerdInit(g.load->data.herd, g.load->code.herd) && (SfRainInit(*def, g.load->data.mesh, g.load->code.rain), true); else ok = SfStage3dTargets(why) && SfStage3dMirrorTarget(why);
		if (!ok) { SfStage3dFail(why); return; }
		if (++g.step > n + 2) { LARGE_INTEGER t1, hz; QueryPerformanceCounter(&t1); QueryPerformanceFrequency(&hz); char l[200]; sprintf(l, "listo en %.0f ms (archivos %.0f ms); %d vertices, %d triangulos, %d texturas, antialias %d", double(t1.QuadPart - g.t0.QuadPart) * 1000 / double(hz.QuadPart), g.load->data.ms, g.nvert, g.nindex / 3, n, g.samples);
			g.load.reset(); g.state = 3; g.again = false; Sf2hdStage3dState(g.stage, 1, l); } } while (g.again && g.state == 2);
}
#define SF2HD_AUTO_PINTA
#include "sf2hd_stage3d_auto.h"
// Donde va un grupo en este cuadro. false = no toca verlo (su recorrido no esta pasando).
static bool SfStage3dPlace(const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f)
{
	if ((q.nots & f.conds) || (q.piece >= 0 && !SfCarAny(q))) return false;
	if ((q.round && q.round != (f.second ? 2 : 1)) || (!q.show.empty() && !q.show[size_t(max(0.0f, f.time) / q.show_step) % q.show.size()])) return false;      // de otro round, o le toca a otro dibujo del turno
	float c[20]; if (!Sf2hdStage3dMatrix(q.path, f.time, c)) return false; if (q.stuck > 0 && q.stuck <= 4) { const int k = q.stuck - 1; if (!(f.slid >> k & 1)) return false; c[3] += f.slide[k][0] * 7 / 9; c[11] -= f.slide[k][1]; }      // "pegado"
	if (q.faced) { const float X = q.face[0], Y = q.face[1], t = (X - (f.cam - sfStage.def->center + f.look) * 7 / 9) / (sfStage.def->D + Y), k = sqrtf(1 + t * t); for (int i = 0; i < 4; ++i) { const float x = c[i] - (i == 3 ? X : 0), y = c[4 + i] - (i == 3 ? Y : 0); c[i] = x * k + (i == 3 ? X : 0); c[4 + i] = (x * t + y) / k + (i == 3 ? Y : 0); } }      // "de_frente": gira lo que se la mira de lado (tangente t); con esa X y esa Y la proyeccion de siempre da justo la de una camara puesta delante de su eje
	if (q.lean > 0 && Sf2hdStage3dCarNow()) Sf2hdStage3dCarLean(sfStage.def->car, *Sf2hdStage3dCarNow(), q.lean, c);      // "amortigua"
	if (q.sign >= 0) { auto const& g = Sf2hdStage3dSignsNow(); const float t = g.hit[q.sign] < 0 ? -1 : f.time - g.hit[q.sign] - q.sign_wait; if ((q.sign_part == 0) != (t < 0) || (q.sign_part == 2 && q.fly[10] > 0 && t >= q.fly[10])) return false; if (q.sign_part >= 2) Sf2hdStage3dFly(q.fly, t, g.dir[q.sign], c); if (q.sign_part == 3) { float p[3]; for (int i = 0; i < 3; ++i) p[i] = c[i * 4] * q.fly[0] + c[i * 4 + 1] * q.fly[1] + c[i * 4 + 2] * q.fly[2] + c[i * 4 + 3]; const float h = p[2] - q.fly[9], k = 1 / (1 + (h > 0 ? h : 0) / 60), d = g.dir[q.sign] * k; for (int i = 0; i < 12; ++i) c[i] = 0; c[0] = d; c[3] = p[0] - d * q.fly[0]; c[5] = k; c[7] = p[1] - k * q.fly[1]; c[10] = 1; } }      // "letrero"
	const float* s = f.config == &sfStage.def->core ? Sf2hdStage3dNow(*sfStage.def, f).sun.pos : NULL; float d[3] = {}, l = 0; if (s) for (int i = 0; i < 3; ++i) { d[i] = s[i] - c[i * 4 + 3]; l += d[i] * d[i]; }
	for (int i = 0; i < 4; ++i) { c[12 + i] = i < 3 && l > 0 ? d[i] / sqrtf(l) : 0; c[16 + i] = i < 3 ? q.day[i] : 0; }
	pD3DDevice->SetVertexShaderConstantF(4, c, 5); return true;
}
#define SF2HD_EN_PINTA
#include "sf2hd_stage3d_en.h"
// Pinta la malla de un cuadro en su superficie. filas: lo que se va a ver. Deja el dispositivo como estaba.
// how: 0 = agua con tono fijo; 1 = el reflejo (la malla boca abajo respecto al suelo, a medio lienzo y sin el suelo; false = este escenario no lleva agua); 2 = agua con el reflejo que se acaba de pintar
static bool SfStage3dDraw(const sf2hd::stage3d_frame& f, const RECT& filas, int how = 0, const SfStage3dView* view = NULL)
{
	SfStage3dGpu& g = sfStage; if (g.state != 3 || !g.def || f.config != &g.def->core) return false; const Sf2hdStage3d& d = Sf2hdStage3dNow(*g.def, f); const bool mir = how == 1, front = view && view->front; if (mir && (!d.core.water || d.reflect <= 0)) return false;
	IDirect3DSurface9 *back = NULL, *old = NULL; pD3DDevice->GetRenderTarget(0, &back); pD3DDevice->GetDepthStencilSurface(&old); g.saved->Capture(); pD3DDevice->SetDepthStencilSurface(NULL);
	bool ok = SUCCEEDED(pD3DDevice->SetRenderTarget(0, view ? view->color : mir ? g.mirrorTop : g.color)) && SUCCEEDED(pD3DDevice->SetDepthStencilSurface(view ? view->depth : mir ? g.mirrorDepth : g.depth)); const DWORD div = mir ? 2 : 1; const D3DVIEWPORT9 vp = { 0, 0, view ? view->w : SF3D_VW / div, view ? view->h : SF3D_VH / div, 0.0f, 1.0f }; pD3DDevice->SetViewport(&vp); if (!mir && !view) { g.painted = false; g.how = how; }
	static const DWORD rs[][2] = { { D3DRS_CULLMODE, D3DCULL_NONE }, { D3DRS_FILLMODE, D3DFILL_SOLID }, { D3DRS_ALPHATESTENABLE, FALSE }, { D3DRS_STENCILENABLE, FALSE }, { D3DRS_FOGENABLE, FALSE }, { D3DRS_SRGBWRITEENABLE, FALSE }, { D3DRS_CLIPPLANEENABLE, 0 }, { D3DRS_COLORWRITEENABLE, 15 }, { D3DRS_BLENDOP, D3DBLENDOP_ADD },
		{ D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD }, { D3DRS_SRCBLEND, D3DBLEND_SRCALPHA }, { D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA }, { D3DRS_SEPARATEALPHABLENDENABLE, TRUE }, { D3DRS_SRCBLENDALPHA, D3DBLEND_ONE }, { D3DRS_DESTBLENDALPHA, D3DBLEND_INVSRCALPHA }, { D3DRS_ZFUNC, D3DCMP_LESSEQUAL }, { D3DRS_SCISSORTESTENABLE, TRUE }, { D3DRS_MULTISAMPLEANTIALIAS, TRUE }, { D3DRS_MULTISAMPLEMASK, 0xffffffff }, { D3DRS_DEPTHBIAS, 0 }, { D3DRS_SLOPESCALEDEPTHBIAS, 0 }, { D3DRS_ZENABLE, TRUE }, { D3DRS_ZWRITEENABLE, TRUE } };
	for (auto const& r : rs) pD3DDevice->SetRenderState(D3DRENDERSTATETYPE(r[0]), r[1]); RECT tij = filas; if (mir) { tij.left /= 2; tij.right /= 2; tij.top = max(filas.top, LONG((d.H + f.dy + d.HC * d.box[2]) * 4) - 24) / 2; tij.bottom /= 2; } pD3DDevice->SetScissorRect(&tij); DWORD hueco = front ? 0u : 0xff000000u; if (mir) for (int c = 0; c < 3; ++c) hueco |= DWORD(min(1.0f, max(0.0f, d.sky[c] * float(15 + 2 * f.level) / 45)) * 255 + 0.5f) << (16 - 8 * c);      // el reflejo mira mas alto que el cielo pintado: ahi, su color
	if (mir && d.polish) hueco &= 0x00ffffff;      // piso pulido: en el reflejo el alfa dice donde hay un luchador
	ok = ok && SUCCEEDED(pD3DDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, hueco, 1.0f, 0)); if (mir && d.polish) pD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 7);
	for (int i = 0; i < 4; ++i) { const DWORD wrap = i == 1 || i == 3 ? D3DTADDRESS_CLAMP : D3DTADDRESS_WRAP; pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSU, wrap); pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSV, wrap); pD3DDevice->SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(i, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
		pD3DDevice->SetSamplerState(i, D3DSAMP_MINFILTER, i ? D3DTEXF_LINEAR : D3DTEXF_ANISOTROPIC); pD3DDevice->SetSamplerState(i, D3DSAMP_MAXANISOTROPY, 4); pD3DDevice->SetSamplerState(i, D3DSAMP_SRGBTEXTURE, FALSE); pD3DDevice->SetSamplerState(i, D3DSAMP_MIPMAPLODBIAS, 0); pD3DDevice->SetSamplerState(i, D3DSAMP_MAXMIPLEVEL, 0); }
	if (d.sharp > 0 && !mir) { const float b = view ? -0.5f * d.sharp : -d.sharp; DWORD v; memcpy(&v, &b, 4); pD3DDevice->SetSamplerState(0, D3DSAMP_MIPMAPLODBIAS, v); }
	const float cx0 = (f.cam - d.center) * 7 / 9, look = f.look * 7 / 9, cx = cx0 + look, zn = 100, zf = d.zfar, a = zf / (zf - zn), bright = float(15 + 2 * f.level) / 45; const float vc[12] = { cx, d.D, d.HC, d.H + f.dy, d.D * 9 / 7 / 192 * (view ? view->kx : 1), a, -zn * a, 0, 0, 0, 0, 0 }, half[4] = { -1.0f / vp.Width + (view ? view->ox : 0) + look * 9 / 7 / 192 * (view ? view->kx : 1), 1.0f / vp.Height + (view ? view->oy : 0), view ? view->ky - 1 : 0, 0 };
	pD3DDevice->SetVertexShaderConstantF(0, vc, 3); pD3DDevice->SetVertexShaderConstantF(3, half, 1);
	// luces de los poderes: las del cuadro, en el plano de los luchadores (Y = 0). Las que van juntas (el mismo proyectil) cuentan como una sola.
	float lp[SF3D_LUCES][4] = {}, lc[SF3D_LUCES][4] = {}; const int n = SfStage3dLights(f, cx0, mir, lp, lc);
	const float eye[4] = { cx, -d.D, d.HC, d.depth }; pD3DDevice->SetPixelShaderConstantF(1, eye, 1); if (n) { pD3DDevice->SetPixelShaderConstantF(4, &lp[0][0], n); pD3DDevice->SetPixelShaderConstantF(12, &lc[0][0], n); }
	pD3DDevice->SetVertexDeclaration(g.decl); pD3DDevice->SetVertexShader(g.vs); pD3DDevice->SetStreamSource(0, g.vb, 0, 40); pD3DDevice->SetIndices(g.ib); int mode = -1;
	const bool rain = SfRainNow(f) && !mir && !front, sun = d.sun.on && f.lit && !mir; bool glints = sun && d.sun.glints > 0 && !front; if (!mir && !view) sfSun.fresh = false;
	for (auto const& q : d.groups) { if (!ok || (view && view->solid ? !q.solid : q.front != front) || (q.conds && !(q.conds & f.conds)) || (mir && (q.water || q.sea || q.dull)) || (q.at.kinds && !SfEnAny(q, f)) || !SfStage3dPlace(q, f)) continue;
		if (glints && q.mode == 2) { glints = false; mode = -1; pD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR);
			const float still[4] = {}; pD3DDevice->SetVertexShaderConstantF(2, still, 1); for (auto const& m : d.groups) if (ok && !m.front && m.sun > 0 && m.mode == 0 && (!m.conds || (m.conds & f.conds)) && SfStage3dPlace(m, f)) ok = SfSunGroup(d, m, bright, g.tex, g.nvert); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA); SfStage3dPlace(q, f); }
		if (q.mode != mode) { mode = q.mode; pD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, mode == 0); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, mode >= 2); if (mode >= 2) { pD3DDevice->SetRenderState(D3DRS_SRCBLEND, mode == 3 ? D3DBLEND_DESTCOLOR : D3DBLEND_SRCALPHA); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, mode == 3 ? D3DBLEND_ONE : D3DBLEND_INVSRCALPHA); } pD3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, mode == 0 ? D3DTEXF_ANISOTROPIC : D3DTEXF_LINEAR); }
		const int lights = mode == 1 || q.powers <= 0 ? 0 : n; const bool map = q.map >= 0, rel = lights && q.relief >= 0; const float du = q.counter >= 0 ? f.counter[q.counter] * q.spin : 0, spin[4] = { q.spin_v ? 0 : du, q.spin_v ? du : 0, mir ? 1.0f : 0.0f, mir && q.mrow > 0 ? 2 * (q.mrow - d.H) / d.D : 0 }, par[4] = { bright, q.map_max, d.force * q.powers, q.clear > 0 ? -q.clear : d.sheet };
		pD3DDevice->SetVertexShaderConstantF(2, spin, 1); pD3DDevice->SetPixelShaderConstantF(0, par, 1); if (d.toned) pD3DDevice->SetPixelShaderConstantF(48, &q.tone.gain[0][0], 5); pD3DDevice->SetTexture(0, g.tex[q.tex]); pD3DDevice->SetTexture(1, map ? g.tex[q.map] : NULL); pD3DDevice->SetTexture(2, rel ? g.tex[q.relief] : NULL); pD3DDevice->SetPixelShader(g.ps[lights][map][rel]);
		if (q.part == 1 && d.body.shiny) { const int step = SfStage3dStep(lights); if (step > lights) { pD3DDevice->SetPixelShaderConstantF(4 + lights, lp[lights], step - lights); pD3DDevice->SetPixelShaderConstantF(12 + lights, lc[lights], step - lights); } pD3DDevice->SetPixelShaderConstantF(20, d.body.gloss, 5); pD3DDevice->SetPixelShader(g.wet[step]); }
		if (q.pool) { const int step = SfStage3dStep(lights); if (step > lights) { pD3DDevice->SetPixelShaderConstantF(4 + lights, lp[lights], step - lights); pD3DDevice->SetPixelShaderConstantF(12 + lights, lc[lights], step - lights); }
			const float* k = d.pool_c, *b = d.pool_box, z[5][4] = { { f.time, k[0], k[1], k[2] }, { b[0], 1 / b[1], b[2], 1 / b[3] }, { b[4], q.glaze, k[3], k[4] }, { k[5], k[6], k[7], 0 }, { q.tile[0], q.tile[1], q.tile[2], q.tile[3] } };
			pD3DDevice->SetPixelShaderConstantF(20, &z[0][0], 5); if (q.pool_tex >= 0) pD3DDevice->SetTexture(2, g.tex[q.pool_tex]); if (q.pool == 1) pD3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_ANISOTROPIC); pD3DDevice->SetPixelShader(g.pool[q.pool][step]); }
		if (q.water && d.polish) pD3DDevice->SetPixelShaderConstantF(54, d.shine, 2);
		if (q.water && d.streaks) pD3DDevice->SetPixelShaderConstantF(42, &d.streak[0][0], 6);
		if (q.water) { const float t = d.water_clock >= 0 ? f.counter[d.water_clock] * 6.2831853f / 256 : 0, w[8] = { d.core.level, d.reflect, 0.0016f * sinf(t), 0.012f * cosf(t), 1 / (d.box[1] - d.box[0]), -d.box[0] / (d.box[1] - d.box[0]), d.box[2], 1 / (d.box[3] - d.box[2]) }, tone[4] = { d.tone[0], d.tone[1], d.tone[2], float(f.nrings) }; float ring[6][4] = {}; for (int k = 0; k < f.nrings && k < 6; ++k) { ring[k][0] = f.rings[k].x; ring[k][1] = f.rings[k].y; ring[k][2] = f.rings[k].r; ring[k][3] = f.rings[k].f; }
			pD3DDevice->SetPixelShaderConstantF(2, w, 2); pD3DDevice->SetPixelShaderConstantF(20, tone, 1); pD3DDevice->SetPixelShaderConstantF(21, &ring[0][0], 6); static const float same[4] = { 1, 1, 0, 0 }; pD3DDevice->SetPixelShaderConstantF(27, view ? view->esc : same, 1); pD3DDevice->SetTexture(2, g.tex[d.water_map]); pD3DDevice->SetTexture(3, how == 2 ? g.mirror : NULL); pD3DDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP); const int step = SfStage3dStep(lights); if (step > lights) { pD3DDevice->SetPixelShaderConstantF(4 + lights, lp[lights], step - lights); pD3DDevice->SetPixelShaderConstantF(12 + lights, lc[lights], step - lights); } pD3DDevice->SetPixelShader(g.water[step][how == 2]); }
		if (!q.herd.empty() || q.herd_spots) { const int step = SfStage3dStep(lights); if (step > lights) { pD3DDevice->SetPixelShaderConstantF(4 + lights, lp[lights], step - lights); pD3DDevice->SetPixelShaderConstantF(12 + lights, lc[lights], step - lights); } ok = SfHerdDraw(d, q, step, g.vb, g.ib, g.decl, g.vs); continue; }
		const bool wetted = rain && q.rain; if (wetted) SfRainGroup(d, q, f, cx, lights, lp, lc, false);
		if (q.sea) { const int step = SfStage3dStep(lights); if (step > lights) { pD3DDevice->SetPixelShaderConstantF(4 + lights, lp[lights], step - lights); pD3DDevice->SetPixelShaderConstantF(12 + lights, lc[lights], step - lights); } SfMarSet(d.mar, q.sea, f.time, lights); }
		ok = q.piece >= 0 ? SfCarDraw(d, q, f, cx0, cx, g.nvert) : q.at.kinds || q.at.fixed ? SfEnDraw(d, q, f, cx0, cx, half, g.nvert) : q.part ? SfFollowDraw(d, size_t(&q - &d.groups[0]), f.time, g.vb, g.ib) : SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, g.nvert, q.first, q.count / 3));
		if (wetted) { if (ok && q.rain == 4 && d.rain.more_time != 0 && f.lit) { float m[12]; if (Sf2hdStage3dMatrix(q.path, f.time + d.rain.more_time, m)) { m[11] += d.rain.more_up; pD3DDevice->SetVertexShaderConstantF(4, m, 3); SfRainGroup(d, q, f, cx, lights, lp, lc, true); ok = SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, g.nvert, q.first, q.count / 3)); } }      // nubes: otra pasada, mas cargadas
			pD3DDevice->SetTexture(3, NULL); pD3DDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP); }
		if (q.sea) pD3DDevice->SetVertexShader(g.vs);
		if (q.water) { pD3DDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP); pD3DDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP); pD3DDevice->SetTexture(3, NULL); } }
	if (ok && sun && !view) sfSun.fresh = SfSunScene(d, f, bright, vc, g.tex, g.nvert, g.quadDecl, g.quadVs);
	if (ok && rain) SfRainDraw(d, f, cx, bright, lp, lc);
	for (int i = 0; i < 4; ++i) pD3DDevice->SetTexture(i, NULL); pD3DDevice->SetStreamSource(0, NULL, 0, 0); pD3DDevice->SetIndices(NULL); pD3DDevice->SetDepthStencilSurface(NULL); pD3DDevice->SetRenderTarget(0, back); pD3DDevice->SetDepthStencilSurface(old); RELEASE(back) RELEASE(old) g.saved->Apply();
	if (view) return ok; if (!mir) g.painted = ok; if (!ok) SfStage3dFail("la tarjeta no dibuja la malla"); return ok;
}
static bool SfStage3dCopy(IDirect3DTexture9* to, const RECT& r) { IDirect3DSurface9* s = NULL; const bool ok = sfStage.color && SUCCEEDED(to->GetSurfaceLevel(0, &s)) && SUCCEEDED(pD3DDevice->StretchRect(sfStage.color, &r, s, &r, D3DTEXF_NONE)); RELEASE(s) return ok; }

// Cuadro pintado por el procesador: escenario + su lienzo (con alfa) encima, en una textura de 2048x1024. NULL = este cuadro no lleva escenario 3D.
static IDirect3DTexture9* SfStage3dCanvas(const unsigned int* frame, int w, int h)
{
	const sf2hd::stage3d_frame* f = Sf2hdStage3dFrame(); SfStage3dGpu& g = sfStage; if (!f || w != SF3D_VW || h != SF3D_VH || g.state != 3) return NULL; const RECT all = { 0, 0, SF3D_VW, SF3D_VH };
	if (!g.canvas) { IDirect3DSurface9* s = NULL; if (FAILED(pD3DDevice->CreateTexture(2048, 1024, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &g.canvas, NULL)) || FAILED(pD3DDevice->CreateTexture(2048, 1024, 1, D3DUSAGE_DYNAMIC, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &g.up, NULL)) || FAILED(g.canvas->GetSurfaceLevel(0, &s))) { SfStage3dFail("la tarjeta no crea el lienzo"); return NULL; }
		pD3DDevice->ColorFill(s, NULL, 0xff000000u); s->Release(); }
	SfLitUpload(g.up, frame, w, h); pD3DDevice->BeginScene(); const bool esp = f->lit && Sf2hdStage3dMirror() && SfStage3dDraw(*f, all, 1); bool ok = SfStage3dDraw(*f, all, esp ? 2 : 0) && SfStage3dCopy(g.canvas, all);
	if (ok) { IDirect3DSurface9 *back = NULL, *old = NULL, *s = NULL; pD3DDevice->GetRenderTarget(0, &back); pD3DDevice->GetDepthStencilSurface(&old); g.saved->Capture(); g.canvas->GetSurfaceLevel(0, &s); pD3DDevice->SetDepthStencilSurface(NULL); pD3DDevice->SetRenderTarget(0, s); const D3DVIEWPORT9 vp = { 0, 0, SF3D_VW, SF3D_VH, 0.0f, 1.0f }; pD3DDevice->SetViewport(&vp);
		static const DWORD rs[][2] = { { D3DRS_ZENABLE, FALSE }, { D3DRS_CULLMODE, D3DCULL_NONE }, { D3DRS_FILLMODE, D3DFILL_SOLID }, { D3DRS_ALPHATESTENABLE, FALSE }, { D3DRS_STENCILENABLE, FALSE }, { D3DRS_SCISSORTESTENABLE, FALSE }, { D3DRS_FOGENABLE, FALSE }, { D3DRS_SRGBWRITEENABLE, FALSE }, { D3DRS_COLORWRITEENABLE, 7 }, { D3DRS_BLENDOP, D3DBLENDOP_ADD }, { D3DRS_SEPARATEALPHABLENDENABLE, FALSE }, { D3DRS_SRCBLEND, D3DBLEND_ONE }, { D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA }, { D3DRS_ALPHABLENDENABLE, TRUE } };
		for (auto const& r : rs) pD3DDevice->SetRenderState(D3DRENDERSTATETYPE(r[0]), r[1]); pD3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT); pD3DDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT); pD3DDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_NONE); pD3DDevice->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, FALSE);
		pD3DDevice->SetVertexDeclaration(g.quadDecl); pD3DDevice->SetVertexShader(g.quadVs); pD3DDevice->SetPixelShader(g.quadPs); pD3DDevice->SetTexture(0, g.up); const float px = 1.0f / SF3D_VW, py = 1.0f / SF3D_VH, u = 0.75f, v = 0.875f; const float q[16] = { -1 - px, 1 + py, 0, 0, 1 - px, 1 + py, u, 0, -1 - px, -1 + py, 0, v, 1 - px, -1 + py, u, v };
		ok = SUCCEEDED(pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16)); pD3DDevice->SetTexture(0, NULL); pD3DDevice->SetRenderTarget(0, back); pD3DDevice->SetDepthStencilSurface(old); RELEASE(s) RELEASE(back) RELEASE(old) g.saved->Apply(); }
	pD3DDevice->EndScene(); return ok ? g.canvas : NULL;
}
static IDirect3DTexture9* SfStage3dUp(IDirect3DTexture9*& t, const unsigned int* px) { if (!px) return NULL; if (!t && FAILED(pD3DDevice->CreateTexture(2048, 1024, 1, D3DUSAGE_DYNAMIC, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &t, NULL))) { t = NULL; return NULL; } SfLitUpload(t, px, SF3D_VW, SF3D_VH); return t; }

// Encima del cuadro ya iluminado (lit, 1536x896) y debajo del marcador. aux: su alfa dice que hay en cada pixel (1 marcador y nativo, 2 y 3 luchadores).
static void SfStage3dSunOver(IDirect3DTexture9* lit, IDirect3DTexture9* aux)
{
	const sf2hd::stage3d_frame* f = Sf2hdStage3dFrame(); SfStage3dGpu& g = sfStage; if (!lit || !aux || !f || !f->lit || !sfSun.fresh || g.state != 3 || !g.def) return; const Sf2hdStage3dSun& s = Sf2hdStage3dNow(*g.def, *f).sun; const RECT rows = SfFilas(0); const bool solid = !s.dawn && SfFrontSolid(*f, rows);
	pD3DDevice->BeginScene(); IDirect3DSurface9 *back = NULL, *old = NULL; pD3DDevice->GetRenderTarget(0, &back); pD3DDevice->GetDepthStencilSurface(&old); g.saved->Capture(); pD3DDevice->SetDepthStencilSurface(NULL);
	static const DWORD rs[][2] = { { D3DRS_ZENABLE, FALSE }, { D3DRS_CULLMODE, D3DCULL_NONE }, { D3DRS_FILLMODE, D3DFILL_SOLID }, { D3DRS_ALPHATESTENABLE, FALSE }, { D3DRS_STENCILENABLE, FALSE }, { D3DRS_FOGENABLE, FALSE }, { D3DRS_SRGBWRITEENABLE, FALSE }, { D3DRS_COLORWRITEENABLE, 7 }, { D3DRS_BLENDOP, D3DBLENDOP_ADD }, { D3DRS_SEPARATEALPHABLENDENABLE, FALSE }, { D3DRS_SRCBLEND, D3DBLEND_ONE }, { D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR }, { D3DRS_ALPHABLENDENABLE, TRUE }, { D3DRS_SCISSORTESTENABLE, TRUE } };
	for (auto const& r : rs) pD3DDevice->SetRenderState(D3DRENDERSTATETYPE(r[0]), r[1]); pD3DDevice->SetVertexDeclaration(g.quadDecl); pD3DDevice->SetVertexShader(g.quadVs);
	SfSunSampler(0, aux, false); SfSunSampler(1, s.dawn ? sfSun.scene : sfSun.half[0], true); if (s.dawn) pD3DDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, TRUE); SfSunSampler(2, sfSun.beams, true); SfSunSampler(3, sfSun.seen, false); { const float si[4] = { solid ? 1.0f : 0.0f, 0, 0, 0 }; if (solid) SfSunSampler(4, sfFrontTex, false); pD3DDevice->SetPixelShaderConstantF(9, si, 1); } const float t = s.force, c[6][4] = { { sfSun.at[0], sfSun.at[1], sfSun.at[2], sfSun.at[3] }, { 1.0f / SFSUN_W, 1.0f / SFSUN_H, 0, 0 }, { s.halo * t, s.air * t, s.beams * t, s.streak * t }, { s.star * t, s.lens * t, s.glow, s.fighters }, { float(15 + 2 * f->level) / 45, s.dawn ? s.floor : s.hidden, s.dawn ? fmodf(f->time * 59.6374f, 256.0f) * 6.2831853f / 256 : 0, 0 }, { s.color[0], s.color[1], s.color[2], 0 } };
	pD3DDevice->SetPixelShaderConstantF(2, &c[0][0], 6); const bool low = s.rich() && SfOcasoPre(fmodf(f->time, 24.0f) * 6.2831853f / 24, s.fan * t, s.chain * t, rows); if (low) { SfSunSampler(5, sfOcaso.rombo, true); SfSunSampler(6, sfOcaso.cadena, true); } IDirect3DSurface9* to = NULL; if (SUCCEEDED(lit->GetSurfaceLevel(0, &to))) { const D3DVIEWPORT9 vp = { 0, 0, SF3D_VW, SF3D_VH, 0.0f, 1.0f }; pD3DDevice->SetRenderTarget(0, to); pD3DDevice->SetViewport(&vp); pD3DDevice->SetScissorRect(&rows); to->Release();
		static const float q[16] = { -1, 1, 0, 0, 1, 1, 0, 0, -1, -1, 0, 0, 1, -1, 0, 0 }; pD3DDevice->SetPixelShader(sfSun.ps[s.dawn ? SFSUN_ALBA : SFSUN_SOBRE]); if (s.dawn) { const float por[4] = { c[2][0], 1, c[2][2], s.water * t }, mas[4] = { c[2][0], 0, c[2][2], 0 }; pD3DDevice->SetPixelShaderConstantF(4, por, 1); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE); pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16); pD3DDevice->SetPixelShaderConstantF(4, mas, 1); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR); }      // "alba": primero lo que aclara multiplicando, luego lo que se suma
		pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16);
		if (s.rich()) { pD3DDevice->SetPixelShader(low ? sfOcaso.ps[SFOC_SUMA] : sfSun.ps[SFSUN_OCASO]); for (int k = 0; k < 2; ++k) { const float oc[4] = { fmodf(f->time, 24.0f) * 6.2831853f / 24, s.fan * t, s.chain * t, k ? 0.0f : 1.0f }; if (!k && s.fan <= 0) continue; pD3DDevice->SetPixelShaderConstantF(8, oc, 1);      // rayos y cadena de destellos: primero lo que aclara multiplicando, luego lo que se suma
			pD3DDevice->SetRenderState(D3DRS_SRCBLEND, k ? D3DBLEND_ONE : D3DBLEND_DESTCOLOR); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, k ? D3DBLEND_INVSRCCOLOR : D3DBLEND_ONE); pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16); } } }
	for (int i = 0; i < 7; ++i) pD3DDevice->SetTexture(i, NULL); pD3DDevice->SetRenderTarget(0, back); pD3DDevice->SetDepthStencilSurface(old); RELEASE(back) RELEASE(old) g.saved->Apply(); pD3DDevice->EndScene();
}
#include "sf2hd_stage3d_front.h"
#include "sf2hd_bordes.h"
#include "sf2hd_stage3d_fine.h"
