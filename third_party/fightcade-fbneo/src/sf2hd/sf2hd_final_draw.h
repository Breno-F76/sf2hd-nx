// ---- SF2HD: PANTALLAS DE DERROTA Y DE CONTINUE, dibujo (v30, solo presentacion). Se incluye una sola vez, desde sf2hd_cine_draw.h, cuyos ayudantes
// comparte (lienzo de 1080 de alto y 1920 o 1440 de ancho). Arte en sf2hd/final y, para la cara sana, los bustos de sf2hd/versus. Si falta un archivo
// no se dibuja nada y queda la pantalla de siempre. Lo que se ve depende solo de lo que dice el juego en ese cuadro (sf2hd_final_get.h).
#include "sf2hd_final.h"
#include "sf2hd_final_datos.h"
enum { FI_LETRAS, FI_FONDO, FI_VENCIDO, FI_GANADOR, FI_FRASE, FI_SANO, FI_OFF, FI_ON, FI_N };
struct SfFinalSlot { int key; char file[64], mask[64]; volatile LONG state; unsigned char *px, *aux; int w, h, aw, ah; IDirect3DTexture9 *tex, *texAux; };		// state: 0 vacio, 1 pedido, 2 leido, 3 en la tarjeta, 4 falta
static struct { SfFinalSlot s[FI_N]; HANDLE th; std::string code, code2; volatile LONG shader; IDirect3DPixelShader9 *ps, *gris; IDirect3DTexture9 *estSys, *est, *cone; bool idle; } sfFi = {};
// Panel: cada punto del dibujo cae, por la perspectiva del marco, en una columna y una fila de focos; est guarda la luz de los 48 focos (uno por texel).
static const char SF_FINAL_PS[] =
"sampler2D off : register(s0); sampler2D on : register(s1); sampler2D est : register(s2); float4 h0 : register(c0); float4 h1 : register(c1); float4 h2 : register(c2); float4 media : register(c3);\n"
"float4 main(float2 uv : TEXCOORD0, float4 c : COLOR0) : COLOR0 {\n"
" float3 p = float3(uv, 1); float2 g = float2(dot(h0.xyz, p), dot(h1.xyz, p)) / dot(h2.xyz, p); float2 q = clamp(g, 0, float2(5, 7)); float2 f = frac(q);\n"
" float2 t = q - f + smoothstep(0.38, 0.62, f); float3 w = tex2D(est, (t + 0.5) / 8).rgb; w = lerp(w, media.rgb, saturate(length(g - q) * 0.9 - 0.45));\n"
" float4 a = tex2D(off, uv); float3 b = tex2D(on, uv).rgb; a.rgb *= a.rgb; float3 l = a.rgb + max(b * b * 1.35 - a.rgb, -0.02) * w; return float4(sqrt(saturate(l)) * c.rgb, a.a * c.a); }\n";
static const char SF_GRIS_PS[] = "sampler2D s : register(s0); float4 k : register(c0); float4 main(float2 uv : TEXCOORD0, float4 c : COLOR0) : COLOR0 { float4 a = tex2D(s, uv); return float4(lerp(a.rgb, dot(a.rgb, float3(0.3, 0.59, 0.11)), k.x) * c.rgb, a.a * c.a); }";		// GAME OVER: el vencido pierde el color
static void SfFinalBox(unsigned char* p, int w, int h, int r, int pass)		// desenfoque de caja de un canal
{
	std::vector<unsigned char> t(size_t(w) * h); const int n = 2 * r + 1;
	for (int k = 0; k < pass; ++k) {
		for (int y = 0; y < h; ++y) { const unsigned char* a = p + size_t(y) * w; unsigned char* b = &t[size_t(y) * w]; int s = 0; for (int i = -r; i <= r; ++i) s += a[max(0, min(w - 1, i))]; for (int x = 0; x < w; ++x) { b[x] = (unsigned char)((s + n / 2) / n); s += a[min(w - 1, x + r + 1)] - a[max(0, x - r)]; } }
		std::vector<int> s(w, 0); for (int i = -r; i <= r; ++i) { const unsigned char* a = &t[size_t(max(0, min(h - 1, i))) * w]; for (int x = 0; x < w; ++x) s[x] += a[x]; }
		for (int y = 0; y < h; ++y) { unsigned char* b = p + size_t(y) * w; const unsigned char *in = &t[size_t(min(h - 1, y + r + 1)) * w], *out = &t[size_t(max(0, y - r)) * w]; for (int x = 0; x < w; ++x) { b[x] = (unsigned char)((s[x] + n / 2) / n); s[x] += in[x] - out[x]; } } }
}
static void SfFinalFigura(SfFinalSlot& s, unsigned char* p, int w, int h)		// filo claro alrededor de la figura y, en pequeno, su silueta borrosa (sombra y halo)
{
	std::vector<unsigned char> e(size_t(w) * h), d(size_t(w) * h); for (int i = 0; i < w * h; ++i) d[i] = p[i * 4 + 3];
	SfFinalBox(&d[0], w, h, 3, 1); for (int i = 0; i < w * h; ++i) d[i] = (unsigned char)max(0, min(255, (d[i] - 108) * 12));		// el filo sigue la masa del dibujo, no cada pelo suelto
	for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) { int m = 0; for (int i = max(0, x - 2); i <= min(w - 1, x + 2); ++i) m = max(m, int(d[size_t(y) * w + i])); e[size_t(y) * w + x] = (unsigned char)m; }
	for (int x = 0; x < w; ++x) for (int y = 0; y < h; ++y) { int m = 0; for (int i = max(0, y - 2); i <= min(h - 1, y + 2); ++i) m = max(m, int(e[size_t(i) * w + x])); d[size_t(y) * w + x] = (unsigned char)m; }
	SfFinalBox(&d[0], w, h, 1, 2); static const int col[3] = { 255, 255, 218 };
	for (int i = 0; i < w * h; ++i) { unsigned char* q = p + i * 4; const int a = q[3]; if (a == 255 || !d[i]) continue; const int b = (255 - a) * d[i] * 85 / 25500, t = a + b; if (!t) continue; for (int k = 0; k < 3; ++k) q[k] = (unsigned char)((q[k] * a + col[k] * b) / t); q[3] = (unsigned char)t; }
	const int M = 8, aw = w / 8 + 2 * M, ah = h / 8 + 2 * M; s.aux = (unsigned char*)calloc(size_t(aw) * ah, 1); if (!s.aux) return; s.aw = aw; s.ah = ah;
	for (int y = 0; y < ah; ++y) for (int x = M; x < aw - M; ++x) { const int yy = min(y - M, h / 8 - 1); if (yy < 0) continue; int t = 0; for (int j = 0; j < 8; j += 2) for (int i = 0; i < 8; i += 2) t += p[(size_t(yy * 8 + j) * w + (x - M) * 8 + i) * 4 + 3]; s.aux[size_t(y) * aw + x] = (unsigned char)(t / 16); }
	SfFinalBox(s.aux, aw, ah, 2, 3);
}
static void SfFinalLejos(SfFinalSlot& s, const unsigned char* p, int w, int h)		// el fondo del Continue: el mismo escenario, muy desenfocado
{
	const int aw = w / 4, ah = h / 4; std::vector<unsigned char> c(size_t(aw) * ah); s.aux = (unsigned char*)malloc(size_t(aw) * ah * 4); if (!s.aux) return; s.aw = aw; s.ah = ah;
	for (int k = 0; k < 3; ++k) { for (int y = 0; y < ah; ++y) for (int x = 0; x < aw; ++x) { int t = 0; for (int j = 0; j < 4; ++j) for (int i = 0; i < 4; ++i) t += p[(size_t(y * 4 + j) * w + x * 4 + i) * 4 + k]; c[size_t(y) * aw + x] = (unsigned char)(t / 16); }
		SfFinalBox(&c[0], aw, ah, 1, 2); for (int i = 0; i < aw * ah; ++i) { s.aux[i * 4 + k] = c[i]; s.aux[i * 4 + 3] = 255; } }
}
// Cara sana: el busto de VERSUS esta cortado por la izquierda, asi que se encaja en el dibujo del vencido y lo que le falta (el hombro) lo pone este,
// con una costura suave. Devuelve el dibujo compuesto, del tamano del vencido.
static unsigned char* SfFinalSano(unsigned char* b, int bw, int bh, int& w, int& h, int los)
{
	int c = 0, mw = 0, mh = 0; unsigned char *p = stbi_load(sfFi.s[FI_VENCIDO].file, &w, &h, &c, 4), *m = stbi_load(sfFi.s[FI_VENCIDO].mask, &mw, &mh, &c, 3);
	if (!p || !m || mw != w || mh != h) { if (p) stbi_image_free(p); if (m) stbi_image_free(m); return NULL; }
	const float* n = kFinalSano[los]; 	const int W = max(w, int(ceilf(n[1] + n[0] * bw)));
	if (W > w) { unsigned char *q = (unsigned char*)malloc(size_t(W) * h * 4), *o = (unsigned char*)calloc(size_t(W) * h, 3); if (!q || !o) { free(q); free(o); stbi_image_free(p); stbi_image_free(m); return NULL; }		// el busto puede salirse por la derecha
		for (int y = 0; y < h; ++y) { memset(q + size_t(y) * W * 4, 0, W * 4); memcpy(q + size_t(y) * W * 4, p + size_t(y) * w * 4, w * 4); memcpy(o + size_t(y) * W * 3, m + size_t(y) * w * 3, w * 3); } stbi_image_free(p); stbi_image_free(m); p = q; m = o; w = W; }
	const float R = los == 7 ? 50.0f : 70.0f; const int under = los == 7 ? 60 : 0;		// en Dhalsim el hombro sigue por debajo de las pulseras
	for (int y = 0; y < h; ++y) { const float v = (y + .5f - n[2]) / n[0] - .5f; const int y0 = int(floorf(v)); const float fy = v - y0;
		for (int x = 0; x < w; ++x) { unsigned char* d = p + (size_t(y) * w + x) * 4; int am = m[(size_t(y) * w + x) * 3]; if (!los && x >= 270 && x < 385 && y >= 375 && y < 480) am = 0;		// en Ryu, la punta de cinta que se quedaria suelta
			const float u = (x + .5f - n[1]) / n[0] - .5f, q = CiSm(float(x), n[1] + 2, n[1] + 2 + R), k = under ? 1 - CiSm(float(x), n[1] + 2 + under, n[1] + 2 + under + R) : 1 - q; const int x0 = int(floorf(u)); const float fx = u - x0;
			float t[4] = { 0, 0, 0, 0 }; if (q > 0 && x0 >= -1 && x0 < bw && y0 >= -1 && y0 < bh) for (int j = 0; j < 2; ++j) for (int i = 0; i < 2; ++i) { const unsigned char* o = b + (size_t(max(0, min(bh - 1, y0 + j))) * bw + max(0, min(bw - 1, x0 + i))) * 4; const float g = (i ? fx : 1 - fx) * (j ? fy : 1 - fy); for (int z = 0; z < 4; ++z) t[z] += o[z] * g; }
			const float wh = t[3] / 255 * q, wv = min(1 - wh, am / 255.0f * k), a = wh + wv; if (a <= 0) { d[3] = 0; continue; }
			for (int z = 0; z < 3; ++z) d[z] = (unsigned char)((t[z] * wh + d[z] * wv) / a + .5f); d[3] = (unsigned char)(a * 255 + .5f); } }
	stbi_image_free(m); return p;
}
static unsigned __stdcall SfFinalThread(void*)
{
	for (int i = 0; i < FI_N; ++i) { SfFinalSlot& s = sfFi.s[i]; if (s.state != 1) continue;
		int w = 0, h = 0, c = 0; unsigned char* p = stbi_load(s.file, &w, &h, &c, 4); bool ok = p != NULL;
		if (ok && s.mask[0]) { int mw = 0, mh = 0; unsigned char* m = stbi_load(s.mask, &mw, &mh, &c, 3); ok = m && mw == w && mh == h; if (ok) for (int k = 0; k < w * h; ++k) p[k * 4 + 3] = m[k * 3]; if (m) stbi_image_free(m); }
		if (ok && i == FI_SANO) { unsigned char* b = p; p = SfFinalSano(b, w, h, w, h, (s.key - 101) / 2); stbi_image_free(b); ok = p != NULL; }
		if (!ok) { if (p) stbi_image_free(p); InterlockedExchange(&s.state, 4); continue; }
		if (i == FI_VENCIDO || i == FI_SANO) SfFinalFigura(s, p, w, h); else if (i == FI_FONDO) SfFinalLejos(s, p, w, h);
		s.px = p; s.w = w; s.h = h; InterlockedExchange(&s.state, 2); }
	if (!sfFi.shader) { std::string err; const bool ok = SfCompile(SF_FINAL_PS, "main", "ps_2_0", sfFi.code, err) && SfCompile(SF_GRIS_PS, "main", "ps_2_0", sfFi.code2, err); if (!ok) SfLitLog(("derrota y continue: " + err).c_str()); InterlockedExchange(&sfFi.shader, ok ? 1 : 2); }
	return 0;
}
static bool SfFinalBusy() { if (!sfFi.th) return false; if (WaitForSingleObject(sfFi.th, 0) == WAIT_TIMEOUT) return true; CloseHandle(sfFi.th); sfFi.th = NULL; return false; }
static void SfFinalDrop(SfFinalSlot& s) { RELEASE(s.tex) RELEASE(s.texAux) if (s.px) stbi_image_free(s.px); if (s.aux) free(s.aux); s.px = s.aux = NULL; s.state = 0; s.key = 0; }
static void SfFinalClear() { if (sfFi.th) { WaitForSingleObject(sfFi.th, INFINITE); CloseHandle(sfFi.th); sfFi.th = NULL; } for (int i = 0; i < FI_N; ++i) SfFinalDrop(sfFi.s[i]); sfFi.idle = true; }
static void SfFinalRelease() { SfFinalClear(); RELEASE(sfFi.ps) RELEASE(sfFi.gris) RELEASE(sfFi.est) RELEASE(sfFi.estSys) RELEASE(sfFi.cone) }
// Pide lo que hace falta. Un hilo lee del disco y prepara; aqui solo se sube a la tarjeta, un dibujo por cuadro mientras no urge. 1 = listo, 0 = aun no, -1 = falta algo.
static int SfFinalLoad(const Sf2hdFinal* g)
{
	const bool busy = SfFinalBusy(), now = g->scene != 0; bool ask = false, all = true; const int first = g->scene == 2 ? FI_SANO : FI_GANADOR, last = g->scene == 2 ? FI_ON : FI_FRASE;
	#define FI_KEY(i) ((i) == FI_FONDO ? 1 + g->stage : (i) == FI_VENCIDO || (i) == FI_SANO ? 101 + g->los * 2 + g->losAlt : (i) == FI_GANADOR ? 201 + g->win * 2 + g->winAlt : (i) == FI_FRASE ? 301 + g->win : 1)
	if (!busy) for (int i = 0; i < FI_N; ++i) { SfFinalSlot& s = sfFi.s[i]; if (i >= FI_SANO && !g->both) continue; const int key = FI_KEY(i); if (s.key == key) { ask |= s.state == 1; continue; }
		SfFinalDrop(s); s.key = key; s.mask[0] = 0; const char v = g->losAlt ? 'a' : 'n';
		switch (i) {
			case FI_LETRAS: strcpy(s.file, "sf2hd/final/letras.png"); break;
			case FI_FONDO: sprintf(s.file, "sf2hd/final/fondo-%02d.jpg", g->stage); break;
			case FI_VENCIDO: sprintf(s.file, "sf2hd/final/vencido-%02d-%c.jpg", g->los, v); sprintf(s.mask, "sf2hd/final/vencido-%02d-m.png", g->los); break;
			case FI_GANADOR: sprintf(s.file, "sf2hd/final/ganador-%02d-%c.jpg", g->win, g->winAlt ? 'a' : 'n'); sprintf(s.mask, "sf2hd/final/ganador-%02d-m.png", g->win); break;
			case FI_FRASE: sprintf(s.file, "sf2hd/final/frase-%02d.png", g->win); break;
			case FI_SANO: sprintf(s.file, "sf2hd/versus/busto-%02d-%c.jpg", g->los, v); sprintf(s.mask, "sf2hd/versus/busto-%02d-m.png", g->los); break;
			case FI_OFF: strcpy(s.file, "sf2hd/final/panel-off.jpg"); strcpy(s.mask, "sf2hd/final/panel-m.png"); break;
			default: strcpy(s.file, "sf2hd/final/panel-on.jpg"); }
		s.state = 1; ask = true; sfFi.idle = false; }
	if (ask && !busy) sfFi.th = (HANDLE)_beginthreadex(NULL, 0, SfFinalThread, NULL, 0, NULL);
	for (int i = 0; i < FI_N; ++i) { SfFinalSlot& s = sfFi.s[i]; const bool need = i < FI_GANADOR || (i >= first && i <= last); if (!need && !(g->both && i >= FI_SANO)) continue;
		if (s.state == 4) { if (need) return -1; continue; }
		if (s.state == 2) { s.tex = SfCineTexture(s.w, s.h, s.px, NULL); if (s.aux) s.texAux = SfCineTexture(s.aw, s.ah, i == FI_FONDO ? s.aux : NULL, i == FI_FONDO ? NULL : s.aux); stbi_image_free(s.px); s.px = NULL; if (s.aux) free(s.aux); s.aux = NULL; s.state = s.tex ? 3 : 4; if (!now || !need) return now && all && i > last ? 1 : 0; }
		if (need && (s.state != 3 || s.key != FI_KEY(i))) all = false; }
	#undef FI_KEY
	if (g->scene == 2) {
		if (sfFi.shader == 2) return -1; if (!sfFi.shader) all = false;
		if (all && !sfFi.ps && FAILED(pD3DDevice->CreatePixelShader((const DWORD*)sfFi.code.data(), &sfFi.ps))) { sfFi.ps = NULL; sfFi.shader = 2; return -1; }
		if (all && !sfFi.gris && FAILED(pD3DDevice->CreatePixelShader((const DWORD*)sfFi.code2.data(), &sfFi.gris))) { sfFi.gris = NULL; sfFi.shader = 2; return -1; }
		if (all && !sfFi.est && (FAILED(pD3DDevice->CreateTexture(8, 8, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &sfFi.estSys, NULL)) || FAILED(pD3DDevice->CreateTexture(8, 8, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &sfFi.est, NULL)))) { RELEASE(sfFi.estSys) RELEASE(sfFi.est) return -1; } }
	return all ? 1 : 0;
}
// degradado de alto a bajo con entrada y salida suaves
static void FiVelo(float y0, float a0, float y1, float a1, float r, float g, float b) { const int N = 10; for (int i = 0; i < N; ++i) { const float p = i / float(N), q = (i + 1) / float(N); CiRect(NULL, 0, y0 + (y1 - y0) * p, sfCi.W, y0 + (y1 - y0) * q, 0, 0, 0, 0, CiCol(a0 + (a1 - a0) * CiSm(p, 0, 1), r, g, b), CiCol(a0 + (a1 - a0) * CiSm(q, 0, 1), r, g, b)); } }
static void FiFondo(IDirect3DTexture9* tex, const SfFinalSlot& s, float z, float l) { SfCineSlot f = {}; f.tex = tex; f.w = s.w; f.h = s.h; CiCover(f, z, .5f, .5f, 0, 0, CiCol(1, l, l, l), 0, 0, 0); }
enum { FL_CONTINUE, FL_START, FL_COIN, FL_NOMBRE, FL_COMILLA = FL_NOMBRE + 12, FL_CIFRA, FL_OVER = FL_CIFRA + 10 };
static float FiLetra(int i, float x, float y, float h, float al, float a)		// letrero de la hoja a h de alto; al: 0 desde x, .5 centrado, 1 hasta x. Devuelve el ancho
{
	const float* r = kFinalLetra[i]; const float w = r[2] * h / r[3]; const D3DCOLOR c = CiCol(a, 1, 1, 1); x -= w * al;
	CiRect(sfFi.s[FI_LETRAS].tex, x, y, x + w, y + h, r[0] / kFinalHoja[0], r[1] / kFinalHoja[1], (r[0] + r[2]) / kFinalHoja[0], (r[1] + r[3]) / kFinalHoja[1], c, c); return w;
}
// figura grande: (cx, by) = centro del lienzo original y borde de abajo
static void FiFigura(int los, bool sano, float cx, float by, float e, bool flip, float a, float halo, float hr, float hg, float hb, float gris = 0)
{
	const SfFinalSlot& s = sfFi.s[sano ? FI_SANO : FI_VENCIDO]; const float *v = kFinalVencido[los], ax = v[2], ay = v[1];
	if (s.texAux && halo > 0) { const float w = s.aw * 8.0f, h = s.ah * 8.0f; CiSprite(s.texAux, w, h, ax + 64, ay + 64, cx + 10, by + 10, e, flip, CiCol(.6f * a, 0, 0, 0)); CiSprite(s.texAux, w, h, ax + 64, ay + 64, cx, by, e, flip, CiCol(halo * a, hr, hg, hb)); }
	if (gris > 0) { const float k[4] = { gris, 0, 0, 0 }; pD3DDevice->SetPixelShader(sfFi.gris); pD3DDevice->SetPixelShaderConstantF(0, k, 1); }
	const float l = 1 - gris * .28f; CiSprite(s.tex, float(s.w), float(s.h), ax, ay, cx, by, e, flip, CiCol(a, l, l, l)); if (gris > 0) pD3DDevice->SetPixelShader(NULL);
}
static void SfFinalFrase(const Sf2hdFinal* g)
{
	const float W = sfCi.W; const bool wide = W > 1500; SfFinalSlot* s = sfFi.s; const D3DCOLOR white = D3DCOLOR_ARGB(255, 255, 255, 255);
	FiFondo(s[FI_FONDO].tex, s[FI_FONDO], 1, 1);
	FiVelo(-1, .55f, 20, .55f, 8 / 255.f, 14 / 255.f, 40 / 255.f); FiVelo(20, .55f, 430, 0, 8 / 255.f, 14 / 255.f, 40 / 255.f); FiVelo(800, 0, 1080, .45f, 4 / 255.f, 6 / 255.f, 18 / 255.f);
	const float yn = wide ? 992.0f : 984.0f; float x;
	{ const float* v = kFinalGanador[g->win]; const float y = yn - 9, e = kFinalGanaE * v[4], w = v[3] * e * (7.0f / 9); x = max(wide ? 458.0f : 250.0f, v[2] * e * (7.0f / 9) + 24);		// de cuerpo entero y todos a la misma escala, como en la pelea: la que deja la mano mas alta (Vega) justo debajo de la frase; el pixel del juego es mas alto que ancho
		CiGlow(x, y - 10, w * .42f, 17, CiCol(.9f, 8 / 255.f, 6 / 255.f, 14 / 255.f)); const float ax = v[2], x0 = x - ax * e * (7.0f / 9), x1 = x + (v[0] - ax) * e * (7.0f / 9);
		CiRect(s[FI_GANADOR].tex, x0, y - v[1] * e, x1, y, 0, 0, 1, 1, white, white); }
	FiFigura(g->los, false, wide ? 1480.0f : 1062.0f, 1084, wide ? 1040 / 1024.0f : .90f, true, 1, .35f, 1, 214 / 255.f, 150 / 255.f); FiLetra(FL_NOMBRE + g->win, x, yn, wide ? 62.0f : 56.0f, .5f, 1);
	{		// la frase en una sola linea arriba del todo, con las comillas a su izquierda: 57 de alto las mayusculas y 90 lo que ocupan comillas y hueco. En 4:3, mas pequena y sin pasar del 94 % del ancho
		const float t = (s[FI_FRASE].w - kFinalFrasePad * 2 - 12) / kFinalFraseS + 90, k = wide ? min(1.0f, (W - 120) / t) : min(.84f, W * .94f / t), x = wide ? 60.0f : 43.0f, y = 30, q = .52f * k;
		FiLetra(FL_COMILLA, x - 24 * q, y - 6 * q, kFinalLetra[FL_COMILLA][3] * q, 0, 1); CiSprite(s[FI_FRASE].tex, float(s[FI_FRASE].w), float(s[FI_FRASE].h), kFinalFrasePad, kFinalFrasePad, x + 90 * k, y - 24.6f * k, k / kFinalFraseS, false, white); }
	FiLetra(FL_NOMBRE + g->los, W - 40, 975, wide ? 78.0f : 66.0f, 1, 1);
	if (g->digit >= 0) {		// partida de dos: el vencido todavia puede volver mientras se ve la frase
		const float h = wide ? 50.0f : 42.0f, x = W - 40 - h * 1.05f, y = 106; FiLetra(FL_CIFRA + g->digit, W - 40, y, h, 1, 1); FiLetra(g->coin ? FL_START : FL_COIN, x - FiLetra(FL_CONTINUE, x, y, h, 1, 1) - h * .5f, y + h * .22f, h * .62f, 1, 1); }
	CiShade(1 - g->light / 15.0f, 0, 0, 0);
}
static const char* const kFinalCifra[10] = {
	".####.##..####..####..####..####..####..##.####.", "..##...###..####....##....##....##..############", ".####.##..##....##...##...##...##...############", ".####.##..##....##..###.....##....####..##.####.",
	"...##...###..####.##.##.############...##....##.", "########....##....#####.....##....####..##.####.", ".####.##..####....#####.##..####..####..##.####.", "############....##...##....##...##....##....##..",
	".####.##..####..##.####.##..####..####..##.####.", ".####.##..####..####..##.#####....####..##.####." };
