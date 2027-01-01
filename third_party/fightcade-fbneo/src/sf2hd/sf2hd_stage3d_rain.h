// SF2HD v31 STAGE 3D: lluvia (bloque "lluvia" de escena.json). Lo incluye sf2hd_stage3d_gpu.h. Sin ese bloque no se crea nada y todo se pinta como siempre.
//  - Cuando llueve lo decide el nucleo con la RAM del juego (stage3d_frame::rain). Todo el movimiento sale del contador de cuadros 0xFF82F9 (stage3d_frame::tick,
//    256 pasos: cada ciclo cabe un numero ENTERO de veces) y, lo muy lento (niebla y rayo), de los segundos del round. Aqui no se recuerda nada de un cuadro a otro.
//  - La malla, las pinturas y la camara son las del escenario. Sus grupos con "en_lluvia" se pintan con el mismo sombreador mas el trozo de abajo (mojado, niebla, cielo).
//  - Encima, cuadraditos con posicion propia en el mundo: velo lejano, trazos medios, hilos de los aleros, ondas y salpicaduras. Estas salen de puntos repartidos sobre
//    las caras de la malla que miran hacia arriba. Los trazos cercanos se pintan aparte, sobre el cuadro ya iluminado y debajo del marcador (SfRainFront).
#pragma once
enum { SFRAIN_LUCES = 4, SFRAIN_VELO = 3000, SFRAIN_MEDIO = 690, SFRAIN_CERCA = 40, SFRAIN_TEJA = 900, SFRAIN_CRESTA = 1100, SFRAIN_PISO = 420 };      // cuantos hay; los trazos, con "cantidad" 1.5 (el tope)

// ---- los cuadraditos ----
static const char* SfRainHlsl() { return R"(
float4 cam : register(c0); float4 prj : register(c1); float4 med : register(c3); float4 lp[8] : register(c4); float4 lc[8] : register(c12);      // camara, como la malla; luces de los poderes
float4 ti : register(c20); float4 ca[3] : register(c21); float4 cb[3] : register(c24); float4 base : register(c27); float4 lu : register(c28); float4 lam[4] : register(c29); float4 lac : register(c33); float4 mo : register(c34); float4 ra : register(c35);      // ra = racha: cuantas gotas caen ahora (0..1), 2 pi x reloj, D de la camara
// ti = reloj 0..1, inclinacion, velocidad, profundidad de las luces; ca = por capa: y cerca, y lejos, filas de largo, medio ancho (filas); cb = caidas por ciclo, fuerza, fila de arriba, fila de abajo
// base = color y brillo; lu = luna en pantalla (columna, fila), 1/r2, fuerza; lam = lamparas (sitio, 1/r2); lac = su color y la fila del horizonte; mo = medidas de las salpicaduras y las ondas
struct S { float4 p : POSITION; float4 t : TEXCOORD0; float4 c : TEXCOORD1; };
struct E { float4 a : POSITION; float4 b : TEXCOORD0; };
float4 lugar(float3 p) { float w = cam.y + p.y; return float4((p.x - cam.x) * prj.x + med.x * w, (w * (1 - cam.w / 112) - (cam.z - p.z) * cam.y / 112) * (1 + med.z) + med.y * w, w * prj.y + prj.z, w); }
float2 pantalla(float3 p) { float s = cam.y / (cam.y + p.y); return float2(192 + (p.x - cam.x) * s * 1.2857143, cam.w + (cam.z - p.z) * s); }
float azar(float x) { return frac(sin(x * 127.1 + 11.7) * 4375.85); }
float3 luz(float3 p, float aire) {      // color de una gota: el de la noche, mas claro delante de la luna, el de las lamparas y el de los poderes
  float2 q = pantalla(p) - lu.xy; float3 c = base.rgb * (1 + lu.w * exp(-dot(q, q * float2(0.605, 1)) * lu.z));
  for (int k = 0; k < 4; ++k) { float3 d = p - lam[k].xyz; d.y *= aire; c += lac.rgb * exp(-dot(d, d) * lam[k].w); }
  float3 m = 0; for (int j = 0; j < 8; ++j) { float3 d = lp[j].xyz - p; d.y *= ti.w; float r = dot(d, d) + 1, v = saturate(1 - r * lp[j].w); m += lc[j].rgb * (v * v * (0.55 / (1 + r * 0.0048) + 0.6 / (1 + r * 0.00034))); }
  return (1 - (1 - saturate(c)) * exp(-m * 0.55)) * base.a; }
S traza_vs(E i) { S o; int k = int(i.b.z + 0.5); float y = lerp(ca[k].x, ca[k].y, i.a.x), n = max(1, floor(cb[k].x * ti.z * lerp(0.86, 1.14, i.b.w) + 0.5)), f = i.a.z + n * ti.x, v = floor(f); f -= v; v -= n * floor(v / n + 0.001);      // n caidas en 256 cuadros: al dar la vuelta el contador, todo encaja
  float s = cam.y / (cam.y + y), ancho = 298.67 / s * 1.12 + 40, h = azar(i.a.y * 61 + v * 7.31), largo = ca[k].z * lerp(0.7, 1.35, i.a.w), fila = lerp(cb[k].z - largo, cb[k].w, f) + largo * i.b.y;
  float x = h * ancho - (fila - largo * i.b.y - 100) * ti.y / s, z = cam.z - (fila - lac.w) / s; x = cam.x + ancho * (frac((x - cam.x) / ancho + 0.5) - 0.5) - largo * i.b.y * ti.y / s;      // la vuelta se decide una vez por gota, siempre fuera de cuadro
  float g = ca[k].w * lerp(0.75, 1.3, i.a.w), hay = saturate((ra.x * 1.14 - azar(i.a.w * 77 + i.a.y)) / 0.14), onda = k < 1.5 ? 0.90 + 0.14 * sin(x * 0.019 + y * 0.021 - ra.y) : 1;      // la racha quita y pone gotas; por el fondo pasan franjas mas cargadas
  float3 p = float3(x + i.b.x * g / s, y, z - i.b.x * g * ti.y / s); o.p = lugar(p); o.t = float4(i.b.x, i.b.y, 0, 0); o.c = float4(luz(float3(x, y, z), 0.45), cb[k].y * lerp(0.5, 1.2, i.a.w) * hay * onda); return o; }
float4 traza_ps(float4 t : TEXCOORD0, float4 c : TEXCOORD1) : COLOR { float a = saturate(1.6 - 1.6 * abs(t.x)) * smoothstep(0, 0.38, t.y) * smoothstep(1, 0.93, t.y); return float4(c.rgb * saturate(c.a * a), 0); }      // centro lleno y solo el borde suave
sampler2D aux : register(s1); float4 modo : register(c0); float4 ti2 : register(c1);      // modo.x = hay aux; y = lo que queda sobre los luchadores
float4 cerca_ps(float4 t : TEXCOORD0, float4 c : TEXCOORD1, float2 v : VPOS) : COLOR { float a = (1 - t.x * t.x); a *= smoothstep(0, 0.35, t.y) * smoothstep(1, 0.7, t.y);
  float4 q = tex2Dlod(aux, float4((v + 0.5) / float2(2048, 1024), 0, 0)); float m = floor(q.a * 255 + 0.5), hud = (abs(m - 1) < 0.5 && q.r >= 0.25 && v.y < 720) || abs(m - 9) < 0.5, gente = abs(m - 2.5) < 0.9; return float4(c.rgb * (c.a * a * (1 - modo.x * hud) * (1 - modo.x * gente * (1 - modo.y))), 0); }
sampler2D dib : register(s0);
S gota_vs(E i) { S o; float n = floor(i.b.w), f = i.a.w + n * ti.x, v = floor(f); f = (f - v) * 256 / n / mo.x; v -= n * floor(v / n + 0.001); float h = azar(i.a.w * 53 + v * 3.17), h2 = azar(h * 91 + 0.3), t = i.b.z * lerp(0.45, 1.5, h * h) * mo.y, tumba = (h2 - 0.5) * 0.7 + ti.y * 0.5; f *= lerp(0.75, 1.35, h2);      // mo.x = cuadros que dura
  float3 p = i.a.xyz + float3((h2 - 0.5) * 3 + (i.b.x + i.b.y * tumba) * t, -1.2, (i.b.y - 0.10) * t * 1.1); if (f >= 1) p = float3(0, -9999, 0); o.p = f >= 1 ? float4(0, 0, -1, 1) : lugar(p); float c = min(7, floor(f * 8)), d = floor(azar(h * 37 + 0.7) * 3.999);
  o.t = float4((c + 0.5 + (h > 0.5 ? 1 : -1) * i.b.x * 0.47) / 8, (d + 0.97 - i.b.y * 0.94) / 4, 0, 0); o.c = float4(luz(i.a.xyz, 1), mo.z * (1 - 0.35 * f)); return o; }
float4 gota_ps(float4 t : TEXCOORD0, float4 c : TEXCOORD1) : COLOR { return float4(c.rgb * saturate(c.a * tex2D(dib, t.xy).a), 0); }
S onda_vs(E i) { S o; float n = floor(i.b.w), f = i.a.w + n * ti.x, v = floor(f); f = (f - v) * 256 / n / (mo.x * 2.2); v -= n * floor(v / n + 0.001); float h = azar(i.a.w * 53 + v * 3.17), h2 = azar(h * 91 + 0.3), r = i.b.z * lerp(0.35, 1.5, h * h);
  o.p = f >= 1 ? float4(0, 0, -1, 1) : lugar(i.a.xyz + float3((h2 - 0.5) * 3 + i.b.x * r, i.b.y * r, 0.12)); o.t = float4(i.b.xy, f, 0); o.c = float4(luz(i.a.xyz, 1), mo.w * (1 - f) * (1 - f)); return o; }
float4 onda_ps(float4 t : TEXCOORD0, float4 c : TEXCOORD1) : COLOR { float d = length(t.xy), R = 0.12 + 0.82 * pow(t.z, 0.6), g = lerp(0.10, 0.045, t.z), e = (d - R) / g, e2 = (d - R * 0.55) / g; return float4(c.rgb * (c.a * (exp(-e * e) + 0.55 * exp(-e2 * e2)) * (0.45 + 0.55 * abs(t.y))), 0); }
S hilo_vs(E i) { S o; float chorro = step(0.9, i.b.w), g = 0.62 * i.b.w, n = 4 + floor(i.a.w * 3.99), f = i.a.w * 5 + n * ti.x, h = i.a.z - i.b.z; f = frac(f) * 256 / n / (7.8 * sqrt(max(h, 1) * 0.29));      // chorro = 1: hilo seguido; si no, una gota que cae acelerando
  float z = chorro > 0.5 ? lerp(i.a.z, i.b.z, i.b.y) : i.a.z - h * f * f + (1 - i.b.y) * min(1.2 + 9 * f, h * f * f), pasa = chorro > 0.5 ? 1 : step(f, 1); float3 p = float3(i.a.x + i.b.x * g * lerp(0.80 + 0.35 * i.b.y, 0.6, 1 - chorro), i.a.y, z);
  o.p = pasa > 0.5 ? lugar(p) : float4(0, 0, -1, 1); o.t = float4(i.b.x, p.z * 0.034 + ti.x * 11 + i.a.w * 7, i.a.w, i.b.y); o.c = float4(luz(p, 1), chorro); return o; }
float4 hilo_ps(float4 t : TEXCOORD0, float4 c : TEXCOORD1) : COLOR { float r = tex2D(dib, float2(t.z * 3 + t.x * 0.02, t.y)).g, a = c.a > 0.5 ? (0.22 + 1.25 * r * r) * (1 - 0.25 * t.w) : 0.95 * smoothstep(0, 0.7, t.w) * smoothstep(1, 0.9, t.w); return float4(c.rgb * saturate(a * 1.5 * (1 - t.x * t.x)), 0); }
S cortina_vs(E i) { S o; float al = i.b.z * (0.80 + 0.35 * ra.x); float3 p = i.a.xyz + float3(-i.b.y * al * ti.y, -1.0, i.b.y * al); o.p = lugar(p); o.t = float4(i.a.w, i.b.y, 0, 0); o.c = float4(luz(i.a.xyz, 1), i.b.w * (0.55 + 0.6 * ra.x)); return o; }      // el rebote de miles de gotas a lo largo de un canto
float4 cortina_ps(float4 t : TEXCOORD0, float4 c : TEXCOORD1) : COLOR { float a = tex2D(dib, float2(t.x * 0.045, t.y * 0.16 + ti2.x * 7)).r, b = tex2D(dib, float2(t.x * 0.017 + ti2.x, t.y * 0.09 + ti2.x * 4)).g, q = 1 - t.y; return float4(c.rgb * (c.a * q * q * smoothstep(0, 0.06, t.y + 0.05) * (0.22 + 1.5 * smoothstep(0.42, 0.95, a) * (0.35 + b))), 0); }
// ---- el agua que les cae encima a los luchadores (aux: 2 y 3 = cada uno; rg = normal). Los sitios de las salpicaduras los da el nucleo (stage3d_frame::drops) ----
S cuerpo_vs(E i) { S o; o.p = float4(i.a.xy, 0.5, 1); o.t = float4(i.a.zw, 0, 0); o.c = float4(luz(float3(cam.x + (i.b.x / 4 - 192) * 0.7777778, 0, cam.z - (i.b.y / 4 - cam.w)), 1), i.b.z); return o; }
bool marcador(float4 q, float y) { float m = floor(q.a * 255 + 0.5); return (abs(m - 1) < 0.5 && q.r >= 0.25 && y < 200) || abs(m - 9) < 0.5; }      // el escenario 3D tambien es material 1: solo cuentan las filas de las barras
float4 cuerpo_ps(float4 t : TEXCOORD0, float4 c : TEXCOORD1, float2 v : VPOS) : COLOR { return float4(c.rgb * saturate(c.a * tex2D(dib, t.xy).a) * (1 - marcador(tex2Dlod(aux, float4((v + 0.5) / float2(2048, 1024), 0, 0)), v.y)), 0); }
float4 pc : register(c2); float4 pl : register(c3);      // pc = eje x, altura, su numero en aux, fuerza; pl = color del brillo
float suyo(float2 h) { return abs(tex2Dlod(aux, float4((h + 0.5) / float2(2048, 1024), 0, 0)).a * 255 - pc.z) < 0.5; }
float hilos(float2 e, float2 N, float paso, float largo, float n) {      // hilos de agua que bajan: la gota va delante y deja su rastro
  float x = (e.x + N.x * 9) / paso, col = floor(x), r = azar(col * 0.37 + paso), r2 = azar(r * 71 + 0.13); x = (frac(x) - 0.5 - (r2 - 0.5) * 0.5) * paso + 2.2 * sin(e.y * 0.050 + r * 40) + 1.1 * sin(e.y * 0.137 + r2 * 40);
  float v = e.y / (largo * (0.75 + 0.6 * r)) - n * ti2.x + r2 * 9, w = floor(v), f = v - w; w -= n * floor(w / n + 0.001); float hay = step(0.42, azar(w * 0.61 + r * 13));
  return hay * (exp(-x * x / 1.3) * smoothstep(0.35, 0.96, f) * 0.62 + exp(-x * x / 3.2) * smoothstep(0.93, 0.97, f)) * smoothstep(1, 0.985, f); }
float4 piel_ps(float2 t : TEXCOORD0) : COLOR { float4 q = tex2Dlod(aux, float4(t, 0, 0)); clip(0.5 - abs(q.a * 255 - pc.z)); float2 h = floor(t * float2(2048, 1024)), e = h - pc.xy, N = q.rg * 2 - 1;
  float luzN = saturate(0.45 + 0.55 * (N.y * 0.8 - N.x * 0.5)), alto = 1 - (suyo(h - float2(0, 3)) + suyo(h - float2(0, 6)) + suyo(h - float2(0, 10))) / 3;
  float a = (hilos(e, N, 23, 150, 9) + 0.8 * hilos(e + 7, N, 37, 210, 7)) * luzN * 0.95 + alto * (0.18 + 0.24 * azar(floor(e.x / 5) * 0.71 + floor(ti2.x * 32) * 0.17));
  return float4(pl.rgb * saturate(a * pc.w), 0); }
)"; }