// Luz de cada foco, en formula cerrada: un filamento se calienta en 35 ms y se apaga en 130 ms, con un retraso propio de cada foco. t: desde que cambio la cifra.
static void SfFinalFocos(const Sf2hdFinal* g, float* v)
{
	const float t = (80 - g->count) / 60.0f, z = g->start / 60.0f; const bool last = !g->start && g->digit >= 1 && g->digit <= 3; int n = 0;
	for (int i = 0; i < 48; ++i) { const float late = CiRnd(i * 3 + 1) * .045f, u = t - late; const bool on = g->digit >= 0 && kFinalCifra[g->digit][i] == '#', was = g->digit >= 0 && g->digit < 9 && kFinalCifra[g->digit + 1][i] == '#';
		float a = on ? (was ? 1 : u > 0 ? 1 - expf(-u / .035f) : 0) : (was ? (u > 0 ? expf(-u / .13f) : 1) : 0);
		if (last && on && (++n == 3 || n == 8)) { const float q = float(n), f = sinf(t * (31 + q)) + sinf(t * (47 + q * .6f)); a *= 1 - .75f * CiSm(f, .75f, 1.05f); }		// en las ultimas cifras falla algun foco
		if (g->start) { const float w = z - late * 1.5f; a = max(a, w > 0 ? 1 - expf(-w / .035f) : 0); }
		if (g->over > 1) { const float w = (g->over - 1) / 60.0f - late * 4; if (w > 0) a *= expf(-w / .13f); }		// cuenta acabada: se apagan todos
		v[i] = min(1.0f, a * (.985f + .015f * sinf(t * (15 + CiRnd(i * 3 + 2) * 18) + CiRnd(i * 3 + 3) * 6.28f))); }
}
static void SfFinalPanel(const Sf2hdFinal* g, float x, float y, float e)		// (x, y): esquina de arriba a la izquierda
{
	float v[48], sum[3] = { 0, 0, 0 }; SfFinalFocos(g, v); const float hot = g->start || g->digit < 1 || g->digit > 3 ? 0 : (4 - g->digit) * .10f; D3DLOCKED_RECT lr;
	if (SUCCEEDED(sfFi.estSys->LockRect(0, &lr, NULL, 0))) { for (int r = 0; r < 8; ++r) for (int c = 0; c < 8; ++c) { const float a = v[r * 6 + min(c, 5)], q[3] = { powf(a, 1.25f), powf(a, 2.7f + 2 * hot) * (1 - hot * .7f), powf(a, 5 + 4 * hot) * (1 - hot) };		// al enfriarse queda la brasa roja
			if (c < 6) for (int k = 0; k < 3; ++k) sum[k] += q[k] / 48; ((DWORD*)((BYTE*)lr.pBits + r * lr.Pitch))[c] = CiCol(1, q[0], q[1], q[2]); }
		sfFi.estSys->UnlockRect(0); pD3DDevice->UpdateTexture(sfFi.estSys, sfFi.est); }
	const float w = float(sfFi.s[FI_OFF].w) * e, h = float(sfFi.s[FI_OFF].h) * e; float k[16]; for (int i = 0; i < 9; ++i) k[i / 3 * 4 + i % 3] = kFinalPanel[i]; k[3] = k[7] = k[11] = 0; for (int i = 0; i < 3; ++i) k[12 + i] = sum[i]; k[15] = 0;
	pD3DDevice->SetPixelShader(sfFi.ps); pD3DDevice->SetPixelShaderConstantF(0, k, 4);
	for (int i = 1; i < 3; ++i) { pD3DDevice->SetTexture(i, i == 1 ? sfFi.s[FI_ON].tex : sfFi.est); pD3DDevice->SetSamplerState(i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(i, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
		pD3DDevice->SetSamplerState(i, D3DSAMP_SRGBTEXTURE, FALSE); pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP); }
	const D3DCOLOR c = D3DCOLOR_ARGB(255, 255, 255, 255); CiRect(sfFi.s[FI_OFF].tex, x, y, x + w, y + h, 0, 0, 1, 1, c, c); pD3DDevice->SetPixelShader(NULL); pD3DDevice->SetTexture(1, NULL); pD3DDevice->SetTexture(2, NULL);
	CiBlend(true);		// resplandor de cada foco encendido y luz que dan todos juntos
	for (int i = 0; i < 48; ++i) if (v[i] > .02f) { const float* q = kFinalFoco[i]; const float a = powf(v[i], 2.0f); CiGlow(x + q[0] * w, y + q[1] * h, 46 * e, 46 * e, CiCol(.50f, a, a * .58f, a * .18f)); }
	CiGlow(x + w * .48f, y + h * .44f, w * .42f, h * .34f, CiCol(.30f, sum[0], sum[1] * .55f, sum[2] * .2f)); CiBlend(false);
}
static void SfFinalContinue(const Sf2hdFinal* g)
{
	const float W = sfCi.W; const bool wide = W > 1500; SfFinalSlot* s = sfFi.s;
	FiFondo(s[FI_FONDO].texAux ? s[FI_FONDO].texAux : s[FI_FONDO].tex, s[FI_FONDO], 1.05f, .30f); CiShade(90 / 255.f, 6 / 255.f, 12 / 255.f, 44 / 255.f);
	const float cx = wide ? 590.0f : 400.0f, fin = g->over > 1 ? CiSm(float(g->over), 2, 40) : 0, e = wide ? 940 / 1024.0f : .82f;
	if (!sfFi.cone) { static unsigned char q[64 * 64]; for (int y = 0; y < 64; ++y) for (int x = 0; x < 64; ++x) { const float X = (x + .5f) / 64 * 1300, Y = (y + .5f) / 64 * 1080, k = (Y + 60) / 1200, l = 520 - 440 * k, r = 820 + 400 * k; q[y * 64 + x] = (unsigned char)(CiSm(X, l - 80, l + 80) * CiSm(-X, -r - 80, -r + 80) * 255 + .5f); } sfFi.cone = SfCineTexture(64, 64, NULL, q); }
	if (sfFi.cone) { const D3DCOLOR c = CiCol(.36f - .22f * fin, 1, 226 / 255.f, 170 / 255.f); CiRect(sfFi.cone, cx - 650, 0, cx + 650, 1080, 0, 0, 1, 1, c, c); }		// foco sobre el vencido
	const float pe = wide ? .735f : .60f, pw = s[FI_OFF].w * pe, ph = s[FI_OFF].h * pe; SfFinalPanel(g, W - pw - (wide ? 24 : 4), 1080 - ph, pe);
	const float mix = g->start ? CiSm(float(g->start), 1, 12) : 0, out = g->start ? CiSm(float(g->start), 9, 18) : 0;		// Start: la cara herida pasa a la sana
	if (out < 1) FiFigura(g->los, false, cx, 1080, e, false, 1 - out, .35f * (1 - fin), 1, 214 / 255.f, 140 / 255.f, fin);
	if (mix > 0) FiFigura(g->los, true, cx, 1080, e, false, mix, .35f * out, 1, 214 / 255.f, 140 / 255.f);
	FiVelo(800, 0, 1080, .6f, 4 / 255.f, 6 / 255.f, 18 / 255.f);
	const float* c = kFinalLetra[FL_CONTINUE]; const float cw = wide ? 760.0f : 600.0f; const float ch = cw * c[3] / c[2], go = g->over > 1 ? CiSm(float(g->over), 8, 22) : 0;
	if (g->over < 10) FiLetra(FL_CONTINUE, wide ? 610.0f : 392.0f, wide ? 62.0f : 60.0f, ch, .5f, g->over > 1 ? 1 - CiSm(float(g->over), 2, 10) : 1); if (go > 0) FiLetra(FL_OVER, wide ? 610.0f : 392.0f, wide ? 62.0f : 60.0f, ch, .5f, go);
	FiLetra(FL_NOMBRE + g->los, 40, 975, wide ? 78.0f : 66.0f, 0, 1); if (!g->start && !g->over) FiLetra(g->coin ? FL_START : FL_COIN, wide ? 990.0f : 700.0f, wide ? 985.0f : 985.0f, wide ? 60.0f : 52.0f, .5f, 1);
	if (g->over > 132) CiShade(CiSm(float(g->over), 132, 150), 0, 0, 0);
	if (g->start && g->start < 24) { const float k = 1 - CiSm(float(g->start), 2, 24); CiBlend(true); CiShade(.34f * k, 1, .82f, .52f); CiBlend(false); }
	CiShade(1 - g->light / 15.0f, 0, 0, 0);
}
static void SfFinalDraw()
{
	const Sf2hdFinal* g = Sf2hdFinalGet(); if (!g) { if (!sfFi.idle && !SfFinalBusy()) SfFinalClear(); return; }
	const int ready = SfFinalLoad(g); if (!g->scene || ready < 0) return;		// sin arte: queda la pantalla de siempre
	if (!SfCineBegin(g->wide != 0)) return;
	if (!ready) CiShade(1, 0, 0, 0); else if (g->scene == 1) SfFinalFrase(g); else SfFinalContinue(g);
	sfCi.st->Apply();
}