struct SfRainPoint { float v[8]; };
struct SfRainGpu { bool ok = false; IDirect3DVertexBuffer9* vb = NULL; IDirect3DIndexBuffer9* ib = NULL; IDirect3DVertexDeclaration9* decl = NULL; IDirect3DVertexShader9* vs[6] = {}; IDirect3DPixelShader9 *ps[8] = {}, *wet[2][SFRAIN_PASOS] = {}; int from[8] = {}, count[8] = {}; };      // vs: trazo, gota, onda, hilo; ps: lo mismo y el trazo cercano. tramos: velo, medio, cerca, gotas de teja, gotas de piso, ondas, hilos, cortinas de rebote
static SfRainGpu sfRain;
static void SfRainRelease() { auto& r = sfRain; RELEASE(r.vb) RELEASE(r.ib) RELEASE(r.decl) for (auto& p : r.vs) RELEASE(p) for (auto& p : r.ps) RELEASE(p) for (auto& a : r.wet) for (auto& p : a) RELEASE(p) r.ok = false; }
static int SfRainStep(int lights) { return lights <= 2 ? lights : lights <= 4 ? 3 : 4; }      // variantes para 0, 1, 2, 4 y 8 luces
static void SfRainCompile(SfRainCode& c, const std::string& scene, int near_, int far_)      // si algo no compila, ese escenario se queda sin lluvia y lo demas sigue igual
{
	static const char *const v[6] = { "traza_vs", "gota_vs", "onda_vs", "hilo_vs", "cortina_vs", "cuerpo_vs" }, *const p[8] = { "traza_ps", "gota_ps", "onda_ps", "hilo_ps", "cortina_ps", "cerca_ps", "cuerpo_ps", "piel_ps" }; std::vector<SfStage3dJob> jobs; std::string error; const std::string src(SfRainHlsl()); static const int lights[SFRAIN_PASOS] = { 0, 1, 2, 4, 8 };
	for (int k = 0; k < 6; ++k) jobs.push_back({ src, v[k], "vs_3_0", &c.vs[k], std::string() }); for (int k = 0; k < 8; ++k) jobs.push_back({ src, p[k], "ps_3_0", &c.ps[k], std::string() });
	for (int m = 0; m < 2; ++m) for (int n = 0; n < SFRAIN_PASOS; ++n) { char h[240]; sprintf(h, "#define LUCES %d\n#define MAPA 0\n#define RELIEVE 0\n#define AGUA 0\n#define LLUVIA %d\n#define CERCA (%d * 1e-9)\n#define LEJOS (%d * 1e-9)\n", lights[n], m + 1, near_, far_); jobs.push_back({ h + scene, "main_ps", "ps_3_0", &c.wet[m][n], std::string() }); }
	SfStage3dJobs(jobs, error); if (!error.empty()) { c = SfRainCode(); c.error = error; }
}
// Una vez, al cargar: reparte los puntos y sube los cuadraditos. mesh = malla.bin.
static bool SfRainInit(const Sf2hdStage3d& d, const std::vector<unsigned char>& mesh, const SfRainCode& code)
{
	auto& r = sfRain; SfRainRelease(); auto const& u = d.rain; if (!u.on) return false; if (code.vs[0].empty()) { SfLitLog(("sf2hd: escenario 3D sin lluvia: " + code.error).c_str()); return false; }
	for (int k = 0; k < 6; ++k) if (FAILED(pD3DDevice->CreateVertexShader((const DWORD*)code.vs[k].data(), &r.vs[k]))) { SfRainRelease(); return false; }
	for (int k = 0; k < 8; ++k) if (FAILED(pD3DDevice->CreatePixelShader((const DWORD*)code.ps[k].data(), &r.ps[k]))) { SfRainRelease(); return false; }
	for (int m = 0; m < 2; ++m) for (int n = 0; n < SFRAIN_PASOS; ++n) if (FAILED(pD3DDevice->CreatePixelShader((const DWORD*)code.wet[m][n].data(), &r.wet[m][n]))) { SfRainRelease(); return false; }
	unsigned seed = 20261230; auto U = [&]() { seed = seed * 1664525u + 1013904223u; return float((seed >> 8) & 0xffff) / 65536.0f; };
	std::vector<SfRainPoint> v; auto quad = [&](std::initializer_list<float> a, float b2, float b3, bool flat) { const float* q = a.begin(); for (int k = 0; k < 4; ++k) { SfRainPoint p = { { q[0], q[1], q[2], q[3], k & 1 ? 1.0f : -1.0f, k & 2 ? 1.0f : (flat ? -1.0f : 0.0f), b2, b3 } }; v.push_back(p); } };
	auto open = [&](int part) { r.from[part] = int(v.size() / 4); }; auto close = [&](int part) { r.count[part] = int(v.size() / 4) - r.from[part]; };
	static const int many[3] = { SFRAIN_VELO, SFRAIN_MEDIO, SFRAIN_CERCA }; for (int l = 0; l < 3; ++l) { open(l); for (int k = 0; k < many[l]; ++k) { const float a = U(), b = U(), c = U(), e = U(), g = U(); quad({ a, b, c, e }, float(l), g, false); } close(l); }
	// puntos sobre lo que mira hacia arriba, segun lo que ocupa en pantalla
	unsigned hd[8]; memcpy(hd, mesh.data(), 32); const unsigned char* vb = &mesh[32]; const unsigned short* ix = (const unsigned short*)&mesh[32 + size_t(hd[2]) * 40]; struct T { float a, p[3][3], n[3]; };
	for (int part = 0; part < 2; ++part) { std::vector<T> t; std::vector<float> sum; float all = 0;
		for (auto const& q : d.groups) if (q.rain == (part ? 2 : 1)) for (unsigned i = q.first; i + 2 < q.first + q.count; i += 3) { T e; float up[3]; for (int k = 0; k < 3; ++k) { memcpy(e.p[k], vb + size_t(ix[i + k]) * 40, 12); up[k] = max(0.0f, vb[size_t(ix[i + k]) * 40 + 12] / 127.5f - 1); e.n[k] = up[k]; }
			const float x = (e.p[0][0] + e.p[1][0] + e.p[2][0]) / 3, y = (e.p[0][1] + e.p[1][1] + e.p[2][1]) / 3, z = (e.p[0][2] + e.p[1][2] + e.p[2][2]) / 3, s = d.D / (d.D + y), row = d.H + (d.HC - z) * s; if (s <= 0 || fabsf(x) > 149.4f / s + 160 || row < 20 || row > 216) continue;
			float a[3], b[3], c[3]; for (int k = 0; k < 3; ++k) { a[k] = e.p[1][k] - e.p[0][k]; b[k] = e.p[2][k] - e.p[0][k]; } c[0] = a[1] * b[2] - a[2] * b[1]; c[1] = a[2] * b[0] - a[0] * b[2]; c[2] = a[0] * b[1] - a[1] * b[0]; const float m = max(up[0], max(up[1], up[2])); e.a = 0.5f * sqrtf(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]) * s * m * m * m * m; if (e.a <= 0) continue; all += e.a; t.push_back(e); sum.push_back(all); }
		std::vector<SfRainPoint> at; const int want = part ? SFRAIN_PISO : SFRAIN_TEJA; for (int tries = 0; !t.empty() && int(at.size()) < want && tries < want * 12; ++tries) { const float g = U() * all; T const& e = t[min(t.size() - 1, size_t(std::lower_bound(sum.begin(), sum.end(), g) - sum.begin()))]; float a = U(), b = U(); if (a + b > 1) { a = 1 - a; b = 1 - b; }
			const float n = e.n[0] + (e.n[1] - e.n[0]) * a + (e.n[2] - e.n[0]) * b; if (n * n * n * n * n * n < U()) continue; SfRainPoint p; for (int k = 0; k < 3; ++k) p.v[k] = e.p[0][k] + (e.p[1][k] - e.p[0][k]) * a + (e.p[2][k] - e.p[0][k]) * b; p.v[3] = U(); p.v[4] = U(); p.v[5] = part ? 7.2f * powf(d.D / (d.D + p.v[1]), 3) : 3.6f; at.push_back(p); }      // en el piso, mas chicas hacia el fondo
		// y a lo largo de las crestas que da la escena (caballetes); luego se barajan: con la mitad dibujada quedan de todas partes
		float whole = 0; for (auto const& c : u.crests) whole += c.length; for (int k = 0; k < SFRAIN_CRESTA && !part && whole > 0; ++k) { float g = U() * whole; size_t i = 0; while (i + 1 < u.crests.size() && g > u.crests[i].length) g -= u.crests[i++].length; auto const& c = u.crests[i]; g = min(1.0f, g / c.length); SfRainPoint p; for (int e = 0; e < 3; ++e) p.v[e] = c.a[e] + (c.b[e] - c.a[e]) * g; p.v[3] = U(); p.v[4] = U(); p.v[5] = (U() < 0.45f ? 8.4f : 5.2f) * (c.tall > 0 ? min(1.0f, c.tall / 6) : 1); at.push_back(p); }
		for (size_t k = at.size(); k > 1; --k) std::swap(at[k - 1], at[size_t(U() * k)]);
		open(3 + part); for (auto const& p : at) quad({ p.v[0], p.v[1], p.v[2], p.v[3] }, p.v[5], float(4 + int(p.v[4] * 4)), false); if (part) for (auto const& h : u.threads) for (int k = 0; k < 2; ++k) quad({ h.x, h.y - 1, h.bottom, U() }, 4.2f * h.size, 9 + float(k * 2), false); close(3 + part);
		if (part) { open(5); for (auto const& p : at) quad({ p.v[0], p.v[1], p.v[2], p.v[3] }, 1.15f * p.v[5], float(4 + int(p.v[4] * 4)), true); for (auto const& h : u.threads) quad({ h.x, h.y - 1, h.bottom, U() }, 5.5f * h.size, 7, true); close(5); } }
	open(6); for (auto const& h : u.threads) for (int k = 0; k < (h.size >= 0.9f ? 1 : 3); ++k) quad({ h.x + (k ? U() * 14 - 7 : 0), h.y, h.top, U() }, h.bottom, h.size, false); close(6);
	open(7); { float along = 0; for (auto const& c : u.crests) if (c.tall > 0) { const float l = sqrtf((c.b[0] - c.a[0]) * (c.b[0] - c.a[0]) + (c.b[1] - c.a[1]) * (c.b[1] - c.a[1]) + (c.b[2] - c.a[2]) * (c.b[2] - c.a[2])); for (int k = 0; k < 4; ++k) { const float* e = k & 1 ? c.b : c.a; SfRainPoint p = { { e[0], e[1], e[2], along + (k & 1 ? l : 0), 0, k & 2 ? 1.0f : 0.0f, c.tall, c.veil } }; v.push_back(p); } along += l; } } close(7);
	const D3DVERTEXELEMENT9 el[] = { { 0, 0, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_POSITION, 0 }, { 0, 16, D3DDECLTYPE_FLOAT4, 0, D3DDECLUSAGE_TEXCOORD, 0 }, D3DDECL_END() }; int most = 0; for (int c : r.count) most = max(most, c); std::vector<unsigned short> idx; for (int k = 0; k < most; ++k) for (int c : { 0, 1, 2, 1, 3, 2 }) idx.push_back((unsigned short)(k * 4 + c)); void* p = NULL;
	if (FAILED(pD3DDevice->CreateVertexDeclaration(el, &r.decl)) || FAILED(pD3DDevice->CreateVertexBuffer(UINT(v.size() * 32), D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &r.vb, NULL)) || FAILED(r.vb->Lock(0, 0, &p, 0))) { SfRainRelease(); return false; } memcpy(p, v.data(), v.size() * 32); r.vb->Unlock();
	if (FAILED(pD3DDevice->CreateIndexBuffer(UINT(idx.size() * 2), D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT, &r.ib, NULL)) || FAILED(r.ib->Lock(0, 0, &p, 0))) { SfRainRelease(); return false; } memcpy(p, idx.data(), idx.size() * 2); r.ib->Unlock(); return r.ok = true;
}
static bool SfRainNow(const sf2hd::stage3d_frame& f) { return f.rain && sfRain.ok && sfStage.def && sfStage.def->rain.on; }
// Rayo lejano: un solo pulso cada 12 a 16 s, segun los segundos del round (Sf2hdRainFlashAt, sf2hd_rain_sound.h: el trueno usa la misma cuenta). Sube y se apaga en menos de un segundo.
static float SfRainFlash(const Sf2hdStage3dRain& u, float t) { if (u.flash <= 0 || t <= 0) return 0; const float e = t - Sf2hdRainFlashAt(int(t / 14)); if (e < 0 || e > 0.95f) return 0; const float k = e < 0.12f ? e / 0.12f : 1 - (e - 0.12f) / 0.83f; return u.flash * k * k * (3 - 2 * k); }
// Rachas: 0 = afloja, 1 = arrecia. Suben y bajan despacio con los segundos del round.
static float SfRainGust(float t) { return 0.5f + 0.32f * sinf(t * 0.61f + 0.9f) + 0.18f * sinf(t * 1.37f); }
static void SfRainScreen(const Sf2hdStage3d& d, float cx, const float* p, float* col, float* row) { const float s = d.D / (d.D + p[1]); *col = 192 + (p[0] - cx) * s * 9 / 7; *row = d.H + (d.HC - p[2]) * s; }
// Pone el sombreador mojado para un grupo. Las luces y par (c0) ya estan puestos.
static void SfRainGroup(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f, float cx, int lights, const float lp[][4], const float lc[][4], bool second)
{
	auto const& u = d.rain; const bool lit = f.lit, high = lit && Sf2hdStage3dMirror(); const float flash = lit ? SfRainFlash(u, f.time) : 0; float c[14][4] = {}; auto put = [&](int k, float x, float y, float z, float w) { c[k][0] = x; c[k][1] = y; c[k][2] = z; c[k][3] = w; };
	const bool sky = q.rain == 3 || q.rain == 4, far_ = q.rain == 5; const float* tint = q.rain == 2 ? u.floor : q.rain == 3 ? u.sky : q.rain == 4 ? u.cloud : u.solid; const float w = min(1.0f, u.wet); for (int k = 0; k < 3; ++k) c[0][k] = 1 + (tint[k] - 1) * w; c[0][3] = q.rain == 4 ? (second ? u.more_dense : 1.35f) : 1;
	put(1, lit && q.rain && !sky ? w * (far_ ? 0.75f : 1) : 0, 1, f.tick / 256.0f, lit ? u.fog : 0); put(2, u.fog_rows[0], u.fog_rows[1], u.fog_from, fmodf(f.time * 0.006f, 1.0f)); put(3, fmodf(f.time * 0.035f, 1.0f), d.H, d.HC, d.D);      // x: el agua del piso, despacio y sin saltos
	
	put(4, flash, 0, 0, 1 / (u.flash_radius * u.flash_radius)); SfRainScreen(d, cx, u.flash_at, &c[4][1], &c[4][2]); float m[3] = { u.moon[0] - cx, u.moon[1], u.moon[2] }, l = sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]); put(5, m[0] / l, m[1] / l, m[2] / l, u.shine * (far_ ? 0.55f : q.sign_part == 2 ? 0.12f : 1)); const float glow = 1 + 0.9f * flash; put(6, u.gloss[0] * glow, u.gloss[1] * glow, u.gloss[2] * glow, sky ? 1.0f : 0.0f);
	SfRainScreen(d, cx, u.moon, &c[7][0], &c[7][1]); c[7][2] = 1 / (u.halo_radius * u.halo_radius); c[7][3] = lit ? u.halo : 0; for (size_t k = 0; k < 3 && k < u.lamps.size(); ++k) put(8 + int(k), u.lamps[k].at[0], u.lamps[k].at[1], u.lamps[k].at[2], 0); for (size_t k = u.lamps.size(); k < 3; ++k) put(8 + int(k), 0, -9e4f, 0, 0);
	put(11, u.lamp[0] * u.streak, u.lamp[1] * u.streak, u.lamp[2] * u.streak, high && !u.lamps.empty() ? 1.0f : 0.0f); put(12, u.flash_color[0], u.flash_color[1], u.flash_color[2], 0); put(13, u.mist[0], u.mist[1], u.mist[2], (u.slant * (0.85f + 0.40f * SfRainGust(f.time))) * 9 / 7);
	static const int most[SFRAIN_PASOS] = { 0, 1, 2, 4, 8 }; const int step = SfRainStep(lights); if (most[step] > lights) { pD3DDevice->SetPixelShaderConstantF(4 + lights, lp[lights], most[step] - lights); pD3DDevice->SetPixelShaderConstantF(12 + lights, lc[lights], most[step] - lights); }
	pD3DDevice->SetPixelShaderConstantF(28, &c[0][0], 14); pD3DDevice->SetTexture(3, sfStage.tex[u.tex]); pD3DDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP); pD3DDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP); pD3DDevice->SetPixelShader(sfRain.wet[q.rain == 2 && lit][step]);
}
// Constantes de los cuadraditos y dibujo de un tramo
static void SfRainSetup(const Sf2hdStage3d& d, const sf2hd::stage3d_frame& f, float cx, float bright, const float lp[][4], const float lc[][4])
{
	auto const& u = d.rain; const float flash = f.lit ? SfRainFlash(u, f.time) : 0; const float gust = SfRainGust(f.time); float c[16][4] = {}; auto put = [&](int k, float x, float y, float z, float w) { c[k][0] = x; c[k][1] = y; c[k][2] = z; c[k][3] = w; };
	put(0, f.tick / 256.0f, u.slant * (0.85f + 0.40f * gust), u.speed, d.depth); for (int l = 0; l < 3; ++l) { static const float a[3][4] = { { 445, 300, 9, 0.17f }, { 285, 60, 20, 0.25f }, { -70, -135, 38, 0.72f } }, b[3][4] = { { 4, 0.66f, -34, 177 }, { 7, 0.95f, -34, 223 }, { 12, 0.42f, -48, 264 } }; memcpy(c[1 + l], a[l], 16); memcpy(c[4 + l], b[l], 16); }
	for (int k = 0; k < 3; ++k) c[7][k] = u.drop[k] * (1 + 0.25f * flash); c[7][3] = bright; SfRainScreen(d, cx, u.moon, &c[8][0], &c[8][1]); c[8][2] = 1 / (u.moon_radius * u.moon_radius); c[8][3] = 1.1f; for (size_t k = 0; k < SFRAIN_LUCES; ++k) { if (k < u.lamps.size()) put(9 + int(k), u.lamps[k].at[0], u.lamps[k].at[1], u.lamps[k].at[2], 1 / (u.lamps[k].reach * u.lamps[k].reach)); else put(9 + int(k), 0, 0, 9e4f, 1); }
	put(13, u.lamp[0], u.lamp[1], u.lamp[2], d.H); put(14, 15, min(1.4f, 0.6f + 0.4f * u.splash), 1.60f * min(1.3f, u.splash), 0.85f * min(1.3f, u.splash)); put(15, 0.86f + 0.14f * gust, f.tick * 6.2831853f / 256, d.D, 0); pD3DDevice->SetVertexShaderConstantF(4, lp[0], 8); pD3DDevice->SetVertexShaderConstantF(12, lc[0], 8); pD3DDevice->SetVertexShaderConstantF(20, &c[0][0], 16); pD3DDevice->SetPixelShaderConstantF(1, c[0], 1);
	pD3DDevice->SetVertexDeclaration(sfRain.decl); pD3DDevice->SetStreamSource(0, sfRain.vb, 0, 32); pD3DDevice->SetIndices(sfRain.ib); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR);
}
static void SfRainPart(int part, int shader, float share, int pixel = -1) { auto& r = sfRain; const int n = min(r.count[part], int(r.count[part] * share)); if (n <= 0) return; pD3DDevice->SetVertexShader(r.vs[shader]); pD3DDevice->SetPixelShader(r.ps[pixel < 0 ? shader : pixel]); pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, r.from[part] * 4, 0, n * 4, 0, n * 2); }
// Lo de detras de los luchadores. Se llama al final de la malla, con su camara puesta y su profundidad en la tarjeta.
static void SfRainDraw(const Sf2hdStage3d& d, const sf2hd::stage3d_frame& f, float cx, float bright, const float lp[][4], const float lc[][4])
{
	auto const& u = d.rain; const bool high = f.lit && Sf2hdStage3dMirror(); SfRainSetup(d, f, cx, bright, lp, lc); pD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE); pD3DDevice->SetTexture(0, sfStage.tex[u.tex]); pD3DDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR); const DWORD zero = 0; pD3DDevice->SetSamplerState(0, D3DSAMP_MIPMAPLODBIAS, zero);
	const float strokes = u.amount * (high ? 1.0f : 0.5f) / 1.5f; if (f.lit) { const float burst = u.splash > 0 ? min(1.0f, u.amount) * (high ? 1.0f : 0.5f) : 0; SfRainPart(5, 2, burst); SfRainPart(6, 3, u.splash > 0 ? 1.0f : 0.0f); SfRainPart(7, 4, u.splash > 0 ? 1.0f : 0.0f); SfRainPart(3, 1, burst); SfRainPart(4, 1, burst); } SfRainPart(0, 0, strokes); SfRainPart(1, 0, strokes);
}
// Agua sobre los luchadores: hilos y brillo de arriba (un rectangulo por luchador) y salpicaduras en lo que mira al cielo. Va sobre el cuadro ya iluminado; sin aux (luz apagada) no sale.
static void SfRainBody(const Sf2hdStage3d& d, const sf2hd::stage3d_frame& f, IDirect3DTexture9* aux, float bright)
{
	auto const& u = d.rain; auto& r = sfRain; if (!aux || u.body <= 0) return; const float px = 2.0f / SF3D_VW, py = 2.0f / SF3D_VH, flash = SfRainFlash(u, f.time);
	pD3DDevice->SetVertexDeclaration(sfStage.quadDecl); pD3DDevice->SetVertexShader(sfStage.quadVs); pD3DDevice->SetPixelShader(r.ps[7]); const float hue[4] = { u.gloss[0] * bright, u.gloss[1] * bright, min(1.0f, u.gloss[2] * bright), 0 }; pD3DDevice->SetPixelShaderConstantF(3, hue, 1);
	for (int a = 0; a < 2; ++a) if (f.body[a][0] > 0) { const float *b = f.body[a], x0 = max(0.0f, b[3] - 2), y0 = max(0.0f, b[4] - 2), x1 = min(float(SF3D_VW), b[5] + 2), y1 = min(float(SF3D_VH), b[6] + 2); if (x0 >= x1 || y0 >= y1) continue; const float w[4] = { b[1], b[2], 2.0f + a, min(1.0f, u.wet) * u.body * (1 + 0.6f * flash) }; pD3DDevice->SetPixelShaderConstantF(2, w, 1);
		float q[16]; for (int k = 0; k < 4; ++k) { const float x = k & 1 ? x1 : x0, y = k & 2 ? y1 : y0; q[k * 4] = x * px - 1 - 0.5f * px; q[k * 4 + 1] = 1 - y * py + 0.5f * py; q[k * 4 + 2] = x / 2048; q[k * 4 + 3] = y / 1024; } pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16); }
	// salpicaduras: el mismo dibujo que las del piso, inclinado segun el contorno
	std::vector<SfRainPoint> v; for (int k = 0; k < f.ndrops && u.splash > 0; ++k) { auto const& e = f.drops[k]; const float t = 26 * (0.62f + 0.70f * e.r * e.r), n = sqrtf(1 + e.nx * e.nx), ux = e.nx / n, uy = 1 / n, cell = floorf(min(7.0f, e.age * 8)), row = floorf(fmodf(e.r * 37.7f, 1.0f) * 3.999f), side = fmodf(e.r * 91.3f, 1.0f) > 0.5f ? 1.0f : -1.0f; SfRainPoint p[4];
		for (int q = 0; q < 4; ++q) { const float i = q & 1 ? 1.0f : -1.0f, h = q & 2 ? 1.0f : 0.0f, up = (h - 0.10f) * t * 1.05f, x = e.x + uy * i * t + ux * up, y = e.y + 2 + ux * i * t - uy * up; p[q] = { { x * px - 1, 1 - y * py, (cell + 0.5f + side * i * 0.47f) / 8, (row + 0.97f - h * 0.94f) / 4, e.x, e.y, 2.1f * min(1.3f, u.splash) * u.body * (1 - 0.35f * e.age), 0 } }; } for (int q : { 0, 1, 2, 1, 3, 2 }) v.push_back(p[q]); }
	pD3DDevice->SetVertexDeclaration(r.decl); if (!v.empty()) { SfSunSampler(0, sfStage.tex[u.tex], true); pD3DDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR); pD3DDevice->SetVertexShader(r.vs[5]); pD3DDevice->SetPixelShader(r.ps[6]); pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, UINT(v.size() / 3), v.data(), 32); } pD3DDevice->SetStreamSource(0, r.vb, 0, 32);
}
// Los trazos cercanos: encima de los luchadores (casi no se notan sobre ellos) y debajo del marcador. aux = NULL: sin luz nada separa el marcador, asi que solo de la fila 48 hacia abajo.
static void SfRainFront(IDirect3DTexture9* to, IDirect3DTexture9* aux)
{
	const sf2hd::stage3d_frame* f = Sf2hdStage3dFrame(); SfStage3dGpu& g = sfStage; if (!to || !f || g.state != 3 || !g.def || f->config != &g.def->core || !SfRainNow(*f)) return; auto const& d = Sf2hdStage3dNow(*g.def, *f); const float share = d.rain.amount * (f->lit && Sf2hdStage3dMirror() ? 1.0f : 0.5f) / 1.5f; if (share <= 0) return; IDirect3DSurface9 *back = NULL, *old = NULL, *o = NULL; if (FAILED(to->GetSurfaceLevel(0, &o))) return;
	RECT rows = { 0, 0, SF3D_VW, SF3D_VH }; if (aux) rows = SfFilas(0); else rows.top = 192; pD3DDevice->BeginScene(); pD3DDevice->GetRenderTarget(0, &back); pD3DDevice->GetDepthStencilSurface(&old); g.saved->Capture(); pD3DDevice->SetDepthStencilSurface(NULL); pD3DDevice->SetRenderTarget(0, o); const D3DVIEWPORT9 vp = { 0, 0, SF3D_VW, SF3D_VH, 0.0f, 1.0f }; pD3DDevice->SetViewport(&vp); pD3DDevice->SetScissorRect(&rows);
	static const DWORD rs[][2] = { { D3DRS_ZENABLE, FALSE }, { D3DRS_CULLMODE, D3DCULL_NONE }, { D3DRS_FILLMODE, D3DFILL_SOLID }, { D3DRS_ALPHATESTENABLE, FALSE }, { D3DRS_STENCILENABLE, FALSE }, { D3DRS_FOGENABLE, FALSE }, { D3DRS_SRGBWRITEENABLE, FALSE }, { D3DRS_COLORWRITEENABLE, 7 }, { D3DRS_BLENDOP, D3DBLENDOP_ADD }, { D3DRS_SEPARATEALPHABLENDENABLE, FALSE }, { D3DRS_SCISSORTESTENABLE, TRUE } }; for (auto const& r : rs) pD3DDevice->SetRenderState(D3DRENDERSTATETYPE(r[0]), r[1]);
	const float cx = (f->cam - d.center) * 7 / 9, zn = 100, zf = d.zfar, a = zf / (zf - zn), vc[8] = { cx, d.D, d.HC, d.H + f->dy, d.D * 9 / 7 / 192, a, -zn * a, 0 }, half[4] = { -1.0f / SF3D_VW, 1.0f / SF3D_VH, 0, 0 }, mode[4] = { aux ? 1.0f : 0.0f, 0.55f, 0, 0 }; float lp[SF3D_LUCES][4] = {}, lc[SF3D_LUCES][4] = {}; SfStage3dLights(*f, cx, false, lp, lc);
	SfRainSetup(d, *f, cx, float(15 + 2 * f->level) / 45, lp, lc); pD3DDevice->SetVertexShaderConstantF(0, vc, 2); pD3DDevice->SetVertexShaderConstantF(3, half, 1); pD3DDevice->SetPixelShaderConstantF(0, mode, 1); SfSunSampler(1, aux, false); SfRainBody(d, *f, aux, float(15 + 2 * f->level) / 45); SfRainPart(2, 0, share, 5);
	pD3DDevice->SetTexture(1, NULL); pD3DDevice->SetStreamSource(0, NULL, 0, 0); pD3DDevice->SetIndices(NULL); pD3DDevice->SetRenderTarget(0, back); pD3DDevice->SetDepthStencilSurface(old); RELEASE(o) RELEASE(back) RELEASE(old) g.saved->Apply(); pD3DDevice->EndScene();
}
