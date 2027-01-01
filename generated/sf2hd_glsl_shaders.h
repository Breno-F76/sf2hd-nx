// Auto-generated & OpenGL-validated GLSL 330 Core shaders from SF2HD v1.0.5 HLSL
#pragma once

struct SfGlslSamplerBind { const char* name; int unit; };

static const SfGlslSamplerBind kSfSamplers_fighters[] = {
    {"sFg", 0},
    {"sAux", 1},
    {"sBeh", 2},
    {"sRows", 3},
    {"sMap", 4},
    {"sAxis", 5},
    {"sMS", 6},
    {"sMF", 7},
    {"sL1S", 8},
    {"sL1F", 9},
    {"sL2S", 10},
    {"sL2F", 11},
    {"sL3S", 12},
    {"sL3F", 13},
    {"sIn0", 14},
    {"sIn1", 15},
    {nullptr, -1}
};

static const SfGlslSamplerBind kSfSamplers_guile[] = {
    {"sFg", 0},
    {"sAux", 1},
    {"sRows", 2},
    {"sSky", 3},
    {"sStrip", 4},
    {"sFloor", 5},
    {"sFloorN", 6},
    {"sPlane", 7},
    {"sPlaneND", 8},
    {"sPlaneG1", 9},
    {"sPlaneG2", 10},
    {"sFence", 11},
    {"sFenceN", 12},
    {"sSunVis", 13},
    {"sGlow", 14},
    {"sBlurIn", 15},
    {nullptr, -1}
};

static const SfGlslSamplerBind kSfSamplers_bison[] = {
    {"sFg", 0},
    {"sAux", 1},
    {"sRows", 2},
    {"sS2", 3},
    {"sBg1", 3},
    {"sRefl", 4},
    {"sScene", 5},
    {"sAxis", 6},
    {"sBl1", 7},
    {"sBl2", 8},
    {"sBl3", 9},
    {"sObj", 10},
    {"sObj1", 11},
    {"sObj2", 12},
    {"sObj3", 13},
    {"sBlurIn3", 13},
    {"sBg2", 14},
    {"sBlurIn2", 14},
    {"sBg3", 15},
    {"sBlurIn", 15},
    {nullptr, -1}
};

static const SfGlslSamplerBind kSfSamplers_fx[] = {
    {"sLit", 0},
    {"sAcc0", 1},
    {"sAcc1", 2},
    {"sRows", 3},
    {"sMap", 4},
    {nullptr, -1}
};

static const char* const kSfGlsl_fighters_main_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA (cY0.x > 0.0 && cY4.w < 1.5)      
#define AMAN (cY0.x != 0.0 && cY4.w < 1.5)      
#define KEN (cY0.x > 0.0 && cY4.w > 2.5)      
#define HON (cY0.x > 0.0 && cY4.w >= 1.5 && cY4.w < 2.5)      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 8; ++k) s += own_pt(floor(h + 0.5 + d * (k * an / 8.0)), mat);
	float r = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N * 2.0;  for (int q = 0; q < 8; ++q) { vec2 o = q < 4 ? vec2(q == 0 ? 4.0 : (q == 1 ? -4.0 : 0.0), q == 2 ? 4.0 : (q == 3 ? -4.0 : 0.0)) : vec2(q == 4 || q == 6 ? 3.0 : -3.0, q < 6 ? 3.0 : -3.0);
		vec4 a2 = T(sAux, h + o, FG_SZ); if (floor(a2.a * 255.0 + 0.5) == mat) dentro += 1.0; if (floor(a2.a * 255.0 + 0.5) == mat && a2.b >= 0.5 / 255.0) { vec3 n2 = vec3(a2.r * 2.0 - 1.0, a2.g * 2.0 - 1.0, 0); n2.z = sqrt(saturate(1.0 - n2.x * n2.x - n2.y * n2.y)); Nd += n2; } }
	Nd = normalize(Nd);
	g_soft = 1.0;  if (dentro < 11.5) g_soft = edge_soft(h, mat);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (cS0.x > 0.0) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { return C + (1.0 - saturate(C)) * (1.0 - exp(-l)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 if (cR0.x > 0.0 && abs(cR2.x - 0.777) < 0.001 && (HON || h.y >= cR0.y) && (mat == 6.0 || mat == 1.0) && fg.a > 0.0) dh_corrige(h, mat, fg, ax);      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 8; ++q) { vec4 a2 = T(sAux, h + vec2(0, -8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float r2 = sq(LZ(i).x - X) + sq(LZ(i).y - Y), wash = exp(-r2 / (2.0 * 420.0 * 420.0)) * wfar;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		vec2 g = gradf(h);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	if (cR0.x > 0.0 && h.y >= cR0.y && (mat == 6.0 || mat == 1.0 || mat == 0.0)) o = srgb(floor_reflect(h, lin(o), mat));      
	if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);
		if (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_fast_base_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA false      
#define AMAN false      
#define KEN false      
#define HON false      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return c * c; }
vec3 srgb(vec3 c) { return sqrt(max(c, vec3(0.0))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 4; ++k) s += own_pt(floor(h + 0.5 + d * (k * an * 0.25)), mat);
	float r = 1.0 - s * 0.25, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N;
	g_soft = 1.0;  g_soft = saturate(dentro * 0.25);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (false) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { vec3 la = max(l, vec3(0.0)); return C + (1.0 - saturate(C)) * (la / (vec3(1.0) + la)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = textureLod(sFg, (gl_FragCoord.xy * vec2(1.2, 1.2444444444)) / FG_SZ, 0.0), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 /* MEDIA: no dh_corrige */      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 2; ++q) { vec4 a2 = T(sAux, h + vec2(0, -16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float wash = wfar > 0.0 ? exp(-(sq(LZ(i).x - X) + sq(LZ(i).y - Y)) * 2.834467e-6) * wfar : 0.0;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		if (false) { vec2 g = vec2(0.0);      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	/* MEDIA: no planar floor_reflect */      
	if (false) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	/* MEDIA: no honda/amanecer */      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_fast_honda_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA false      
#define AMAN false      
#define KEN false      
#define HON true      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return c * c; }
vec3 srgb(vec3 c) { return sqrt(max(c, vec3(0.0))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 4; ++k) s += own_pt(floor(h + 0.5 + d * (k * an * 0.25)), mat);
	float r = 1.0 - s * 0.25, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N;
	g_soft = 1.0;  g_soft = saturate(dentro * 0.25);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (false) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { vec3 la = max(l, vec3(0.0)); return C + (1.0 - saturate(C)) * (la / (vec3(1.0) + la)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (pie > 0.001 && (s4 + s6 > 0.0 || mat == 1.0) && y > cStZ.x) {{      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float vaW = saturate(0.25 - cY1.w * y) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (1.0 - m4 * h_step(y, -1.0));
	float va = vaW > 0.005 ? um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a * 2.0), cY1.z) * exp(min(y, 0.0) * cY2.x) * vaW * (mat == 5.0 ? 0.25 : 1.0) : 0.0;
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + 0.52 * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = textureLod(sFg, (gl_FragCoord.xy * vec2(1.2, 1.2444444444)) / FG_SZ, 0.0), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 /* MEDIA: no dh_corrige */      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 2; ++q) { vec4 a2 = T(sAux, h + vec2(0, -16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float wash = wfar > 0.0 ? exp(-(sq(LZ(i).x - X) + sq(LZ(i).y - Y)) * 2.834467e-6) * wfar : 0.0;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		if (false) { vec2 g = vec2(0.0);      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	/* MEDIA: no planar floor_reflect */      
	if (false) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (mat != 9.0) { vec3 C = lin(o), l; honda(h, mat, fg.b - fg.r, vec3(0.0), saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_fast_blanka_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA true      
#define AMAN true      
#define KEN false      
#define HON false      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return c * c; }
vec3 srgb(vec3 c) { return sqrt(max(c, vec3(0.0))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 4; ++k) s += own_pt(floor(h + 0.5 + d * (k * an * 0.25)), mat);
	float r = 1.0 - s * 0.25, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N;
	g_soft = 1.0;  g_soft = saturate(dentro * 0.25);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (false) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { vec3 la = max(l, vec3(0.0)); return C + (1.0 - saturate(C)) * (la / (vec3(1.0) + la)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = textureLod(sFg, (gl_FragCoord.xy * vec2(1.2, 1.2444444444)) / FG_SZ, 0.0), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 /* MEDIA: no dh_corrige */      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 2; ++q) { vec4 a2 = T(sAux, h + vec2(0, -16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float wash = wfar > 0.0 ? exp(-(sq(LZ(i).x - X) + sq(LZ(i).y - Y)) * 2.834467e-6) * wfar : 0.0;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		if (false) { vec2 g = vec2(0.0);      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	/* MEDIA: no planar floor_reflect */      
	if (false) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (mat != 9.0) { vec3 C = lin(o), l; amanecer(h, mat, vec3(0.0), saturate(fc0), C, l); o = srgb(suma_luz(C, l)); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_fast_ken_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA false      
#define AMAN false      
#define KEN true      
#define HON false      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return c * c; }
vec3 srgb(vec3 c) { return sqrt(max(c, vec3(0.0))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 4; ++k) s += own_pt(floor(h + 0.5 + d * (k * an * 0.25)), mat);
	float r = 1.0 - s * 0.25, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N;
	g_soft = 1.0;  g_soft = saturate(dentro * 0.25);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (false) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { vec3 la = max(l, vec3(0.0)); return C + (1.0 - saturate(C)) * (la / (vec3(1.0) + la)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = textureLod(sFg, (gl_FragCoord.xy * vec2(1.2, 1.2444444444)) / FG_SZ, 0.0), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 /* MEDIA: no dh_corrige */      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 2; ++q) { vec4 a2 = T(sAux, h + vec2(0, -16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float wash = wfar > 0.0 ? exp(-(sq(LZ(i).x - X) + sq(LZ(i).y - Y)) * 2.834467e-6) * wfar : 0.0;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		if (false) { vec2 g = vec2(0.0);      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	/* MEDIA: no planar floor_reflect */      
	if (false) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	/* MEDIA: no honda/amanecer */      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_fast_sagat_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA false      
#define AMAN false      
#define KEN false      
#define HON false      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return c * c; }
vec3 srgb(vec3 c) { return sqrt(max(c, vec3(0.0))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 4; ++k) s += own_pt(floor(h + 0.5 + d * (k * an * 0.25)), mat);
	float r = 1.0 - s * 0.25, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N;
	g_soft = 1.0;  g_soft = saturate(dentro * 0.25);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (cS0.x > 0.0) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { vec3 la = max(l, vec3(0.0)); return C + (1.0 - saturate(C)) * (la / (vec3(1.0) + la)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = textureLod(sFg, (gl_FragCoord.xy * vec2(1.2, 1.2444444444)) / FG_SZ, 0.0), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 /* MEDIA: no dh_corrige */      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 2; ++q) { vec4 a2 = T(sAux, h + vec2(0, -16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 16.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float wash = wfar > 0.0 ? exp(-(sq(LZ(i).x - X) + sq(LZ(i).y - Y)) * 2.834467e-6) * wfar : 0.0;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		if (false) { vec2 g = vec2(0.0);      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	/* MEDIA: no planar floor_reflect */      
	if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	/* MEDIA: no honda/amanecer */      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_axis_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA (cY0.x > 0.0 && cY4.w < 1.5)      
#define AMAN (cY0.x != 0.0 && cY4.w < 1.5)      
#define KEN (cY0.x > 0.0 && cY4.w > 2.5)      
#define HON (cY0.x > 0.0 && cY4.w >= 1.5 && cY4.w < 2.5)      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 8; ++k) s += own_pt(floor(h + 0.5 + d * (k * an / 8.0)), mat);
	float r = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N * 2.0;  for (int q = 0; q < 8; ++q) { vec2 o = q < 4 ? vec2(q == 0 ? 4.0 : (q == 1 ? -4.0 : 0.0), q == 2 ? 4.0 : (q == 3 ? -4.0 : 0.0)) : vec2(q == 4 || q == 6 ? 3.0 : -3.0, q < 6 ? 3.0 : -3.0);
		vec4 a2 = T(sAux, h + o, FG_SZ); if (floor(a2.a * 255.0 + 0.5) == mat) dentro += 1.0; if (floor(a2.a * 255.0 + 0.5) == mat && a2.b >= 0.5 / 255.0) { vec3 n2 = vec3(a2.r * 2.0 - 1.0, a2.g * 2.0 - 1.0, 0); n2.z = sqrt(saturate(1.0 - n2.x * n2.x - n2.y * n2.y)); Nd += n2; } }
	Nd = normalize(Nd);
	g_soft = 1.0;  if (dentro < 11.5) g_soft = edge_soft(h, mat);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (cS0.x > 0.0) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { return C + (1.0 - saturate(C)) * (1.0 - exp(-l)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 if (cR0.x > 0.0 && abs(cR2.x - 0.777) < 0.001 && (HON || h.y >= cR0.y) && (mat == 6.0 || mat == 1.0) && fg.a > 0.0) dh_corrige(h, mat, fg, ax);      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 8; ++q) { vec4 a2 = T(sAux, h + vec2(0, -8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float r2 = sq(LZ(i).x - X) + sq(LZ(i).y - Y), wash = exp(-r2 / (2.0 * 420.0 * 420.0)) * wfar;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		vec2 g = gradf(h);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	if (cR0.x > 0.0 && h.y >= cR0.y && (mat == 6.0 || mat == 1.0 || mat == 0.0)) o = srgb(floor_reflect(h, lin(o), mat));      
	if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);
		if (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = axis_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_mirror_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;
layout(location = 1) out vec4 FragColor1;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA (cY0.x > 0.0 && cY4.w < 1.5)      
#define AMAN (cY0.x != 0.0 && cY4.w < 1.5)      
#define KEN (cY0.x > 0.0 && cY4.w > 2.5)      
#define HON (cY0.x > 0.0 && cY4.w >= 1.5 && cY4.w < 2.5)      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 8; ++k) s += own_pt(floor(h + 0.5 + d * (k * an / 8.0)), mat);
	float r = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N * 2.0;  for (int q = 0; q < 8; ++q) { vec2 o = q < 4 ? vec2(q == 0 ? 4.0 : (q == 1 ? -4.0 : 0.0), q == 2 ? 4.0 : (q == 3 ? -4.0 : 0.0)) : vec2(q == 4 || q == 6 ? 3.0 : -3.0, q < 6 ? 3.0 : -3.0);
		vec4 a2 = T(sAux, h + o, FG_SZ); if (floor(a2.a * 255.0 + 0.5) == mat) dentro += 1.0; if (floor(a2.a * 255.0 + 0.5) == mat && a2.b >= 0.5 / 255.0) { vec3 n2 = vec3(a2.r * 2.0 - 1.0, a2.g * 2.0 - 1.0, 0); n2.z = sqrt(saturate(1.0 - n2.x * n2.x - n2.y * n2.y)); Nd += n2; } }
	Nd = normalize(Nd);
	g_soft = 1.0;  if (dentro < 11.5) g_soft = edge_soft(h, mat);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (cS0.x > 0.0) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { return C + (1.0 - saturate(C)) * (1.0 - exp(-l)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 if (cR0.x > 0.0 && abs(cR2.x - 0.777) < 0.001 && (HON || h.y >= cR0.y) && (mat == 6.0 || mat == 1.0) && fg.a > 0.0) dh_corrige(h, mat, fg, ax);      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 8; ++q) { vec4 a2 = T(sAux, h + vec2(0, -8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float r2 = sq(LZ(i).x - X) + sq(LZ(i).y - Y), wash = exp(-r2 / (2.0 * 420.0 * 420.0)) * wfar;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		vec2 g = gradf(h);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	if (cR0.x > 0.0 && h.y >= cR0.y && (mat == 6.0 || mat == 1.0 || mat == 0.0)) o = srgb(floor_reflect(h, lin(o), mat));      
	if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);
		if (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    MOut _r = mirror_ps(_vpos);
    FragColor0 = _r.s;
    FragColor1 = _r.f;
}

)SFGLSL";

static const char* const kSfGlsl_fighters_rblur_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;
layout(location = 1) out vec4 FragColor1;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA (cY0.x > 0.0 && cY4.w < 1.5)      
#define AMAN (cY0.x != 0.0 && cY4.w < 1.5)      
#define KEN (cY0.x > 0.0 && cY4.w > 2.5)      
#define HON (cY0.x > 0.0 && cY4.w >= 1.5 && cY4.w < 2.5)      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 8; ++k) s += own_pt(floor(h + 0.5 + d * (k * an / 8.0)), mat);
	float r = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N * 2.0;  for (int q = 0; q < 8; ++q) { vec2 o = q < 4 ? vec2(q == 0 ? 4.0 : (q == 1 ? -4.0 : 0.0), q == 2 ? 4.0 : (q == 3 ? -4.0 : 0.0)) : vec2(q == 4 || q == 6 ? 3.0 : -3.0, q < 6 ? 3.0 : -3.0);
		vec4 a2 = T(sAux, h + o, FG_SZ); if (floor(a2.a * 255.0 + 0.5) == mat) dentro += 1.0; if (floor(a2.a * 255.0 + 0.5) == mat && a2.b >= 0.5 / 255.0) { vec3 n2 = vec3(a2.r * 2.0 - 1.0, a2.g * 2.0 - 1.0, 0); n2.z = sqrt(saturate(1.0 - n2.x * n2.x - n2.y * n2.y)); Nd += n2; } }
	Nd = normalize(Nd);
	g_soft = 1.0;  if (dentro < 11.5) g_soft = edge_soft(h, mat);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (cS0.x > 0.0) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { return C + (1.0 - saturate(C)) * (1.0 - exp(-l)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 if (cR0.x > 0.0 && abs(cR2.x - 0.777) < 0.001 && (HON || h.y >= cR0.y) && (mat == 6.0 || mat == 1.0) && fg.a > 0.0) dh_corrige(h, mat, fg, ax);      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 8; ++q) { vec4 a2 = T(sAux, h + vec2(0, -8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float r2 = sq(LZ(i).x - X) + sq(LZ(i).y - Y), wash = exp(-r2 / (2.0 * 420.0 * 420.0)) * wfar;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		vec2 g = gradf(h);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	if (cR0.x > 0.0 && h.y >= cR0.y && (mat == 6.0 || mat == 1.0 || mat == 0.0)) o = srgb(floor_reflect(h, lin(o), mat));      
	if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);
		if (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    MOut _r = rblur_ps(_vpos);
    FragColor0 = _r.s;
    FragColor1 = _r.f;
}

)SFGLSL";

static const char* const kSfGlsl_fighters_sol_src_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA (cY0.x > 0.0 && cY4.w < 1.5)      
#define AMAN (cY0.x != 0.0 && cY4.w < 1.5)      
#define KEN (cY0.x > 0.0 && cY4.w > 2.5)      
#define HON (cY0.x > 0.0 && cY4.w >= 1.5 && cY4.w < 2.5)      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 8; ++k) s += own_pt(floor(h + 0.5 + d * (k * an / 8.0)), mat);
	float r = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N * 2.0;  for (int q = 0; q < 8; ++q) { vec2 o = q < 4 ? vec2(q == 0 ? 4.0 : (q == 1 ? -4.0 : 0.0), q == 2 ? 4.0 : (q == 3 ? -4.0 : 0.0)) : vec2(q == 4 || q == 6 ? 3.0 : -3.0, q < 6 ? 3.0 : -3.0);
		vec4 a2 = T(sAux, h + o, FG_SZ); if (floor(a2.a * 255.0 + 0.5) == mat) dentro += 1.0; if (floor(a2.a * 255.0 + 0.5) == mat && a2.b >= 0.5 / 255.0) { vec3 n2 = vec3(a2.r * 2.0 - 1.0, a2.g * 2.0 - 1.0, 0); n2.z = sqrt(saturate(1.0 - n2.x * n2.x - n2.y * n2.y)); Nd += n2; } }
	Nd = normalize(Nd);
	g_soft = 1.0;  if (dentro < 11.5) g_soft = edge_soft(h, mat);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (cS0.x > 0.0) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { return C + (1.0 - saturate(C)) * (1.0 - exp(-l)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 if (cR0.x > 0.0 && abs(cR2.x - 0.777) < 0.001 && (HON || h.y >= cR0.y) && (mat == 6.0 || mat == 1.0) && fg.a > 0.0) dh_corrige(h, mat, fg, ax);      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 8; ++q) { vec4 a2 = T(sAux, h + vec2(0, -8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float r2 = sq(LZ(i).x - X) + sq(LZ(i).y - Y), wash = exp(-r2 / (2.0 * 420.0 * 420.0)) * wfar;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		vec2 g = gradf(h);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	if (cR0.x > 0.0 && h.y >= cR0.y && (mat == 6.0 || mat == 1.0 || mat == 0.0)) o = srgb(floor_reflect(h, lin(o), mat));      
	if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);
		if (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = sol_src_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_sol_rays_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA (cY0.x > 0.0 && cY4.w < 1.5)      
#define AMAN (cY0.x != 0.0 && cY4.w < 1.5)      
#define KEN (cY0.x > 0.0 && cY4.w > 2.5)      
#define HON (cY0.x > 0.0 && cY4.w >= 1.5 && cY4.w < 2.5)      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 8; ++k) s += own_pt(floor(h + 0.5 + d * (k * an / 8.0)), mat);
	float r = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N * 2.0;  for (int q = 0; q < 8; ++q) { vec2 o = q < 4 ? vec2(q == 0 ? 4.0 : (q == 1 ? -4.0 : 0.0), q == 2 ? 4.0 : (q == 3 ? -4.0 : 0.0)) : vec2(q == 4 || q == 6 ? 3.0 : -3.0, q < 6 ? 3.0 : -3.0);
		vec4 a2 = T(sAux, h + o, FG_SZ); if (floor(a2.a * 255.0 + 0.5) == mat) dentro += 1.0; if (floor(a2.a * 255.0 + 0.5) == mat && a2.b >= 0.5 / 255.0) { vec3 n2 = vec3(a2.r * 2.0 - 1.0, a2.g * 2.0 - 1.0, 0); n2.z = sqrt(saturate(1.0 - n2.x * n2.x - n2.y * n2.y)); Nd += n2; } }
	Nd = normalize(Nd);
	g_soft = 1.0;  if (dentro < 11.5) g_soft = edge_soft(h, mat);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (cS0.x > 0.0) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { return C + (1.0 - saturate(C)) * (1.0 - exp(-l)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 if (cR0.x > 0.0 && abs(cR2.x - 0.777) < 0.001 && (HON || h.y >= cR0.y) && (mat == 6.0 || mat == 1.0) && fg.a > 0.0) dh_corrige(h, mat, fg, ax);      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 8; ++q) { vec4 a2 = T(sAux, h + vec2(0, -8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float r2 = sq(LZ(i).x - X) + sq(LZ(i).y - Y), wash = exp(-r2 / (2.0 * 420.0 * 420.0)) * wfar;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		vec2 g = gradf(h);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	if (cR0.x > 0.0 && h.y >= cR0.y && (mat == 6.0 || mat == 1.0 || mat == 0.0)) o = srgb(floor_reflect(h, lin(o), mat));      
	if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);
		if (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = sol_rays_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fighters_sol_vis_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sBeh;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform sampler2D sAxis;
uniform sampler2D sMS;
uniform sampler2D sMF;
uniform sampler2D sL1S;
uniform sampler2D sL1F;
uniform sampler2D sL2S;
uniform sampler2D sL2F;
uniform sampler2D sL3S;
uniform sampler2D sL3F;
uniform sampler2D sIn0;
uniform sampler2D sIn1;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cMain uC[2]
#define cMainC uC[3]
#define cRimC uC[4]
#define cStZ uC[5]
#define cFloor uC[6]
#define cStD uC[7]
#define cMisc uC[8]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
#define cZ0 uC[46]
#define cZ1 uC[47]
#define cZ2 uC[48]
#define cZ3 uC[49]
#define cZ4 uC[50]
#define cZ5 uC[51]
#define cZ6 uC[52]
#define cZ7 uC[53]
#define cB0 uC[54]
#define cB1 uC[55]
#define cR0 uC[56]
#define cR1 uC[57]
#define cR2 uC[58]
#define cR3 uC[59]
#define cR4 uC[60]
#define cR5 uC[61]
#define cR6 uC[62]
#define cR7 uC[63]
#define cS0 uC[64]
#define cS1 uC[65]
#define cS2 uC[66]
#define cY0 uC[86]
#define cY1 uC[87]
#define cY2 uC[88]
#define cY3 uC[89]
#define cY4 uC[90]
layout(location = 0) out vec4 FragColor0;













   
   
   
   
   
   
   
   
  
 
 
    

   
   
   
   
   
   
   
   
   
   
  
  
  

  







  
  
  
  
  
  
  
  
  
  

  
  


  
  
  
  
  
#define sRay sIn0                 
#define sSunMap sL1S       
#define sRays   sL1F       
#define sSunVis sL2S       
#define sAng    sL2F       
#define sSunSrc sL3S       

#define BLA (cY0.x > 0.0 && cY4.w < 1.5)      
#define AMAN (cY0.x != 0.0 && cY4.w < 1.5)      
#define KEN (cY0.x > 0.0 && cY4.w > 2.5)      
#define HON (cY0.x > 0.0 && cY4.w >= 1.5 && cY4.w < 2.5)      
const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); return abs(a.a * 255.0 - mat) < 0.5 ? 1.0 : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	vec4 m = vec4(T(sAux, b, FG_SZ).a, T(sAux, b + vec2(1, 0), FG_SZ).a, T(sAux, b + vec2(0, 1), FG_SZ).a, T(sAux, b + vec2(1, 1), FG_SZ).a);
	m = h_step(abs(m * 255.0 - 2.5), 0.75); m.xy = h_mix(m.xz, m.yw, t.x); return h_mix(m.x, m.y, t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) { float nu = h_dot(N, cTopU.xyz); return cTopA.rgb * saturate(nu); }
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y; }      
vec3 steady(vec3 N) { return cAmb.rgb + top_light(N, cAmb.rgb) + cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25); }
vec3 reb_dir(float lado) { return normalize(vec3(lado, cZ4.w, cZ2.w) + vec3(0, 0, 1e-4)); }
vec3 steady_zone(vec3 N, float s, float lado) {
	vec3 amb = cAmb.rgb * h_mix(vec3(1, 1, 1), cZ1.rgb, s);
	vec3 top = top_light(N, cAmb.rgb) * (1.0 - cZ1.w * s) * h_mix(vec3(1, 1, 1), cZ2.rgb, s);
	vec3 sun = (1.0 - cZ0.z * s) * cMain.w * cMainC.rgb * saturate((h_dot(N, cMain.xyz) + 0.25) / 1.25);
	vec3 sky = s * cZ5.w * cZ6.rgb * saturate((h_dot(N, cZ5.xyz) + cZ6.w) / (1.0 + cZ6.w));
	vec3 reb = s * cZ3.z * cZ4.rgb * saturate((h_dot(N, reb_dir(lado)) + 0.25) / 1.25);
	return amb + top + sun + sky + reb; }
vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }

float stz(int i) { return i == 0 ? cStZ.x : (i == 1 ? cStZ.y : (i == 2 ? cStZ.z : (i == 3 ? cStZ.w : cFloor.x))); }
float std_(int i) { return i == 0 ? cStD.x : (i == 1 ? cStD.y : (i == 2 ? cStD.z : (i == 3 ? cStD.w : cMisc.x))); }
bool own_mat(float m) { return m == 2.0 || m == 3.0 || m == 5.0 || m == 8.0; }







const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500;
vec3 sol_ancho(vec2 h, float mat, vec3 N, vec3 L, float an) { vec2 d = normalize(vec2(L.x, -L.y)); float s = 0;      
	 for (int k = 1; k <= 8; ++k) s += own_pt(floor(h + 0.5 + d * (k * an / 8.0)), mat);
	float r = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); return vec3(r * r * (3.0 - 2.0 * r) * (0.55 + 0.45 * t), r, t); }

vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 shade_fighter(vec2 h, vec4 fg, vec4 ax, float mat) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); float dentro = h_dot(cz, 1.0);      
	float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	int nl = int(cA.x); int ns = int(cMisc.y);
	vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	float Z = (ax.b - 0.5) * 70.0;
	
	
	
	vec3 Nd = N * 2.0;  for (int q = 0; q < 8; ++q) { vec2 o = q < 4 ? vec2(q == 0 ? 4.0 : (q == 1 ? -4.0 : 0.0), q == 2 ? 4.0 : (q == 3 ? -4.0 : 0.0)) : vec2(q == 4 || q == 6 ? 3.0 : -3.0, q < 6 ? 3.0 : -3.0);
		vec4 a2 = T(sAux, h + o, FG_SZ); if (floor(a2.a * 255.0 + 0.5) == mat) dentro += 1.0; if (floor(a2.a * 255.0 + 0.5) == mat && a2.b >= 0.5 / 255.0) { vec3 n2 = vec3(a2.r * 2.0 - 1.0, a2.g * 2.0 - 1.0, 0); n2.z = sqrt(saturate(1.0 - n2.x * n2.x - n2.y * n2.y)); Nd += n2; } }
	Nd = normalize(Nd);
	g_soft = 1.0;  if (dentro < 11.5) g_soft = edge_soft(h, mat);      
	float zs = mat == 2.0 ? cZ0.x : cZ0.y; float zl = mat == 2.0 ? cZ3.x : cZ3.y;      
	vec3 E, spec;
	if (cS0.x > 0.0) {      
		float fx = mat == 2.0 ? cS2.x : cS2.y; float ddx = h_clamp((cS0.y - fx) / 480.0, -1.0, 1.0); ddx = (ddx < 0.0 ? -1.0 : 1.0) * max(abs(ddx), 0.35);
		vec3 Ls = normalize(vec3(ddx, 0.08, -0.45));
		float vf = 0.35 + 0.65 * max(textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r, 0.25); float k = cMain.w * vf;
		float rs = rim_side(h, mat, N, Ls, 2.4);
		E = cAmb.rgb + top_light(Nd, cAmb.rgb) + (0.12 * saturate(h_dot(N, Ls)) + cMainC.w * rs) * k * cMainC.rgb;      
		spec = rs * k * 0.30 * cMainC.rgb;
	} else {
	E = steady_zone(Nd, zs, zl) / max(steady(vec3(0, 0, 1)), 0.05);      
	float r = rim_side(h, mat, N, cMain.xyz, 3.2) * cMainC.w * (1.0 - cZ0.w * zs);
	E += r * 2.0 * cRimC.rgb; spec = r * 0.5 * cRimC.rgb; }
	if (!AMAN) E = top_fill(E, Nd); E *= 1.0 + vec3(cA.w, cAmb.w, cRimC.w);      
	float rb = rim_side(h, mat, N, reb_dir(zl), 3.2) * cZ3.w * zs; E += rb * cZ4.rgb; spec += rb * 0.25 * cZ4.rgb;
	 if (AMAN || zs > 0.0) { vec3 m = sol_ancho(h, mat, N, AMAN ? cMain.xyz : reb_dir(zl), AMAN ? cZ7.w : FILO_W); vec2 e;      
		if (AMAN) e = m.x * (1.35 - 0.35 * zs) * vec2(1.2, 0.05); else e = (m.x * m.y * vec2(FILO_E * 1.65, FILO_S * 0.6) + (0.01 + 0.021 * m.z) * vec2(1, 2 * cZ0.z)) * zs;
		vec3 c7 = cZ7.rgb + (cZ7.r > 0.0 && !AMAN ? 0.2 : 0.0); E += e.x * c7; spec += e.y * c7; }
	vec3 Ep = vec3(0.0);      
	 for (int i = 0; i < nl; ++i) {
		bool st = i < ns;
		vec4 lc4 = LC(i);      
		float self = (!st && lc4.w < -0.5 && abs(-lc4.w - 1.0 - (mat - 2.0)) < 0.5) ? 0.0 : 1.0;
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (st ? stz(i) : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float DM = st ? lc4.w : 760.0; float Rr = st ? DM / 4.5 : 170.0;
		float att = 1.0 / (1.0 + sq(d / Rr)) * sq(saturate(1.0 - sq(d / DM)));
		float k = att * LZ(i).z * self;
		vec3 dif = saturate((h_dot(Nd, Lv) + 0.25) / 1.25) * k * (st ? std_(i) : 1.0) * LC(i).rgb; if (st) E += dif; else Ep += dif;
		if (st && LZ(i).w > 0) { float rr = rim_side(h, mat, N, Lv, 3.2) * LZ(i).w; E += rr * k * LC(i).rgb; spec += rr * k * 0.55 * LC(i).rgb; }
	}
	
	
	{ float Lp = h_dot(Ep, vec3(0.2126, 0.7152, 0.0722)); if (Lp > 1e-4) { float Lc = Lp / (1.0 + Lp / 1.2); Ep = h_mix(Ep, vec3(Lp), 0.30) * (Lc / Lp); } }
	return tonemap_hue(alb * (E + Ep) + spec);
}


float matat(vec2 h) { return floor(T(sAux, h, FG_SZ).a * 255.0 + 0.5); }



 float dhF = 0.0, dhX = 0.0;  vec3 dhC = vec3(0.0);
float dh_dx(vec2 h) { float r = floor(h.y / 4.0); vec4 a = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0)); if (a.z < 0.5) return 0.0;
	float q = min(r + 216.0 - a.y, 223.0), k = 0.009613; vec4 b = textureLod(sRows, vec2((q + 0.5) / 256.0, 0.5), float(0));      
	float d = b.x - 235.0; if (abs(b.y - 216.0) > 0.5) d = (d + 0.5) / (1.0 + k * (b.y - 216.0));
	float f = a.y + (h.y - 4.0 * r + 0.5) / 4.0, K = 1.0 + k * (f - 216.5);
	if (HON) { if (a.y < 48.0) K = 0.9245 - 0.0096031 * (f - 16.0); else if (a.y >= 136.0 && a.y < 155.0) K = 0.6172 + 0.0072947 * (f - 136.0); else if (a.y < 176.0) return 0.0; }
	return d == 0.0 ? 0.0 : 4.0 * (235.0 + d * K - a.x); }
vec4 dh_beh(vec2 q) { vec4 b = T(sBeh, q, FG_SZ); if (HON && h_dot(b.rgb, 1.0) < 0.02) b.a = 0.0; return b; }
vec4 dh_en(vec2 q) { float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); vec4 b = dh_beh(q);      
	return (b.a > 0.0 && (m == 6.0 || m == 1.0)) ? vec4(b.rgb, 1) : ((m == 6.0 || (HON && m == 1.0)) ? vec4(T(sFg, q, FG_SZ).rgb, 1) : vec4(0, 0, 0, 0)); }
void dh_corrige(vec2 h, float mat, inout vec4 fg, inout vec4 ax) {
	float s = 1.0, dx = dh_dx(h);
	if (mat == 1.0) {  for (int i = 1; i <= 14; ++i) { float m = floor(T(sAux, h - vec2(0, 4.0 * i), FG_SZ).a * 255.0 + 0.5); if (m >= 4.0 && m != 5.0) { s = m == 6.0 ? 1.0 : 0.0; break; } } }      
	float x = h_clamp(h.x + dx, 0.0, 1534.0), x0 = floor(x), t = x - x0; vec2 p0 = vec2(x0, h.y), p1 = vec2(x0 + 1.0, h.y); vec4 a = dh_en(p0) * (1.0 - t) + dh_en(p1) * t;
	if (dx == 0.0 || s == 0.0 || a.a < 0.01) return;
	dhF = 1.0; dhX = dx; dhC = a.rgb / a.a;
	vec4 bh = dh_beh(h); fg.rgb = dhC * (bh.a > 0.0 ? saturate(h_dot(fg.rgb, 1.0) / max(h_dot(bh.rgb, 1.0), 0.004)) : 1.0);      
	if (mat == 6.0) { vec4 a2 = T(sAux, p0, FG_SZ), a3 = T(sAux, p1, FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, t); } }
 float nv = 0.0;
vec3 NVI(vec3 c) { return c * 0.8941176 + 0.1058824; }
vec3 stage_lin(vec2 h) { vec4 b = T(sBeh, h, FG_SZ); return lin(b.a > 0.0 ? b.rgb : T(sFg, h, FG_SZ).rgb); }
vec3 rmask(vec2 h) {      
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec3(0.0);
	float u = h.x + 4.0 * ri.x + dhX; if (cR0.z > 0.0 && u >= cR0.z) u -= cR0.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cR4.x || v < 0.0 || v >= cR4.y) return vec3(0.0);
	return textureLod(sMap, vec2((u + 0.5) / cR4.x, (v + 0.5) / cR4.y), float(0)).rgb;
}
vec3 realce(vec3 R, float lift, float bright) { float l = h_dot(R, vec3(0.2126, 0.7152, 0.0722)); return R * (lift + bright * h_clamp((l - 0.15) / 0.5, 0.0, 1.2)); }

vec4 axis_ps(vec2 vpos) {
	float x = floor(vpos.x); float A = 4096.0;
	 for (int i = 0; i < 255; ++i) { float y = cR0.y + i; if (y >= 896.0) break;
		float m = matat(vec2(x, y)); if (m != 4.0 && m != 7.0) { A = y; break; } }      
	return vec4(A, 0, 0, 1);
}

struct MOut { vec4 s; vec4 f; };
MOut mirror_ps(vec2 vpos) {
	vec2 h = floor(vpos); MOut o; o.s = vec4(0.0); o.f = vec4(0.0);
	if (h.y < cR0.y) return o;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	if (h.y > A) { float sy = 2.0 * A - h.y; if (sy >= 0.0) o.s = vec4(stage_lin(vec2(h.x, sy)), 1.0); }
	vec4 acc = vec4(0.0);
	 for (int a = 0; a < 2; ++a) {
		vec4 R = a == 0 ? cR5 : cR6; float M = R.x;
		if (R.w > 0.0 && h.y > M) { float sy = floor(2.0 * M - h.y + 0.5);
			if (sy >= 0.0) { vec2 q = vec2(h.x, sy); vec4 ax = T(sAux, q, FG_SZ); float m = floor(ax.a * 255.0 + 0.5);
				if (m == 2.0 + a) { vec4 fg = T(sFg, q, FG_SZ); float e = exp(-(h.y - M) / cR3.x);
					vec3 c = (ax.b >= 0.5 / 255.0) ? shade_fighter(q, fg, ax, m) : lin(fg.rgb);
					acc = vec4(c * e, e) + acc * (1.0 - e); } } }
	}
	{ float G = cR7.x; if (h.y > G) { float sy = floor(2.0 * G - h.y + 0.5);      
		if (sy >= 0.0) { vec2 q = vec2(h.x, sy); if (matat(q) == 5.0) { float e = exp(-(h.y - G) / cR3.x);
			acc = vec4(lin(T(sFg, q, FG_SZ).rgb) * e, e) + acc * (1.0 - e); } } } }
	o.f = acc;
	return o;
}

MOut rblur_ps(vec2 vpos) {
	float q4 = cB0.w > 50.0 ? 1.0 : 0.0; vec2 P = (floor(vpos) + 0.5) * (2.0 + 2.0 * q4); vec2 dir = cB0.xy; float st = cB0.z; int N = int(cB0.w - 100.0 * q4); float sg = max(cB1.x, 1e-3), sc = cB1.y;
	vec2 lim = vec2(1536.0, 896.0) * sc - 0.5;
	vec4 a = vec4(0.0), b = vec4(0.0); float ws = 0;
	 for (int k = -N; k <= N; ++k) { float of = k * st; float w = exp(-0.5 * sq(of / sg)); vec2 q = h_clamp((P + dir * of) * sc, 0.5, lim);
		vec4 uv = vec4(q / cB1.zw, 0, 0); a += textureLod(sIn0, (uv).xy, float((uv).w)) * w; b += textureLod(sIn1, (uv).xy, float((uv).w)) * w; ws += w; }
	MOut o; o.s = a / ws; o.f = b / ws; return o;
}

vec4 lev0(sampler2D s, vec2 h) { vec2 c = h + 0.5; vec4 u = textureLod(s, (c / FG_SZ), float(0)) * 0.5;      
	u += textureLod(s, ((c + vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; u += textureLod(s, ((c - vec2(0, 1.3)) / FG_SZ), float(0)) * 0.25; return u; }
vec4 levh(sampler2D s, vec2 h) { return textureLod(s, ((h + 0.5) * 0.5 / vec2(1024, 512)), float(0)); }
vec4 levq(sampler2D s, vec2 h) { return textureLod(s, (min((h + 0.5) * 0.25, vec2(383.5, 223.5)) / vec2(1024, 512)), float(0)); }
vec3 nor(vec4 v) { return v.rgb / max(v.a, 1e-4); }
vec4 mixS(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) { vec4 L0 = lev0(sMS, h); c = vec4(h_mix(nor(L0), nor(levh(sL1S, h)), t), L0.a); }
	else {  if (t < 2.0) c.rgb = h_mix(nor(levh(sL1S, h)), nor(levq(sL2S, h)), t - 1.0); else c.rgb = h_mix(nor(levq(sL2S, h)), nor(levq(sL3S, h)), saturate(t - 2.0)); c.a = textureLod(sMS, ((h + 0.5) / FG_SZ), float(0)).a; }
	return c;
}
vec4 mixF(vec2 h, float t) {      
	vec4 c = vec4(0.0);  if (t < 1.0) c = h_mix(lev0(sMF, h), levh(sL1F, h), t);
	else {  if (t < 2.0) c = h_mix(levh(sL1F, h), levq(sL2F, h), t - 1.0); else c = h_mix(levq(sL2F, h), levq(sL3F, h), saturate(t - 2.0)); }
	return c;
}
vec3 floor_reflect(vec2 h, vec3 cur, float mat) {
	vec3 mk = rmask(h); float rf = mk.r * mk.b, ch = mk.g * mk.b;      
	if (rf <= 0.0005) return cur;
	
	
	vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); float ratio = 1.0;
	if (bh.a > 0.0) { float lb = h_dot(lin(bh.rgb), vec3(0.2126, 0.7152, 0.0722)); ratio = lb > 1e-3 ? saturate(h_dot(cur, vec3(0.2126, 0.7152, 0.0722)) / lb) : 1.0; }
	vec3 c = cur;
	float A = T(sAxis, vec2(h.x, 0), vec2(2048, 2)).x;
	 if (cR0.w > 0.0 && h.y > A) { float d = h.y - A; float t = h_clamp(d / cR1.x * (1.0 - cR2.x * ch), 0.0, 3.0);
		vec4 S = mixS(h, t);
		S.rgb += nv * 0.04045;      
		if (S.a > 0.5) { float r = h_clamp(cR0.w * rf * exp(-d / cR1.y), 0.0, cR1.w); c = c * (1.0 - r) + realce(S.rgb, cR2.y, cR1.z) * r * ratio; } }
	float M = cR7.x, best = 1e9;      
	 for (int a = 0; a < 2; ++a) { vec4 R = a == 0 ? cR5 : cR6; if (R.w > 0.0 && h.x >= R.y - 24.0 && h.x <= R.z + 24.0) {
		float dc = abs(h.x - 0.5 * (R.y + R.z)); if (dc < best) { best = dc; M = R.x; } } }
	float dF = h.y - M;
	 if (cR2.z > 0.0 && dF > 0.0) { vec4 F = mixF(h, h_clamp(dF / cR2.w, 0.0, 3.0));
		if (F.a > 1e-3) { float rF = h_clamp(F.a * cR2.z * rf, 0.0, cR3.y); c = c * (1.0 - rF) + realce(F.rgb / F.a, cR2.y, cR1.z) * rF * ratio; } }
	
	
	if (cR3.w > 0.0) { int nsl = int(cMisc.y); float Xp = h.x * 1.25, Yp = h.y * 1.25 - 20.0, Yc = (cR0.y + 8.0) * 1.25 - 20.0; vec3 lp = vec3(0.0);
		 for (int j = 0; j < nsl; ++j) { float dx = (Xp - LZ(j).x) / 243.0, dy = (Yp - Yc) / 60.0; float e = sqrt(dx * dx + dy * dy);
			lp += (1.0 - smoothstep(0.45, 1.55, e)) * LC(j).rgb; }
		c += c * lp * cR3.w; }
	
	int nl = int(cA.x); int ns = int(cMisc.y); float X = h.x * 1.25, Y = h.y * 1.25 - 20.0; float Gy = cR7.x * 1.25 - 20.0; vec3 pool = vec3(0.0);
	 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
		pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
	c += pool * cR3.z * saturate(rf * 1.6) * ratio;
	return c;
}




const float PI = 3.14159265;
vec2 sunmap(vec2 h) { vec2 uv = h + 0.5 + cS1.xy; if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cS1.z || uv.y >= cS1.w) return vec2(0.0); return textureLod(sSunMap, (uv / cS1.zw), float(0)).rg; }
vec3 NV(vec3 c) { return saturate(c * 1.1184211 - 0.1184211); }
float libre_at(vec2 h) { float m = matat(h); return (m == 7.0 || (m <= 1.0 && h.y < 600.0)) ? sunmap(h).r : 0.0; }      
vec2 angpat(float th) { return textureLod(sAng, vec2(fract((th + PI) / (2.0 * PI)), 0.5), float(0)).rg; }
vec4 sol_src_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 hb = q * 4.0;
	float lib = 0.25 * (libre_at(hb) + libre_at(hb + vec2(2, 0)) + libre_at(hb + vec2(0, 2)) + libre_at(hb + vec2(2, 2)));
	float rz = 0.40 + 0.60 * sunmap(hb + 2.0).g;
	vec2 s = cS0.yz / 4.0; vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0;
	vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x; float largo = 448.0 * (0.65 + 0.70 * g.y);
	float nucleo = 1.0 - 0.55 * saturate(1.2 - rr / cS0.w);
	float arriba = 0.35 + 0.65 * saturate(dq.y * 4.0 / 70.4 + 0.6);
	return vec4(lib * exp(-rr / largo) * patron * rz * nucleo * arriba, lib * rz, 0, 1);
}
vec4 sol_rays_ps(vec2 vpos) {      
	vec2 q = floor(vpos); vec2 s = cS0.yz / 4.0; vec2 st = (s - q) / 128.0;
	float acc = 0, vis = 0, w = 1.0, tot = 0;
	 for (int i = 0; i < 128; ++i) { vec2 p = q + st * i; vec2 v = textureLod(sSunSrc, ((p + 0.5) / vec2(512, 256)), float(0)).rg;
		if (p.x < 0.0 || p.y < 0.0 || p.x > 383.0 || p.y > 223.0) v = vec2(0.0); acc += v.x * w; vis += v.y; tot += w; w *= 0.985; }
	acc /= tot; vis /= 128.0;
	vec2 dq = q - s; float th = atan(dq.y, dq.x); float rr = length(dq) * 4.0; vec2 g = angpat(th); float patron = 0.20 + 0.80 * g.x * g.x;
	float frente = patron * exp(-rr / 720.0) * saturate(vis * 2.5) * saturate(dq.y / 24.0);
	return vec4((acc + frente * 0.22 / 0.90) * 0.90, 0, 0, 1);
}
vec4 sol_vis_ps(vec2 vpos) {      
	vec2 S = cS0.yz; float r = cS0.w; float vis = 0, n = 0;
	bool dentro = S.x >= 0.0 && S.y >= 0.0 && S.x < 1536.0 && S.y < 896.0;
	if (dentro) {  for (int j = -6; j <= 6; ++j)  for (int i = -6; i <= 6; ++i) { vec2 o = vec2(i, j) * r / 6.0;
		if (h_dot(o, o) < r * r) { vec2 p = floor(S + o); if (p.x >= 0.0 && p.y >= 0.0 && p.x < 1536.0 && p.y < 896.0) { vis += libre_at(p); n += 1.0; } } } }
	else { vec2 b = h_clamp(floor(S), vec2(0, 0), vec2(1535, 895));
		 for (int j = -2; j <= 2; ++j)  for (int i = -4; i <= 4; ++i) { vec2 p = h_clamp(b + vec2(i * 8, j * 8), vec2(0, 0), vec2(1535, 895)); vis += libre_at(p); n += 1.0; } }
	vis = n > 0.0 ? vis / n : 0.0;
	float dout = length(max(vec2(0, 0), max(-S, S - vec2(1536, 896))));
	float f = dout <= 0.0 ? vis : max(vis, 0.6 * min(1.0, dout / 120.0)) * exp(-dout / 720.0);
	return vec4(vis, f, 0, 1);
}
float hexmask(vec2 d, float r) { float ang = atan(d.y, d.x); float dd = length(d);
	float k = cos(PI / 6.0) / cos(fmod(ang + PI / 6.0 + 2.0 * PI, PI / 3.0) - PI / 6.0); return saturate((r * k - dd) / 2.4); }

vec4 sun_disc(vec2 h) {
	float r = cS0.w; vec2 d0 = (h + 0.5 - cS0.yz) / r; float u = d0.x, v = d0.y;
	float u2 = u + 0.018 * sin(v * 19.0 + 1.3) * saturate(v / 0.4); float v2 = v > 0.0 ? v / 0.92 : v;
	float d = sqrt(u2 * u2 + v2 * v2); float disco = saturate((1.0 - d) * r / 3.2 + 0.5);
	float t = sq(saturate(d)); vec3 col = vec3(1.0, 0.88, 0.45) * 2.8 * (1.0 - t) + vec3(1.0, 0.52, 0.04) * 1.5 * t;
	float b = saturate((v - 0.10) / 0.90); col *= (1.0 - b) + b * vec3(1.0, 0.58, 0.38) * 0.60;
	float K5 = 41.1 / 88.0; float banda = (1.0 - 0.11 * exp(-sq((v - 0.42) * r / (3.0 * K5 * 0.8)))) * (1.0 - 0.18 * exp(-sq((v - 0.60) * r / (5.0 * K5 * 0.8)))) * (1.0 - 0.21 * exp(-sq((v - 0.79) * r / (4.0 * K5 * 0.8))));
	return vec4(col * banda, disco);
}

vec3 sun_effects(vec2 h, float lib, float occ) {
	float K = 0.8, K5 = 41.1 / 88.0; float r = cS0.w; vec2 S = cS0.yz; vec2 dv = h + 0.5 - S; float dp = length(dv);
	vec2 vf = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).rg; float vis = vf.x, f = vf.y; float vh = 0.35 + 0.65 * vis;
	vec3 c = vec3(0.0);
	float ry = textureLod(sRays, (((h + 0.5) / 4.0) / vec2(512, 256)), float(0)).r;
	c += ry * (1.0 - 0.94 * occ) * vec3(1.0, 0.68, 0.36);
	float halo = 0.28 * exp(-dp * dp / (2.0 * sq(1.0 * r))) + 0.10 * exp(-dp * dp / (2.0 * sq(2.2 * r))) + 0.03 * exp(-dp * dp / (2.0 * sq(5.0 * r)));
	float est = 0.10 * K5 * exp(-dv.x * dv.x / (2.0 * sq(380.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(4.0 * K)));
	c += ((halo * (0.35 + 0.65 * lib) + est) * vh) * (1.0 - 0.88 * occ) * vec3(1.0, 0.60, 0.30);
	if (f >= 0.01) {      
		float FI = 2.24 * K5 * 1.30; vec2 C = vec2(768.0, 448.0); vec3 fl = vec3(0.0);
		 for (int e = 0; e < 8; ++e) {
			float t = e == 0 ? 0.30 : (e == 1 ? 0.55 : (e == 2 ? 0.80 : (e == 3 ? 1.05 : (e == 4 ? 1.30 : (e == 5 ? 1.55 : (e == 6 ? 1.85 : 2.20))))));
			float rad = (e == 0 ? 26.0 : (e == 1 ? 44.0 : (e == 2 ? 16.0 : (e == 3 ? 70.0 : (e == 4 ? 120.0 : (e == 5 ? 36.0 : (e == 6 ? 90.0 : 24.0))))))) * K5 * K;
			vec3 col = e == 0 ? vec3(1.0, 0.70, 0.40) : (e == 1 ? vec3(0.95, 0.55, 0.30) : (e == 2 ? vec3(0.70, 0.85, 1.00) : (e == 3 ? vec3(0.80, 0.50, 0.90) :
				(e == 4 ? vec3(1.00, 0.65, 0.35) : (e == 5 ? vec3(0.55, 0.90, 0.80) : (e == 6 ? vec3(1.00, 0.55, 0.30) : vec3(1.00, 0.85, 0.60)))))));
			float I = e == 0 ? 0.20 : (e == 1 ? 0.14 : (e == 2 ? 0.16 : (e == 3 ? 0.09 : (e == 4 ? 0.07 : (e == 5 ? 0.12 : (e == 6 ? 0.06 : 0.14))))));
			int tipo = (e == 1 || e == 3 || e == 5 || e == 7) ? 1 : (e == 4 ? 2 : 0);      
			vec2 P = S + (C - S) * t; vec2 d = h + 0.5 - P; float dd = length(d); float m;
			if (tipo == 1) m = hexmask(d, rad) * (0.6 + 0.4 * dd / rad);
			else if (tipo == 2) m = exp(-sq((dd - rad) / (5.0 * K)));
			else m = saturate((rad - dd) / (4.0 * K)) * (0.5 + 0.5 * sq(dd / rad));
			fl += m * I * FI * f * col; }
		fl += exp(-dv.x * dv.x / (2.0 * sq(420.0 * K5 * K)) - dv.y * dv.y / (2.0 * sq(5.0 * K))) * 0.21 * K5 * f * vec3(1.0, 0.78, 0.42);
		c += fl * (1.0 - 0.6 * occ); }
	if (vis > 0.01) { float u = dp / r;      
		float bl = 0.50 * exp(-max(u - 1.0, 0.0) / 0.45) * sq(min(u, 1.0)) + 0.06 * exp(-u * u / (2.0 * sq(2.4)));
		c += bl * vis * (1.0 - 0.6 * occ) * vec3(1.0, 0.66, 0.34); }
	return c;
}




vec4 piso_en(float x, float y) { vec2 q = vec2(x, y); float m = floor(T(sAux, q, FG_SZ).a * 255.0 + 0.5); return (m == 6.0 || m == 1.0) ? vec4(lin(T(sFg, q, FG_SZ).rgb), 1) : vec4(0, 0, 0, 0); }
float piso_dx(vec2 h) { float v = h.y + 4.0 * (cY0.z - cY3.y), fila = floor(v / 4.0), d = cY0.w - 235.0;
	return fila >= 176.0 ? 4.0 * (d * 0.0096 * ((v + 0.5) / 4.0 - 200.5) - 0.5 - floor(d * 0.0096 * (fila - 200.0) + 0.001)) : 0.0; }
vec3 piso_amanecer(vec2 h, vec3 c0) { float v = h.y + 4.0 * (cY0.z - cY3.y), dx = piso_dx(h); vec3 c = c0;
	if (dx != 0.0) { float x = h.x + dx, x0 = floor(x), t = x - x0;
		vec4 a = piso_en(h_clamp(x0, 0.0, 1535.0), h.y), b = piso_en(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y); float w = a.a * (1.0 - t) + b.a * t; if (w > 0.01) c = (a.rgb * (1.0 - t) + b.rgb * t) / w; }
	float e = v - 810.0;
	if (e > 0.0) { float H = e / 0.27, y = h.y - e - H, x = h.x + 1.05 * e, rx = 3.0 + 0.05 * H, ry = 4.0 + 0.09 * H, s = 0;
		 for (int j = -1; j <= 1; ++j)  for (int i = -1; i <= 1; ++i) { vec2 q = floor(vec2(x + i * rx, y + j * ry) + 0.5); if (q.y >= 0.0 && q.x >= 0.0 && q.x < 1536.0) s += fpt(q) * (i == 0 ? 1.4 : 0.8) / 9.0; }
		float l = h_dot(c, vec3(0.2126, 0.7152, 0.0722)); c *= 1.0 - saturate(s) * (0.50 + 0.28 * smoothstep(0.04, 0.22, l)) * exp(-H / 700.0) * vec3(1.0, 0.97, 0.90); }
	return c; }





const float AY = 1.285714;
vec2 sol_xy() { return vec2(uC[10 + int(0)].x, uC[10 + int(0)].y + 20.0) * 0.8; }      
float hexd(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 suma_luz(vec3 C, vec3 l) { return C + (1.0 - saturate(C)) * (1.0 - exp(-l)); }      
vec3 destellos(vec2 h, vec2 S) { vec2 Cc = vec2(768.0, 448.0) - S; vec3 fl = vec3(0.0);
		 for (int e = 0; e < 5; ++e) { vec4 q = e == 0 ? vec4(0.40, 30, 1, 0.12) : (e == 1 ? vec4(0.70, 13, 0, 0.17) : (e == 2 ? vec4(1.12, 44, 1, 0.065) : (e == 3 ? vec4(1.46, 20, 0, 0.12) : vec4(1.90, 70, 1, 0.045))));
			vec3 cq = e == 0 ? vec3(1.0, 0.62, 0.24) : (e == 1 ? vec3(1.0, 0.88, 0.58) : (e == 2 ? vec3(1.0, 0.66, 0.26) : (e == 3 ? vec3(1.0, 0.60, 0.30) : vec3(1.0, 0.74, 0.44))));
			vec2 p = h + 0.5 - (S + Cc * q.x); p.y *= AY; float hd = q.z > 0.5 ? hexd(p) : length(p); fl += saturate((q.y - hd) / (q.y * (q.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * sq(saturate(hd / q.y))) * q.w * 1.35 * cq; }
	return fl; }
void amanecer(vec2 h, float mat, vec3 fl0, float sF, inout vec3 C, out vec3 l) {
	vec2 S = sol_xy(), D = vec2(h.x + 0.5 - S.x, (h.y + 0.5 - S.y) * AY); float r = length(D) + 0.001; vec2 u = D / r;
	vec2 fs = max(vec2(0, 0), max(-S, S - vec2(1536, 896))); float fuera = length(fs);
	float an = atan(u.x, u.y); vec3 tb = textureLod(sRay, vec2(an / 3.44 + 0.5, (cY0.w - 235.0) / 386.0 + 0.5), float(0)).rgb;
	float izq = smoothstep(1250.0, 1600.0, h.x + 4.0 * (cY0.y - cY3.x)), vis = tb.g * exp(-fuera / 300.0);
	float v = h.y + 4.0 * (cY0.z - cY3.y), ph = 6.2831853 * cY1.x / 256.0;
	float ob = mat == 7.0 ? 1.0 : 0.0, fx = mat == 5.0 ? 1.0 : 0.0, ge = mat == 4.0 ? 1.0 : 0.0, pi_ = (v >= 704.0 && (mat == 6.0 || mat == 1.0)) ? 1.0 : 0.0;
	
	float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);
	float hueco = izq * h_mix(tb.b, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0);
	float ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));
	float kf = 1.0 - sF, kr = (1.0 - ob) * (1.0 - 0.75 * fx) * (1.0 - 0.78 * ge);
	float lu = h_dot(C, vec3(0.2126, 0.7152, 0.0722));
	float agua = (mat == 6.0 && v > 486.0 && v < 704.0) ? exp(-sq(D.x / (60.0 + 0.35 * (v - 486.0)))) * (0.25 + 0.75 * vis) : 0.0;      
	C *= 1.0 - 0.16 * saturate(hueco - ray) * kr * kf * (1.0 - pi_);
	C *= 1.0 + kf * (kr * ray * h_mix(1.25, 2.4, pi_) + agua * (0.35 + 5.0 * lu)) * vec3(1.0, 0.86, 0.60);
	l = ray * (kr * kf * h_mix(0.62, 0.24, pi_) + 0.05 * sF) * vec3(1.0, 0.73, 0.35);
	if (sF > 0.0 && ob == 0.0) { vec2 d = -vec2(u.x, u.y / AY); d /= length(d); float c = 0;  for (int j = 1; j <= 7; ++j) c += fpt(floor(h + 0.5 + d * (j * 2.6)));      
		c = 1.0 - c / 7.0; c = c * c * sF * saturate(2.4 * hueco); C *= 1.0 + 2.8 * c * vec3(1.0, 0.74, 0.40); l += 0.22 * c * vec3(1.0, 0.70, 0.30); }
	
	float kb = (1.0 - 0.60 * sF) * (1.0 - 0.6 * fx), fo = 0.20 + 0.80 * vis; l += kb * fo * (2.0 * exp(-sq(r / 36.0)) * vec3(1.0, 0.86, 0.56) + 1.25 * exp(-sq(r / 86.0)) * vec3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (1.0 - 0.45 * ob) * vec3(1.0, 0.58, 0.22));
	
	float f = 2.1 * vis * (1.0 - 0.55 * sF); if (f > 0.002) { vec3 fl = fl0;
		fl += exp(-sq((r - 235.0) / 7.0)) * 0.055 * vec3(1.0, 0.72, 0.42);      
		l += fl * f; }
}






#define PM uC[30 + int(0)]      
#define AG uC[30 + int(1)].rgb      
vec4 hm(float u, float v) { return textureLod(sRay, (fract(vec2(u, v))), float(0)); }
float um(float v, float a) { v = saturate((v - a) * 2.0); return v * v * (3.0 - 2.0 * v); }
vec3 sqa(vec3 c) { return c * c + 0.05; }
vec3 hcr(vec2 h, vec2 q, float mat) {      
	q = floor(h + q + 0.5); q.x = h_clamp(q.x, 0.0, uC[30 + int(1)].w); return abs(T(sAux, q, FG_SZ).a * 255.0 - mat) < 0.5 ? sqa(NVI(T(sFg, q, FG_SZ).rgb)) / sqa(NVI(T(sFg, h, FG_SZ).rgb)) : vec3(1.0); }
vec2 sol_honda() { return vec2(uC[30 + int(2)].x - 0.4 * cY0.y, uC[10 + int(0)].y * 0.8 - uC[30 + int(2)].y); }      
void honda(vec2 h, float mat, float prof, vec3 fl, float sF, inout vec3 C, out vec3 l) {
	float t = cY1.x * PM.x, x = h.x - uC[10 + int(0)].x * 0.8, y = h.y - (uC[10 + int(0)].y + 20.0) * 0.8, ph = 6.2831853 * t;
	float s6 = mat == 6.0 ? 1.0 : 0.0, m4 = mat == 4.0 ? 1.0 : 0.0, s4 = (y < 27.0 || prof > -0.01) ? m4 : 0.0; vec4 of = vec4(0.0); vec3 su = vec3(0.0);
	float den = um(hm(x * PM.w, 0.25).a + 0.05 * sin(ph + x * uC[30 + int(2)].z), 0.5), g = 0.25 + uC[30 + int(2)].w * den, pie = saturate(-0.05 * x);      
	 if (y > -uC[30 + int(3)].x && y < 0.0 && s6 > 0.0) {      
		float w = saturate((y + uC[30 + int(3)].x) * 0.25) * saturate((uC[30 + int(3)].y * y - uC[30 + int(3)].z - x) * 0.25), p = 1.0 + y * uC[30 + int(2)].z; vec2 u = vec2(x * PM.y, y * PM.x) / p;
		float a = hm(u.x + t, u.y + t).g, b = hm(u.x - t, u.y + 0.5 + t).g;
		of = vec4(vec2(a - b, 0.5 * (a + b - 1.0)) * uC[30 + int(3)].w * p, 0, w); su = w * (0.3 * um(a * b * 1.5, uC[30 + int(4)].x) + 0.1 * a) * AG; }
	 if (y >= 0.0 && y < uC[30 + int(4)].y && s4 > 0.0 && x < 0.0) {      
		float f = sqrt(y * uC[30 + int(4)].z + 0.05), o = (hm(x * PM.x, y * PM.x - 2.0 * t).a - 0.5) * 0.05 * y, l = saturate(y * 0.1 - 1.5);
		float a = hm((x + o) * PM.y, f * 0.25 - 3.0 * t).b, b = hm((x - o) * PM.y + 0.5, f * 0.25 - 2.0 * t).b;
		of = vec4((a - b) * uC[30 + int(3)].w * g, 0, 0.25 * g * l, 1.0);
		su = pie * g * (um(uC[30 + int(4)].w * (a + b), 0.5 - 0.25 * den) * (0.25 + 0.25 * den) * (0.5 + 0.5 * l) + 0.25 * a * saturate(1.0 - 0.25 * abs(y - 6.0))) * AG; }
	 if (of.w > 0.0) C = h_mix(C * h_mix(1.0, hcr(h, of.xy, mat), of.w), uC[30 + int(4)].w * AG, of.z) + su;
	 if (s4 + s6 > 0.0 || mat == 1.0) { if (y > cStZ.x) {      
		float q = hm(x * PM.x, y * PM.x + t).a, r = hm(x * PM.x, y * PM.x - 2.0 * t).g, d = y - cStZ.y;
		float e = pie * exp(-sq(d / (cStZ.z + cStZ.w * den))) * um(uC[30 + int(4)].w * (q + r), uC[30 + int(4)].x - 0.25 * den), k = pie * saturate(0.25 * d) * exp(-d / (cStD.x + cStD.y * den)) * (1.0 - s4);
		float z = hm(x * PM.y, d * PM.x * 2.0 - t).g * hm(x * PM.y + 0.5, d * PM.x * 2.0 - 2.0 * t).g;
		C = h_mix(C * (1.0 - 0.25 * k) + k * (0.5 * um(z, cStD.z) + 0.05) * AG, cStD.w * AG, cY1.y * e); } }
	
	float va = um(uC[30 + int(4)].w * (hm(x * PM.z, y * PM.y + t).a + hm(x * PM.z + 0.5, y * PM.x + t).a), cY1.z) * saturate(0.25 - cY1.w * y) * exp(min(y, 0.0) * cY2.x) * saturate(0.5 - cY2.y * x) * (1.0 - sF) * (mat == 5.0 ? 0.25 : 1.0) * (1.0 - m4 * h_step(y, -1.0));
	C = h_mix(C, cY1.y * AG, uC[30 + int(4)].w * va);
	
	float b = textureLod(sRay, vec2((h.x + 4.0 * cY0.y) * cY3.x, (y + cY3.y) * PM.z), float(0)).r; b *= b * exp(-h.x * PM.z * 1.5) * (cY3.z + 0.05 * sin(ph + x * uC[30 + int(2)].z) + uC[30 + int(4)].w * va);
	b *= (1.0 - uC[30 + int(2)].w * sF) * (1.0 - uC[30 + int(4)].w * m4 * h_step(y, -1.0));
	vec2 D = h - sol_honda(); D.y *= AY; float r = length(D), v = 1.0 - uC[30 + int(2)].w * sF;
	l = vec3(0.5 * b + v * (exp(-sq(r * cY3.w)) + (0.4 + 0.3 * sq(sq(sin(atan(D.y, D.x) * 3.0 + 0.5)))) * exp(-r * cY2.x)));
	C *= 1.0 + cStD.w * b; l = l * vec3(1.0, 0.90, 0.70) + fl * (4.5 - 3.0 * sF); }








#define K0 uC[30 + int(0)]
#define K1 uC[30 + int(1)]
#define K2 uC[30 + int(2)]
#define K3 uC[30 + int(3)]
#define K4 uC[30 + int(4)]
vec3 mar(vec2 h, vec3 o) {
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	vec2 p = vec2(h.x + 4.0 * ri.x, 4.0 * ri.y + h.y - 4.0 * r) + 0.5; if (p.x >= cR0.z) p.x -= cR0.z;      
	vec2 m = textureLod(sMap, (p / cR4.xy), float(0)).rg;
	 if (m.x + m.y > 0.0) {
		float t = cY1.x / 256.0, u = p.x, d = max(p.y - cStD.x, 0.5), s = d * cStD.y + cStD.z, q = log2(s), v = fract(u * K3.x * 2.0);
		vec4 a = u * K0 + q * K1; a.xy += t * cStZ.xy; a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a)); float w = h_dot(a.xy, K2.xy) * saturate(d * K4.w);      
		vec2 f = fract(h_dot(a.zw, K2.zw) + 2.0 * t + vec2(0.0, 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
		vec2 x = fract((u + s * cY1.w * a.y - cY1.y * f * vec2(1.0, -0.5)) * K3.x + vec2(0.0, K3.z)) * 2.0, k = floor(x), y = h_clamp((d + cY1.w * s * w) * (K3.y - cY1.z * f), 0.0, cStD.w) + k * cStD.w; x -= k;      
		vec3 c1 = textureLod(sRay, vec2(x.x, y.x), float(0)).rgb, c2 = textureLod(sRay, vec2(x.y, y.y), float(0)).rgb; k = W * (vec2(c1.g * c1.g, c2.g * c2.g) + K4.w);
		vec3 c = h_mix(c2, c1, k.x / (k.x + k.y)) * (cY4.y + cY2.x * w);
		float g = textureLod(sRay, vec2(v, fract(q * 0.25) * K4.y), float(0)).a;      
		c += cY2.y * (0.25 + saturate(1.0 - 8.0 * abs(fract(g + K4.z * t) - 0.5))) * saturate(c.r * 4.0 + 0.5 * w - cY3.y);
		o = h_mix(o, c, m.x);
		 if (m.y > 0.0) {
			vec4 e = textureLod(sRay, vec2(v, m.y * K4.x + K4.y + cY3.x * (1.0 + a.x)), float(0)); o = h_mix(o, e.rgb, e.a);      
			
			
			
			vec2 z = vec2(u * 0.00390625 + uC[10 + int(0)].w, p.y * uC[10 + int(1)].w - uC[10 + int(2)].w); float n = floor(z.x); z = vec2(z.x - n - 0.5, max(z.y, -3.0 * z.y));
			vec2 E = cY3.zw - n * K2.zw - t * cStZ.xy, j = floor(E), A = (E - j) * cMisc.x, id = fract(j / cStZ.xy + n * K2.w + K4.w), S = cFloor.x * (1.0 - 0.75 * id); S.y *= 0.5;
			vec2 B = A * (2.0 - A) * S, T = 1.0 / B; A *= A;
			vec2 X = (floor(id * 4.0) + cStZ.zw + h_clamp((z.x + K2.w - 0.125 * id) * 1.5 / (B + 0.25), -0.5, 0.5)) * 0.125, Y = 1.0 - 0.25 * saturate((z.y + A * S) * T);
			vec4 s1 = textureLod(sRay, vec2(X.x, Y.x), float(0)), s2 = textureLod(sRay, vec2(X.y, Y.y), float(0));
			float b = (cY0.z - uC[10 + int(3)].w - (p.y - h.y) * 0.25) * 0.125; k = vec2(s1.a, s2.a); k = saturate((k * vec2(1.0 + b, 1.0 - b) - A) * 3.0 + 0.5 * k * saturate(1.0 - A));      
			o = h_mix(h_mix(o, s1.rgb, k.x), s2.rgb, k.y); } }
	return o; }

vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);
	vec2 h = vpos; float X = h.x * 1.25, Y = h.y * 1.25 - 20.0;
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5); float fc0 = mat == 2.0 || mat == 3.0 ? 1.0 : 0.0;
	 if (cR0.x > 0.0 && abs(cR2.x - 0.777) < 0.001 && (HON || h.y >= cR0.y) && (mat == 6.0 || mat == 1.0) && fg.a > 0.0) dh_corrige(h, mat, fg, ax);      
	nv = HON && (mat == 1.0 || mat == 4.0 || mat >= 6.0) && mat < 7.5 ? 1.0 : 0.0; fg.rgb = h_mix(fg.rgb, NVI(fg.rgb), nv);
	if (BLA && (mat == 6.0 || mat == 1.0) && fg.a > 0.0 && h.y + 4.0 * (cY0.z - cY3.y) >= 704.0) {      
		fg.rgb = srgb(piso_amanecer(h, lin(fg.rgb)));
		if (mat == 6.0 && cA.x > cMisc.y) { float x = h.x + piso_dx(h), x0 = floor(x); vec4 a2 = T(sAux, vec2(h_clamp(x0, 0.0, 1535.0), h.y), FG_SZ), a3 = T(sAux, vec2(h_clamp(x0 + 1.0, 0.0, 1535.0), h.y), FG_SZ); if (abs(a2.a - ax.a) + abs(a3.a - ax.a) < 0.002) ax = h_mix(a2, a3, x - x0); }
		if (mat == 1.0 && cA.x > cMisc.y) { mat = 6.0; ax = vec4(108.0, 214.0, 0.0, 6.0) / 255.0; ax.b = (176.0 + 0.36 * (h.y + 4.0 * (cY0.z - cY3.y) - 704.0)) / 255.0; } }      
	 if (KEN && cR0.x > 0.0 && mat == 6.0 && h.y < cR0.y) fg.rgb = mar(h, fg.rgb);      
	vec3 o = fg.rgb;
	int nl = int(cA.x); int ns = int(cMisc.y);
	if ((mat == 2.0 || mat == 3.0) && fg.a > 0.0 && ax.b >= 0.5 / 255.0) {
		o = srgb(shade_fighter(h, fg, ax, mat)) * fg.a;
	} else if (((mat == 4.0 || mat == 6.0 || mat == 7.0) && fg.a > 0.0) || (mat == 1.0 && nl > ns && cR0.x > 0.0 && cR0.x < 1.5 && h.y >= cR0.y && T(sBeh, h, FG_SZ).a > 0.0)) {      
		
		
		
		float shr = 1.0; bool sombra = mat == 1.0;
		if (sombra) { vec4 bh = T(sBeh, h, FG_SZ); if (dhF > 0.0) bh.rgb = dhC; bh.rgb = h_mix(bh.rgb, NVI(bh.rgb), nv); vec3 ls = lin(fg.rgb), lb = lin(bh.rgb);
			float yb = h_dot(lb, vec3(0.2126, 0.7152, 0.0722)); shr = yb > 1e-3 ? saturate(h_dot(ls, vec3(0.2126, 0.7152, 0.0722)) / yb) : 1.0;
			vec4 an = vec4(128.0 / 255.0, 128.0 / 255.0, 148.0 / 255.0, 6.0 / 255.0);
			 for (int q = 1; q <= 8; ++q) { vec4 a2 = T(sAux, h + vec2(0, -8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; }
				a2 = T(sAux, h + vec2(0, 8.0 * q), FG_SZ); if (floor(a2.a * 255.0 + 0.5) == 6.0) { an = a2; break; } }
			ax = an; mat = 6.0; fg = vec4(bh.rgb, 1.0); }
		 if (nl > ns) {      
		vec3 alb = lin(saturate(fg.rgb / max(fg.a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		
		
		
		
		
		float B = ax.b * 255.0, Z = -420.0 + 2.1 * B, wfar = saturate((B - 60.0) / 140.0) * saturate(1.2 - 1.2 * N.y); vec3 acc = vec3(0.0);
		
		
		bool v_flat = abs(ax.r * 255.0 - 128.0) < 0.5 && abs(ax.g * 255.0 - 128.0) < 0.5 && abs(B - 179.0) < 0.5; if (!v_flat) wfar = 0.0;      
		 for (int i = ns; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), (v_flat ? 90.0 : 45.0) - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
			 if (v_flat || d < 760.0) {      
			float att = v_flat ? 1.0 / (1.0 + sq(d / 300.0)) * sq(saturate(1.0 - sq(d / 1100.0))) : 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));      
			float r2 = sq(LZ(i).x - X) + sq(LZ(i).y - Y), wash = exp(-r2 / (2.0 * 420.0 * 420.0)) * wfar;
			vec3 col = h_mix(LC(i).rgb, vec3(1, 1, 1), 0.15);      
			acc += alb * (saturate((h_dot(N, Lv) + 0.1) / 1.1) * att * h_mix(1.0, 0.2, saturate(N.y * 1.4)) + 0.30 * wash) * LZ(i).z * 0.5 * col; }      
		}
		if (HON) acc /= 1.0 + max(acc.r, max(acc.g, acc.b));      
		if (mat != 6.0 && cMain.y == cMain.z && cAmb.b > cAmb.r) { float H = 1.0 - max(alb.r, max(alb.g, alb.b)) + cAmb.b - cAmb.r; acc *= H / (H + max(acc.r, max(acc.g, acc.b))); }      
		if (BLA && h.y + 4.0 * (cY0.z - cY3.y) < 704.0) acc *= v_flat ? 0.35 : 1.9;      
		if (mat == 6.0 && cR0.x <= 0.0 && nl > ns) {      
			float Gy = cFloor.y > 0.0 ? cFloor.y * 1.25 - 20.0 : Y; vec3 pool = vec3(0.0);
			 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
				pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
			acc += pool * 0.15 * saturate(N.y * 1.5) * (BLA ? saturate(0.42 + 2.2 * alb) : vec3(1, 1, 1));
		}
		o = srgb((alb + acc) * shr) * fg.a; }      
		if (sombra) mat = 1.0;      
	} else if (cFloor.w > 0.0 && h.y >= cFloor.z && cFloor.y > 0.0 && h.y > cFloor.y) {      
		vec3 c = lin(fg.rgb);
		float srcy = 2.0 * cFloor.y - h.y; float d = (h.y - cFloor.y) * 1.25;
		if (srcy >= 0.0) {
			float b = max(d - 8.0, 0.0) / 60.0 * 6.0; vec3 Rc = vec3(0.0); float wsum = 0;
			 for (int t = -2; t <= 2; ++t) { vec2 q = vec2(h.x + t * b, srcy); vec4 a2 = T(sAux, q, FG_SZ);
				float wk = own_mat(floor(a2.a * 255.0 + 0.5)) ? 1.0 : 0.0; Rc += lin(T(sFg, q, FG_SZ).rgb) * wk; wsum += 1.0; }
			c += Rc / wsum * exp(-d / 220.0) * cFloor.w * cMisc.z;
		}
		float Gy = cFloor.y * 1.25 - 20.0; vec3 pool = vec3(0.0);
		 for (int i = ns; i < nl; ++i) { float e = LZ(i).z / 13.0, hh = max(Gy - LZ(i).y, 0.0);
			pool += LC(i).rgb * e * exp(-sq((X - LZ(i).x) / (150.0 + 0.35 * hh)) * 0.5 - sq((Y - (Gy + 25.0)) / (80.0 + 0.3 * hh)) * 0.5); }
		c += pool * 0.35 * cMisc.z;
		o = srgb(c);
	}
	{      
		
		vec2 g = gradf(h);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(h + vec2(2.5, 0)) + fcov(h - vec2(2.5, 0)) + fcov(h + vec2(0, 2.5)) + fcov(h - vec2(0, 2.5))
				+ fcov(h + vec2(1.8, 1.8)) + fcov(h - vec2(1.8, 1.8)) + fcov(h + vec2(1.8, -1.8)) + fcov(h - vec2(1.8, -1.8)) + 2.0 * fc0) / 10.0;
			if (S > 0.02 && S < 0.98 && h_dot(g, g) > 1e-4) {
				vec2 n = -normalize(g); float a = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				bool isF = (mat == 2.0 || mat == 3.0) && fg.a > 0.0;
				if (isF && a < 1.0) o = h_mix(T(sFg, h + n * 3.0, FG_SZ).rgb, o, a);
				else if (!isF && a > 0.0 && mat != 5.0) { vec4 f2 = T(sFg, h - n * 3.0, FG_SZ); o = h_mix(o, h_mix(f2.rgb, NVI(f2.rgb), nv), a * f2.a); }
			}
		}
	}
	if (cR0.x > 0.0 && h.y >= cR0.y && (mat == 6.0 || mat == 1.0 || mat == 0.0)) o = srgb(floor_reflect(h, lin(o), mat));      
	if (cS0.x > 0.0 && mat != 9.0 && !(mat == 1.0 && h.y < 600.0) && !(mat == 0.0 && h.y < 600.0)) {      
		vec3 c = lin(o); vec2 sm = sunmap(h); float lib = mat == 7.0 ? sm.r : 0.0;
		if (mat == 7.0) { vec4 sd = sun_disc(h); float dc = sd.a * sm.r; c = c * (1.0 - dc) + sd.rgb * dc; }      
		float occ = (mat == 2.0 || mat == 3.0) ? 1.0 : 0.0;
		o = srgb(tonemap_hue(c + sun_effects(h, lib, occ))); }
	if (cY0.x > 0.0 && cY4.w < 2.5 && mat != 9.0) { vec3 C = lin(o), l; vec2 sl = sol_xy(); if (HON) sl = sol_honda(); vec3 fl0 = destellos(h, sl);
		if (HON) honda(h, mat, fg.b - fg.r, fl0, saturate(fc0), C, l); else amanecer(h, mat, fl0, saturate(fc0), C, l); o = srgb(suma_luz(C, l)); o = h_mix(o, NV(o), nv); }      
	if (false) {
		float v = h.y + 4.0 * (cY0.z - cY3.y), t = v / cY3.w, sg = (cY0.y - cY3.x) * (1.0 - t) + (cY0.w - cY3.z) * t, u = h.x + 4.0 * sg;
		float ph = 6.2831853 * cY1.x / 256.0, uc = u + (cY1.w - v) / (cY1.z - v) * (cY1.y - u);
		float du = 3.0 * sin(ph + 6.2831853 * uc / 350.0) * h_clamp(1.0 - v / 1100.0, 0.3, 1.0);
		vec2 mm = textureLod(sRay, vec2((u + du - cY2.x) / (cY2.y * cY2.z), v / (cY2.y * cY2.w)), float(0)).rg;
		float bb = mm.r * mm.r * (1.0 + 0.16 * sin(ph + 6.2831853 * uc / 173.0) + 0.10 * sin(2.0 * ph - 6.2831853 * uc / 97.0 + 6.2831853 * 0.37)), en = mm.g * mm.g;
		float sF = saturate(fcov(h)), k = 1.0 - 0.75 * (mat == 5.0 ? 1.0 : 0.0);
		vec3 Nf = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); Nf.z = sqrt(saturate(1.0 - Nf.x * Nf.x - Nf.y * Nf.y));
		float gan = 0.80 * (1.0 - sF) + 0.42 * (0.35 + 0.65 * max(h_dot(Nf, cY4.xyz), 0.0) / 0.8) * sF, adi = 0.26 * (1.0 - sF) + 0.035 * sF;
		float sb = 0.14 * saturate(en - bb) * k * (1.0 - sF); bb *= cY4.w;
		vec3 C = lin(o) * (1.0 - sb) * (1.0 + gan * bb * k * vec3(1.0, 0.90, 0.72)); vec3 velo = adi * bb * k * vec3(1.0, 0.84, 0.56);
		o = srgb(C + (1.0 - saturate(C)) * (1.0 - exp(-velo)));
	}
	if (cA.z == 1.0) o = vec3(mat / 8.0, ax.r, ax.g);
	return vec4(o, 1.0);
}



void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = sol_vis_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_guile_main_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sSky;
uniform sampler2D sStrip;
uniform sampler2D sFloor;
uniform sampler2D sFloorN;
uniform sampler2D sPlane;
uniform sampler2D sPlaneND;
uniform sampler2D sPlaneG1;
uniform sampler2D sPlaneG2;
uniform sampler2D sFence;
uniform sampler2D sFenceN;
uniform sampler2D sSunVis;
uniform sampler2D sGlow;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cScroll uC[0]
#define cScroll2 uC[1]
#define cSun uC[2]
#define cFxBox uC[3]
#define cAmb0 uC[4]
#define cAmb1 uC[5]
#define cMisc uC[6]
#define cPool uC[7]
#define cGlowCol uC[8]
#define cFlare uC[9]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;







   
   
   
   
   
   


   
   
  
  

  
  
  

  
  
  
  
  
  
  
  
  
  
 
 
 
 

const vec2 SKY_SZ = vec2(2452, 896);
const vec2 S2_SZ = vec2(3412, 896);
const vec2 STRIP_SZ = vec2(3412, 200);
const vec2 FENCE_SZ = vec2(576, 576);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512), GQ_SZ = vec2(512, 256);
const float GROUND_Y = 982.0;
const float D0 = 900.0;
const float Z_PLANE = -295.832;      
const float Z_FENCE = -73.5017;      
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 lcol(int i) { return LC(i).w > 0.5 ? LC(i).rgb : HADO_BLUE; }
const vec3 SUN_COL = vec3(1.0, 0.62, 0.30);
const float SUN_R = 30.0;
const float FIELD_RANGE = 12.0;

const vec3 SUN_DIR = vec3(0.62, 0.22, -0.75);
const vec3 RIM_COL = vec3(1.0, 0.50, 0.14);
#define HORA max(vec3(0.0), 1.0 + vec3(cSun.z, cPool.w, cFlare.w))      

const vec3 AMB_PROPS = vec3(0.36, 0.30, 0.42);
const vec3 SUN_PROPS_COL = vec3(1.0, 0.6, 0.3);

const float FONDO = 0.800;      
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec2 plane_uv(float hx, float hy) {
	float u = hx + cMisc.y, v = hy + 4.0 * cScroll.z;
	
	float k = cScroll2.w;
	float s = (T(sPlaneG2, vec2(u, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	float u1 = u + s * k;
	s = (T(sPlaneG2, vec2(u1, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	return vec2(u + s * k, v);
}
float front_alpha(float hx, float hy) {      
	vec2 rd = rowdata(hy);
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	float sa = us2.y < 200.0 ? T(sStrip, us2, STRIP_SZ).a : 0.0;
	float pa = T(sPlane, plane_uv(hx, hy), S2_SZ).a;
	return 1.0 - (1.0 - sa) * (1.0 - pa);
}


void bg_light(inout vec3 E, inout vec3 Sp, vec3 n, vec3 P, float spec) {
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {
		vec3 v = vec3(LZ(i).x - P.x, -(LZ(i).y - P.y), 45.0 - P.z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;  if (d < 760.0) {
		float att = 1.0 / (1.0 + sq(d / 320.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float ndl = saturate((h_dot(n, Lv) + 0.15) / 1.15);
		float k = att * LZ(i).z * 1.4;
		E += ndl * k * lcol(i);
		if (spec > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); Sp += h_pow(saturate(h_dot(n, H)), 24.0) * k * spec * lcol(i); } }
	}
}
vec3 apply_bg_light(vec3 alb, vec3 n, vec3 P, float spec) {
	vec3 E = vec3(0.0), Sp = vec3(0.0); bg_light(E, Sp, n, P, spec);
	return (alb * E + Sp * (0.3 + alb)) * FONDO;
}


float glint_core(float hx, float hy, float X, float Y) {
	vec2 uv = plane_uv(hx, hy);
	vec4 g1 = T(sPlaneG1, uv, S2_SZ), g2 = T(sPlaneG2, uv, S2_SZ);
	float a = T(sPlane, uv, S2_SZ).a;
	if (a <= 0.0 || (g1.a <= 0.01 && g2.r <= 0.01)) return 0.0;
	vec3 N = normalize(g1.rgb * 2.0 - 1.0);
	vec3 V = normalize(vec3(960.0 - X, -(540.0 - Y), 2400.0));
	vec3 H = normalize(V + normalize(vec3(0.8, 0.3, 0.3)));
	float nh = h_pow(saturate(h_dot(N, H)), 60.0);
	float t = saturate((nh - 0.22) / (0.85 - 0.22));
	float g = g1.a * t * t * (3.0 - 2.0 * t) * 5.0;
	float ds = g2.g - cMisc.x;
	float prof = exp(-sq(ds / 0.035)) + 0.55 * exp(-max(-ds, 0.0) / 0.16) * (ds < 0.0 ? 1.0 : 0.0);
	return (g + g2.r * prof * 3.2) * a;
}


vec3 sun_sky(vec3 c, float X, float Y) {
	float d = length(vec2(X, Y) - cSun.xy);
	float disc = saturate((SUN_R - d) / 2.0 + 0.5);
	float halo = 0.8 * exp(-sq(d / (SUN_R * 2.0))) + 0.25 * exp(-sq(d / (SUN_R * 6.0))) + 0.08 * exp(-sq(d / (SUN_R * 14.0)));
	c = c * (1.0 - disc) + disc * vec3(1.0, 0.93, 0.78) * 6.0;
	return c + halo * SUN_COL * 1.1;
}
float blurdisc(float d, float s) {           
	if (s < SUN_R * 0.5) return saturate(0.5 - (d - SUN_R) / (2.5 * s));
	return (1.0 - exp(-SUN_R * SUN_R / (2.0 * s * s))) * exp(-d * d / (2.0 * s * s + SUN_R * SUN_R));
}
vec3 sun_flare(float X, float Y, float vis) {
	if (vis <= 0.002) return vec3(0.0);
	vec2 p = vec2(X, Y), s = cSun.xy; float d = length(p - s);
	vec3 o = (blurdisc(d, 8.0) * 2.5 + blurdisc(d, 30.0) * 5.0 + blurdisc(d, 90.0) * 16.0) * vis * SUN_COL * 0.9;
	float dy = Y - s.y;
	if (abs(dy) <= 30.0) o += exp(-sq(dy / 7.0)) * exp(-abs(X - s.x) / 420.0) * 0.55 * vis * vec3(1.0, 0.55, 0.35);
	float star = 0;
	 for (int k = 0; k < 3; ++k) {
		float a = k * 1.0471976; vec2 dir = vec2(cos(a), -sin(a)); vec2 q = p - s;
		float t = h_dot(q, dir), w = h_dot(q, vec2(-dir.y, dir.x));
		if (abs(t) < 260.0 && abs(w) < 260.0) star += exp(-abs(t) / 70.0) * 0.75 * exp(-w * w / (2.0 * 2.4 * 2.4));
	}
	o += star * 1.2 * vis * vec3(1.0, 0.8, 0.55);
	return o;
}




float hexdist(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 lens_flares(float X, float Y, float vis) {
	if (cFlare.x <= 0.0) return vec3(0.0);
	vec2 s = cSun.xy, c = vec2(960.0, 540.0), p = vec2(X, Y);
	vec2 outv = max(vec2(0, 0) - s, s - vec2(1920.0, 1080.0)); float dout = length(max(outv, 0.0));
	
	
	float I = cFlare.x * max(vis, 0.6 * saturate(dout / 150.0)) * exp(-dout / max(cFlare.z, 1.0));
	if (I <= 0.002) return vec3(0.0);
	
	vec3 o = vec3(0.0); vec2 q;
	q = p - (s + (c - s) * 0.42);  if (cFlare.y > 0.5 && h_dot(q, q) < 1549.0) o += saturate((34.0 - hexdist(q)) / 6.12000) * (0.55 + 0.45 * saturate(hexdist(q) / 34.0)) * 0.0700 * vec3(1.00, 0.62, 0.30);
	q = p - (s + (c - s) * 0.62);  if (cFlare.y > 1.5 && h_dot(q, q) < 4900.0) o += saturate((70.0 - length(q)) / 24.50000) * 0.0350 * vec3(0.95, 0.45, 0.25);
	q = p - (s + (c - s) * 0.86);  if (cFlare.y > 2.5 && h_dot(q, q) < 648.6) o += saturate((22.0 - hexdist(q)) / 3.96000) * (0.55 + 0.45 * saturate(hexdist(q) / 22.0)) * 0.0800 * vec3(1.00, 0.78, 0.45);
	q = p - (s + (c - s) * 1.18);  if (cFlare.y > 3.5 && h_dot(q, q) < 3623.4) o += saturate((52.0 - hexdist(q)) / 9.36000) * (0.55 + 0.45 * saturate(hexdist(q) / 52.0)) * 0.0500 * vec3(0.75, 0.50, 0.70);
	q = p - (s + (c - s) * 1.36);  if (cFlare.y > 4.5 && h_dot(q, q) < 20880.0) o += exp(-sq((length(q) - 120.0) / 7.20000)) * 0.0350 * vec3(1.00, 0.60, 0.35);
	q = p - (s + (c - s) * 1.55);  if (cFlare.y > 5.5 && h_dot(q, q) < 256.0) o += saturate((16.0 - length(q)) / 5.60000) * 0.0900 * vec3(1.00, 0.85, 0.55);
	q = p - (s + (c - s) * 1.78);  if (cFlare.y > 6.5 && h_dot(q, q) < 10854.0) o += saturate((90.0 - hexdist(q)) / 16.20000) * (0.55 + 0.45 * saturate(hexdist(q) / 90.0)) * 0.0300 * vec3(0.60, 0.45, 0.75);
	q = p - (s + (c - s) * 2.05);  if (cFlare.y > 7.5 && h_dot(q, q) < 1600.0) o += saturate((40.0 - length(q)) / 14.00000) * 0.0450 * vec3(1.00, 0.55, 0.30);
	
	float dy = Y - s.y;  if (abs(dy) < 32.0) o += exp(-sq(dy / 10.0)) * exp(-abs(X - s.x) / 650.0) * 0.10 * vec3(1.0, 0.6, 0.35);
	return o * I;
}





float own_pt(vec2 h, float mat) {
	vec4 a = T(sAux, h, FG_SZ);
	return abs(a.a * 255.0 - mat) < 0.5 ? T(sFg, h, FG_SZ).a : 0.0;
}
float own_alpha(vec2 p, float mat) {      
	vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y);
}
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm;
	vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0);
	if (outside <= 0.0) return 0.0;
	
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float nmap = N.x * dx + (-N.y) * dy;                       
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * nmap);    
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return max(1.0 - amb, 0.0) * cTopA.w * smoothstep(cTopU.w, cTopW.x, nu) + cTopA.rgb * saturate(nu);
}


const vec3 FILO_COL = vec3(1.0, 0.66, 0.30);
const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500, FILO_IN = 0.01725;
float filo_mat(vec2 p, float mat) { return h_step(abs(T(sAux, p, FG_SZ).a * 255.0 - mat), 0.5); }
vec2 filo_medio(vec2 h, float mat, vec3 N, vec3 L) {      
	float nr = length(L.xy) + 1e-4; vec2 d = vec2(L.x, -L.y) / nr; float s = 0, nm = N.x * d.x - N.y * d.y;
	 for (int k = 1; k <= 12; ++k) s += (13.0 - k) * filo_mat(floor(h + 0.5 + (d + vec2(-d.y, d.x) * (fmod(k, 2.0) - 0.5) * 0.9) * (k * FILO_W / 12.0)), mat);      
	float r = (1.0 - s / 78.0) * (0.35 + 0.65 * saturate(nm + 0.35));
	return vec2(r, FILO_IN * h_pow(saturate(0.6 + 0.4 * nm), 1.5) * saturate(nr)); }
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, vec3 amb) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (cSun.w > 0.5 && h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = amb + top_light(N, amb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.25) / 1.25);
	vec2 fm = filo_medio(h, mat, N, L);      
	E += (diff + fm.y * 4.0) * 0.55 * RIM_COL * HORA + fm.x * FILO_E * 2.3 * FILO_COL * HORA;
	spec += fm.y * 4.0 * 0.55 * 2.0 * RIM_COL * HORA + fm.x * fm.x * FILO_S * 1.2 * FILO_COL * HORA;
	int nl = int(cSun.w);
	if (nl > 0) {
		
		vec3 cen = vec3(0.0); float tot = 0;
		 for (int j = 0; j < nl; ++j) { cen += vec3(LZ(j).xy, 45.0) * LZ(j).z; tot += LZ(j).z; }
		cen /= max(tot, 1e-4);
		vec3 vc = vec3(cen.x - X, -(cen.y - Y), cen.z - Z);
		float rc = rim_side(h, mat, N, normalize(vc), 3.2);
		 for (int i = 0; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z);
			float d = length(v) + 1e-4; vec3 Lv = v / d;
			float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
			float df = saturate((h_dot(N, Lv) + 0.25) / 1.25);
			float k = att * LZ(i).z;
			E += (df + rc) * k * lcol(i);
			spec += rc * k * 0.12 * lcol(i);
		}
	}
	return alb * E + spec;
}
vec3 shade_prop(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), 4.0), own_pt(h - vec2(3, 0), 4.0), own_pt(h + vec2(0, 3), 4.0), own_pt(h - vec2(0, 3), 4.0));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), 4.0), own_pt(h - vec2(2, 2), 4.0), own_pt(h + vec2(2, -2), 4.0), own_pt(h - vec2(2, -2), 4.0));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, 4.0);      
	vec3 E = AMB_PROPS, spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.35) / 1.35);
	float r = rim_side(h, 4.0, N, L, 2.4) * 1.6;
	E += (diff + r) * 0.55 * SUN_PROPS_COL * HORA;
	spec += r * 0.55 * 0.08 * SUN_PROPS_COL * HORA;
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {        
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z_FENCE - Z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;
		float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float df = saturate((h_dot(N, Lv) + 0.35) / 1.35);
		E += df * att * LZ(i).z * 1.4 * FONDO * lcol(i);
	}
	return alb * E + spec;
}


vec3 fx_glow(vec2 h, float X, float Y, float fxa) {
	vec3 o = vec3(0.0);
	
	if (h.x >= cFxBox.x - 24 && h.x <= cFxBox.z + 24 && h.y >= cFxBox.y - 24 && h.y <= cFxBox.w + 24) {
		vec3 acc = vec3(0.0); float wsum = 0;
		 for (int k = 0; k < 12; ++k) {
			float odd = fmod(float(k), 2.0); float a = k * 0.5235988 + odd * 0.26; float r = odd > 0.5 ? 13.0 : 6.0;
			vec2 q = h + vec2(cos(a), sin(a)) * r;
			vec4 au = T(sAux, q, FG_SZ);
			if (abs(au.a * 255.0 - 5.0) < 0.5) {
				vec4 f = T(sFg, q, FG_SZ); vec3 l = lin(f.rgb / max(f.a, 1e-3)) * f.a * f.a;
				float g = h_dot(l, vec3(1, 1, 1)) / 3.0; acc += max(g + (l - g) * 1.6, 0.0);
			}
			wsum += 1.0;
		}
		o += acc / wsum * 0.7;
	}
	
	int nl = int(cSun.w); float ownc = 0;
	 for (int i = 0; i < nl; ++i) {
		ownc = max(ownc, LC(i).w);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y);
		 if (d2 < 120000.0) { float E = LZ(i).w * cGlowCol.w;
		o += E * (0.9 * exp(-d2 / (2.0 * 900.0)) / (6.2831853 * 900.0) + 0.5 * exp(-d2 / (2.0 * 4900.0)) / (6.2831853 * 4900.0)) * (LC(i).w > 0.5 ? LC(i).rgb : cGlowCol.rgb); }
	}
	return o * (1.0 - h_mix(0.75, 1.0, saturate(ownc)) * fxa) * cPool.y;      
}

vec3 tonemap_hue(vec3 c) {
	float m = max(c.r, max(c.g, c.b));
	float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m;
	return c * (m2 / max(m, 1e-6));
}


vec4 main_ps(vec2 vpos) {
	float hx = vpos.x, hy = vpos.y;
	float X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	float vis = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r;
	float fade = h_pow(cScroll2.y, 2.2);

	
	vec2 us = vec2(hx + 4.0 * cScroll.x, h_clamp(hy + 4.0 * cScroll.y, 0.0, 895.0));
	vec3 c = lin(T(sSky, us, SKY_SZ).rgb);
	
	c = sun_sky(c, X, Y);
	
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	if (us2.y < 200.0) { vec4 st = T(sStrip, us2, STRIP_SZ); c = c * (1.0 - st.a) + lin(st.rgb) * st.a; }
	
	vec4 fl = T(sFloor, us2, S2_SZ);
	if (fl.a > 0.0) {
		vec3 alb = lin(fl.rgb);
		vec3 col = alb;
		if (cSun.w > 0) {
			vec3 n = T(sFloorN, us2, S2_SZ).rgb * 2.0 - 1.0;
			col += apply_bg_light(alb, n, vec3(X, GROUND_Y, D0 * (1.0 - 1.0 / max(rd.y, 0.3))), 0.25);
		}
		c = c * (1.0 - fl.a) + col * fl.a;
	}
	
	vec2 up = plane_uv(hx, hy);
	vec4 pl = T(sPlane, up, S2_SZ);
	vec3 plc = lin(pl.rgb) * pl.a;
	if (pl.a > 0.0 && cSun.w > 0) {
		vec4 nd = T(sPlaneND, up, S2_SZ);
		plc += apply_bg_light(lin(pl.rgb), nd.rgb * 2.0 - 1.0, vec3(X, Y, Z_PLANE + (nd.a - 0.5) * 140.0), 0.8) * pl.a;
	}
	float gcore = glint_core(hx, hy, X, Y);
	plc += gcore * vec3(1.0, 0.86, 0.66);
	
	
	
	vec2 gb = textureLod(sGlow, vec2((hx + 0.5) * 0.25 / GQ_SZ.x, (hy + 0.5) * 0.25 / GQ_SZ.y), float(0)).rg;      
	float glow = gb.r * 0.9 + gb.g * 0.6;
	plc += glow * vec3(1.0, 0.70, 0.42);
	c = c * (1.0 - pl.a) + plc;
	
	vec2 uf = vec2(hx + 4.0 * cScroll.w, hy + 4.0 * cScroll2.x);
	if (uf.x >= 0 && uf.y >= 0 && uf.x < FENCE_SZ.x && uf.y < FENCE_SZ.y) {
		vec4 fe = T(sFence, uf, FENCE_SZ);
		if (fe.a > 0.0) {
			vec3 alb = lin(fe.rgb), col = alb;
			if (cSun.w > 0) col += apply_bg_light(alb, T(sFenceN, uf, FENCE_SZ).rgb * 2.0 - 1.0, vec3(X, Y, Z_FENCE), 0.3);
			c = c * (1.0 - fe.a) + col * fe.a;
		}
	}
	c *= fade;

	
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ);
	vec4 ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float a = fg.a;
	vec3 alb = a > 0.0 ? lin(saturate(fg.rgb / max(a, 1e-3))) : vec3(0.0);
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	if (mat == 4.0 && a > 0.0) c = c * (1.0 - a) + shade_prop(alb, N, (ax.b - 0.5) * 30.0, X, Y, h) * a;
	
	if (Y >= 780.0) {
		float g = exp(-(Y - 780.0) / 260.0) * exp(-sq((X - cSun.x) / 380.0)) * 0.22 * (mat == 4.0 && a > 0.0 ? saturate((Y - 780.0) / 60.0) : 1.0);
		c += g * (0.2 + h_dot(c, LUM)) * SUN_COL;
	}
	if (cPool.x > 0.0) {
		float dx = abs(X - cMisc.w), dy = abs(Y - (GROUND_Y + 10.0));
		float hw = 201.6 * sqrt(saturate(1.0 - sq(min(dy, 38.4) / 38.4)));
		float gx = saturate(0.5 + (201.6 - dx) / (2.5 * 26.0)), gy = saturate(0.5 + (38.4 - dy) / (2.5 * 26.0));
		float gg = gx * gy * gx * gy * (3.0 - 2.0 * gx) * (3.0 - 2.0 * gy);
		vec3 c0 = c; float I = cPool.x, k = saturate(gg * min(I, 1.5) / 1.5), lf = h_dot(c, LUM);
		c = c * (1.0 - 0.6 * k) + lf * 0.36 * k;
		vec3 pc = vec3(0.0); float pw = 0; int npl = int(cSun.w);
		 for (int q = 0; q < npl; ++q) { pc += lcol(q) * LZ(q).z; pw += LZ(q).z; }
		c += gg * (pw > 0.0 ? pc / pw : HADO_BLUE) * min(I, 3.0) * (0.08 + 0.8 * lf); c = h_mix(c0, c, FONDO);
	}
	float fxa = 0;
	if ((mat == 2.0 || mat == 3.0) && a > 0.0) {
		vec3 amb = mat == 2.0 ? cAmb0.rgb : cAmb1.rgb;
		float som = ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0 ? 1.0 : 0.0, tapa = h_mix(1.0 - a, h_pow(saturate(1.0 - a), 2.2), som);      
		vec3 cuerpo = shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, amb); cuerpo = h_mix(cuerpo, alb, som); c = c * tapa + cuerpo * (1.0 - tapa);
	}
	if (mat == 5.0 && a > 0.0) { c = c * (1.0 - a) + alb * a; fxa = a; }
	if (cSun.w > 0) c += fx_glow(h, X, Y, fxa) * ((mat == 2.0 || mat == 3.0 || mat == 5.0) && a > 0.0 ? 1.0 : FONDO);
	c += sun_flare(X, Y, vis);
	if (mat != 1.0) c += lens_flares(X, Y, vis) * (1.0 - 0.6 * (mat == 2.0 || mat == 3.0 ? a : 0.0));      
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a * T(sFg, hh - n, FG_SZ).a); }      
		}
	}
	if (mat == 1.0 && a > 0.0) o = o * (1.0 - a) + fg.rgb;      
	if (cPool.z == 1.0) o = vec3(mat / 6.0, a, 0);            
	return vec4(o, 1.0);
}


vec4 sunvis_ps(vec2 vpos) {
	float acc = 0, wsum = 0;
	vec2 s = vec2(cSun.x / 1.25, (cSun.y + 20.0) / 1.25);      
	float rh = SUN_R / 1.25;
	 for (int j = 0; j < 10; ++j)  for (int i = 0; i < 10; ++i) {
		vec2 o = (vec2(i, j) + 0.5) / 10.0 * 2.0 - 1.0;
		vec2 p = s + o * (rh + 2.0);
		float d = length(o * (rh + 2.0)) * 1.25;
		float w = saturate((SUN_R - d) / 2.0 + 0.5);
		if (w <= 0) continue;
		float onscreen = (p.y >= 0 && p.y < 896) ? 1.0 : 0.0;      
		acc += w * onscreen * (1.0 - front_alpha(p.x, p.y));
		wsum += w;
	}
	return vec4(acc / max(wsum, 1e-3), 0, 0, 1);
}


vec4 glint_ps(vec2 vpos) { return vec4(glint_core(vpos.x, vpos.y, vpos.x * 1.25, vpos.y * 1.25 - 20.0), 0, 0, 1); }

vec4 glq_ps(vec2 vpos) { vec2 P = floor(vpos) * 4.0; float a = 0;  for (int i = 0; i < 4; ++i) a += textureLod(sBlurIn, ((P + vec2((i % 2) != 0 ? 3.0 : 1.0, i > 1 ? 3.0 : 1.0)) / vec2(2048, 1024)), float(0)).r; return vec4(a * 0.25, a * 0.25, 0, 1); }
vec2 glq(vec2 vpos, vec2 dir) { vec2 P = floor(vpos) + 0.5; float a6 = 0, w6 = 0, a18 = 0, w18 = 0;
	 for (int i = -9; i <= 9; ++i) { float d = i * 4.0; vec2 v = textureLod(sBlurIn, (h_clamp(P + dir * i, 0.5, vec2(383.5, 223.5)) / GQ_SZ), float(0)).rg;
		float k18 = exp(-d * d / (2.0 * (14.4 * 14.4 - 1.5))); a18 += v.g * k18; w18 += k18; if (abs(d) <= 16.0) { float k6 = exp(-d * d / (2.0 * (4.8 * 4.8 - 1.5))); a6 += v.r * k6; w6 += k6; } }
	return vec2(a6 / w6, a18 / w18); }
vec4 glqh_ps(vec2 vpos) { return vec4(glq(vpos, vec2(1, 0)), 0, 1); }
vec4 glqv_ps(vec2 vpos) { return vec4(glq(vpos, vec2(0, 1)), 0, 1); }




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_guile_fast_main_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sSky;
uniform sampler2D sStrip;
uniform sampler2D sFloor;
uniform sampler2D sFloorN;
uniform sampler2D sPlane;
uniform sampler2D sPlaneND;
uniform sampler2D sPlaneG1;
uniform sampler2D sPlaneG2;
uniform sampler2D sFence;
uniform sampler2D sFenceN;
uniform sampler2D sSunVis;
uniform sampler2D sGlow;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cScroll uC[0]
#define cScroll2 uC[1]
#define cSun uC[2]
#define cFxBox uC[3]
#define cAmb0 uC[4]
#define cAmb1 uC[5]
#define cMisc uC[6]
#define cPool uC[7]
#define cGlowCol uC[8]
#define cFlare uC[9]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;







   
   
   
   
   
   


   
   
  
  

  
  
  

  
  
  
  
  
  
  
  
  
  
 
 
 
 

const vec2 SKY_SZ = vec2(2452, 896);
const vec2 S2_SZ = vec2(3412, 896);
const vec2 STRIP_SZ = vec2(3412, 200);
const vec2 FENCE_SZ = vec2(576, 576);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512), GQ_SZ = vec2(512, 256);
const float GROUND_Y = 982.0;
const float D0 = 900.0;
const float Z_PLANE = -295.832;      
const float Z_FENCE = -73.5017;      
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 lcol(int i) { return LC(i).w > 0.5 ? LC(i).rgb : HADO_BLUE; }
const vec3 SUN_COL = vec3(1.0, 0.62, 0.30);
const float SUN_R = 30.0;
const float FIELD_RANGE = 12.0;

const vec3 SUN_DIR = vec3(0.62, 0.22, -0.75);
const vec3 RIM_COL = vec3(1.0, 0.50, 0.14);
#define HORA max(vec3(0.0), 1.0 + vec3(cSun.z, cPool.w, cFlare.w))      

const vec3 AMB_PROPS = vec3(0.36, 0.30, 0.42);
const vec3 SUN_PROPS_COL = vec3(1.0, 0.6, 0.3);

const float FONDO = 0.800;      
vec3 lin(vec3 c) { return c * c; }
vec3 srgb(vec3 c) { return sqrt(max(c, vec3(0.0))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec2 plane_uv(float hx, float hy) {
	float u = hx + cMisc.y, v = hy + 4.0 * cScroll.z;
	
	float k = cScroll2.w;
	float s = (T(sPlaneG2, vec2(u, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	float u1 = u + s * k;
	s = (T(sPlaneG2, vec2(u1, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	return vec2(u + s * k, v);
}
float front_alpha(float hx, float hy) {      
	vec2 rd = rowdata(hy);
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	float sa = us2.y < 200.0 ? T(sStrip, us2, STRIP_SZ).a : 0.0;
	float pa = T(sPlane, plane_uv(hx, hy), S2_SZ).a;
	return 1.0 - (1.0 - sa) * (1.0 - pa);
}


void bg_light(inout vec3 E, inout vec3 Sp, vec3 n, vec3 P, float spec) {
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {
		vec3 v = vec3(LZ(i).x - P.x, -(LZ(i).y - P.y), 45.0 - P.z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;  if (d < 760.0) {
		float att = 1.0 / (1.0 + sq(d / 320.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float ndl = saturate((h_dot(n, Lv) + 0.15) / 1.15);
		float k = att * LZ(i).z * 1.4;
		E += ndl * k * lcol(i);
		if (spec > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); Sp += h_pow(saturate(h_dot(n, H)), 24.0) * k * spec * lcol(i); } }
	}
}
vec3 apply_bg_light(vec3 alb, vec3 n, vec3 P, float spec) {
	vec3 E = vec3(0.0), Sp = vec3(0.0); bg_light(E, Sp, n, P, spec);
	return (alb * E + Sp * (0.3 + alb)) * FONDO;
}


float glint_core(float hx, float hy, float X, float Y) {
	vec2 uv = plane_uv(hx, hy);
	vec4 g1 = T(sPlaneG1, uv, S2_SZ), g2 = T(sPlaneG2, uv, S2_SZ);
	float a = T(sPlane, uv, S2_SZ).a;
	if (a <= 0.0 || (g1.a <= 0.01 && g2.r <= 0.01)) return 0.0;
	vec3 N = normalize(g1.rgb * 2.0 - 1.0);
	vec3 V = normalize(vec3(960.0 - X, -(540.0 - Y), 2400.0));
	vec3 H = normalize(V + normalize(vec3(0.8, 0.3, 0.3)));
	float nh = h_pow(saturate(h_dot(N, H)), 60.0);
	float t = saturate((nh - 0.22) / (0.85 - 0.22));
	float g = g1.a * t * t * (3.0 - 2.0 * t) * 5.0;
	float ds = g2.g - cMisc.x;
	float prof = exp(-sq(ds / 0.035)) + 0.55 * exp(-max(-ds, 0.0) / 0.16) * (ds < 0.0 ? 1.0 : 0.0);
	return (g + g2.r * prof * 3.2) * a;
}


vec3 sun_sky(vec3 c, float X, float Y) {
	float d = length(vec2(X, Y) - cSun.xy);
	float disc = saturate((SUN_R - d) / 2.0 + 0.5);
	float halo = 0.8 * exp(-sq(d / (SUN_R * 2.0))) + 0.25 * exp(-sq(d / (SUN_R * 6.0))) + 0.08 * exp(-sq(d / (SUN_R * 14.0)));
	c = c * (1.0 - disc) + disc * vec3(1.0, 0.93, 0.78) * 6.0;
	return c + halo * SUN_COL * 1.1;
}
float blurdisc(float d, float s) {           
	if (s < SUN_R * 0.5) return saturate(0.5 - (d - SUN_R) / (2.5 * s));
	return (1.0 - exp(-SUN_R * SUN_R / (2.0 * s * s))) * exp(-d * d / (2.0 * s * s + SUN_R * SUN_R));
}
vec3 sun_flare(float X, float Y, float vis) {
	if (vis <= 0.002) return vec3(0.0);
	vec2 p = vec2(X, Y), s = cSun.xy; float d = length(p - s);
	vec3 o = (blurdisc(d, 8.0) * 2.5 + blurdisc(d, 30.0) * 5.0 + blurdisc(d, 90.0) * 16.0) * vis * SUN_COL * 0.9;
	float dy = Y - s.y;
	if (abs(dy) <= 30.0) o += exp(-sq(dy / 7.0)) * exp(-abs(X - s.x) / 420.0) * 0.55 * vis * vec3(1.0, 0.55, 0.35);
	float star = 0;
	 for (int k = 0; k < 3; ++k) {
		float a = k * 1.0471976; vec2 dir = vec2(cos(a), -sin(a)); vec2 q = p - s;
		float t = h_dot(q, dir), w = h_dot(q, vec2(-dir.y, dir.x));
		if (abs(t) < 260.0 && abs(w) < 260.0) star += exp(-abs(t) / 70.0) * 0.75 * exp(-w * w / (2.0 * 2.4 * 2.4));
	}
	o += star * 1.2 * vis * vec3(1.0, 0.8, 0.55);
	return o;
}




float hexdist(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 lens_flares(float X, float Y, float vis) {
	if (cFlare.x <= 0.0) return vec3(0.0);
	vec2 s = cSun.xy, c = vec2(960.0, 540.0), p = vec2(X, Y);
	vec2 outv = max(vec2(0, 0) - s, s - vec2(1920.0, 1080.0)); float dout = length(max(outv, 0.0));
	
	
	float I = cFlare.x * max(vis, 0.6 * saturate(dout / 150.0)) * exp(-dout / max(cFlare.z, 1.0));
	if (I <= 0.002) return vec3(0.0);
	
	vec3 o = vec3(0.0); vec2 q;
	q = p - (s + (c - s) * 0.42);  if (cFlare.y > 0.5 && h_dot(q, q) < 1549.0) o += saturate((34.0 - hexdist(q)) / 6.12000) * (0.55 + 0.45 * saturate(hexdist(q) / 34.0)) * 0.0700 * vec3(1.00, 0.62, 0.30);
	q = p - (s + (c - s) * 0.62);  if (cFlare.y > 1.5 && h_dot(q, q) < 4900.0) o += saturate((70.0 - length(q)) / 24.50000) * 0.0350 * vec3(0.95, 0.45, 0.25);
	q = p - (s + (c - s) * 0.86);  if (cFlare.y > 2.5 && h_dot(q, q) < 648.6) o += saturate((22.0 - hexdist(q)) / 3.96000) * (0.55 + 0.45 * saturate(hexdist(q) / 22.0)) * 0.0800 * vec3(1.00, 0.78, 0.45);
	q = p - (s + (c - s) * 1.18);  if (cFlare.y > 3.5 && h_dot(q, q) < 3623.4) o += saturate((52.0 - hexdist(q)) / 9.36000) * (0.55 + 0.45 * saturate(hexdist(q) / 52.0)) * 0.0500 * vec3(0.75, 0.50, 0.70);
	q = p - (s + (c - s) * 1.36);  if (cFlare.y > 4.5 && h_dot(q, q) < 20880.0) o += exp(-sq((length(q) - 120.0) / 7.20000)) * 0.0350 * vec3(1.00, 0.60, 0.35);
	q = p - (s + (c - s) * 1.55);  if (cFlare.y > 5.5 && h_dot(q, q) < 256.0) o += saturate((16.0 - length(q)) / 5.60000) * 0.0900 * vec3(1.00, 0.85, 0.55);
	q = p - (s + (c - s) * 1.78);  if (cFlare.y > 6.5 && h_dot(q, q) < 10854.0) o += saturate((90.0 - hexdist(q)) / 16.20000) * (0.55 + 0.45 * saturate(hexdist(q) / 90.0)) * 0.0300 * vec3(0.60, 0.45, 0.75);
	q = p - (s + (c - s) * 2.05);  if (cFlare.y > 7.5 && h_dot(q, q) < 1600.0) o += saturate((40.0 - length(q)) / 14.00000) * 0.0450 * vec3(1.00, 0.55, 0.30);
	
	float dy = Y - s.y;  if (abs(dy) < 32.0) o += exp(-sq(dy / 10.0)) * exp(-abs(X - s.x) / 650.0) * 0.10 * vec3(1.0, 0.6, 0.35);
	return o * I;
}





float own_pt(vec2 h, float mat) {
	vec4 a = T(sAux, h, FG_SZ);
	return abs(a.a * 255.0 - mat) < 0.5 ? T(sFg, h, FG_SZ).a : 0.0;
}
float own_alpha(vec2 p, float mat) {      
	vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y);
}
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm;
	vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0);
	if (outside <= 0.0) return 0.0;
	
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float nmap = N.x * dx + (-N.y) * dy;                       
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * nmap);    
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return max(1.0 - amb, 0.0) * cTopA.w * smoothstep(cTopU.w, cTopW.x, nu) + cTopA.rgb * saturate(nu);
}


const vec3 FILO_COL = vec3(1.0, 0.66, 0.30);
const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500, FILO_IN = 0.01725;
float filo_mat(vec2 p, float mat) { return h_step(abs(T(sAux, p, FG_SZ).a * 255.0 - mat), 0.5); }
vec2 filo_medio(vec2 h, float mat, vec3 N, vec3 L) {      
	float nr = length(L.xy) + 1e-4; vec2 d = vec2(L.x, -L.y) / nr; float s = 0, nm = N.x * d.x - N.y * d.y;
	 for (int k = 1; k <= 12; ++k) s += (13.0 - k) * filo_mat(floor(h + 0.5 + (d + vec2(-d.y, d.x) * (fmod(k, 2.0) - 0.5) * 0.9) * (k * FILO_W / 12.0)), mat);      
	float r = (1.0 - s / 78.0) * (0.35 + 0.65 * saturate(nm + 0.35));
	return vec2(r, FILO_IN * h_pow(saturate(0.6 + 0.4 * nm), 1.5) * saturate(nr)); }
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, vec3 amb) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (cSun.w > 0.5 && h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = amb + top_light(N, amb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.25) / 1.25);
	vec2 fm = filo_medio(h, mat, N, L);      
	E += (diff + fm.y * 4.0) * 0.55 * RIM_COL * HORA + fm.x * FILO_E * 2.3 * FILO_COL * HORA;
	spec += fm.y * 4.0 * 0.55 * 2.0 * RIM_COL * HORA + fm.x * fm.x * FILO_S * 1.2 * FILO_COL * HORA;
	int nl = int(cSun.w);
	if (nl > 0) {
		
		vec3 cen = vec3(0.0); float tot = 0;
		 for (int j = 0; j < nl; ++j) { cen += vec3(LZ(j).xy, 45.0) * LZ(j).z; tot += LZ(j).z; }
		cen /= max(tot, 1e-4);
		vec3 vc = vec3(cen.x - X, -(cen.y - Y), cen.z - Z);
		float rc = rim_side(h, mat, N, normalize(vc), 3.2);
		 for (int i = 0; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z);
			float d = length(v) + 1e-4; vec3 Lv = v / d;
			float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
			float df = saturate((h_dot(N, Lv) + 0.25) / 1.25);
			float k = att * LZ(i).z;
			E += (df + rc) * k * lcol(i);
			spec += rc * k * 0.12 * lcol(i);
		}
	}
	return alb * E + spec;
}
vec3 shade_prop(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), 4.0), own_pt(h - vec2(3, 0), 4.0), own_pt(h + vec2(0, 3), 4.0), own_pt(h - vec2(0, 3), 4.0));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), 4.0), own_pt(h - vec2(2, 2), 4.0), own_pt(h + vec2(2, -2), 4.0), own_pt(h - vec2(2, -2), 4.0));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, 4.0);      
	vec3 E = AMB_PROPS, spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.35) / 1.35);
	float r = rim_side(h, 4.0, N, L, 2.4) * 1.6;
	E += (diff + r) * 0.55 * SUN_PROPS_COL * HORA;
	spec += r * 0.55 * 0.08 * SUN_PROPS_COL * HORA;
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {        
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z_FENCE - Z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;
		float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float df = saturate((h_dot(N, Lv) + 0.35) / 1.35);
		E += df * att * LZ(i).z * 1.4 * FONDO * lcol(i);
	}
	return alb * E + spec;
}


vec3 fx_glow(vec2 h, float X, float Y, float fxa) {
	vec3 o = vec3(0.0);
	
	if (h.x >= cFxBox.x - 24 && h.x <= cFxBox.z + 24 && h.y >= cFxBox.y - 24 && h.y <= cFxBox.w + 24) {
		vec3 acc = vec3(0.0); float wsum = 0;
		 for (int k = 0; k < 12; ++k) {
			float odd = fmod(float(k), 2.0); float a = k * 0.5235988 + odd * 0.26; float r = odd > 0.5 ? 13.0 : 6.0;
			vec2 q = h + vec2(cos(a), sin(a)) * r;
			vec4 au = T(sAux, q, FG_SZ);
			if (abs(au.a * 255.0 - 5.0) < 0.5) {
				vec4 f = T(sFg, q, FG_SZ); vec3 l = lin(f.rgb / max(f.a, 1e-3)) * f.a * f.a;
				float g = h_dot(l, vec3(1, 1, 1)) / 3.0; acc += max(g + (l - g) * 1.6, 0.0);
			}
			wsum += 1.0;
		}
		o += acc / wsum * 0.7;
	}
	
	int nl = int(cSun.w); float ownc = 0;
	 for (int i = 0; i < nl; ++i) {
		ownc = max(ownc, LC(i).w);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y);
		 if (d2 < 120000.0) { float E = LZ(i).w * cGlowCol.w;
		o += E * (0.9 * exp(-d2 / (2.0 * 900.0)) / (6.2831853 * 900.0) + 0.5 * exp(-d2 / (2.0 * 4900.0)) / (6.2831853 * 4900.0)) * (LC(i).w > 0.5 ? LC(i).rgb : cGlowCol.rgb); }
	}
	return o * (1.0 - h_mix(0.75, 1.0, saturate(ownc)) * fxa) * cPool.y;      
}

vec3 tonemap_hue(vec3 c) {
	float m = max(c.r, max(c.g, c.b));
	float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m;
	return c * (m2 / max(m, 1e-6));
}


vec4 main_ps(vec2 vpos) {
	float hx = vpos.x, hy = vpos.y;
	float X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	float vis = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r;
	float fade = h_pow(cScroll2.y, 2.2);

	
	vec2 us = vec2(hx + 4.0 * cScroll.x, h_clamp(hy + 4.0 * cScroll.y, 0.0, 895.0));
	vec3 c = lin(T(sSky, us, SKY_SZ).rgb);
	
	c = sun_sky(c, X, Y);
	
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	if (us2.y < 200.0) { vec4 st = T(sStrip, us2, STRIP_SZ); c = c * (1.0 - st.a) + lin(st.rgb) * st.a; }
	
	vec4 fl = T(sFloor, us2, S2_SZ);
	if (fl.a > 0.0) {
		vec3 alb = lin(fl.rgb);
		vec3 col = alb;
		if (cSun.w > 0) {
			vec3 n = T(sFloorN, us2, S2_SZ).rgb * 2.0 - 1.0;
			col += apply_bg_light(alb, n, vec3(X, GROUND_Y, D0 * (1.0 - 1.0 / max(rd.y, 0.3))), 0.25);
		}
		c = c * (1.0 - fl.a) + col * fl.a;
	}
	
	vec2 up = plane_uv(hx, hy);
	vec4 pl = T(sPlane, up, S2_SZ);
	vec3 plc = lin(pl.rgb) * pl.a;
	if (pl.a > 0.0 && cSun.w > 0) {
		vec4 nd = T(sPlaneND, up, S2_SZ);
		plc += apply_bg_light(lin(pl.rgb), nd.rgb * 2.0 - 1.0, vec3(X, Y, Z_PLANE + (nd.a - 0.5) * 140.0), 0.8) * pl.a;
	}
	float gcore = glint_core(hx, hy, X, Y);
	plc += gcore * vec3(1.0, 0.86, 0.66);
	
	
	
	vec2 gb = textureLod(sGlow, vec2((hx + 0.5) * 0.25 / GQ_SZ.x, (hy + 0.5) * 0.25 / GQ_SZ.y), float(0)).rg;      
	float glow = gb.r * 0.9 + gb.g * 0.6;
	plc += glow * vec3(1.0, 0.70, 0.42);
	c = c * (1.0 - pl.a) + plc;
	
	vec2 uf = vec2(hx + 4.0 * cScroll.w, hy + 4.0 * cScroll2.x);
	if (uf.x >= 0 && uf.y >= 0 && uf.x < FENCE_SZ.x && uf.y < FENCE_SZ.y) {
		vec4 fe = T(sFence, uf, FENCE_SZ);
		if (fe.a > 0.0) {
			vec3 alb = lin(fe.rgb), col = alb;
			if (cSun.w > 0) col += apply_bg_light(alb, T(sFenceN, uf, FENCE_SZ).rgb * 2.0 - 1.0, vec3(X, Y, Z_FENCE), 0.3);
			c = c * (1.0 - fe.a) + col * fe.a;
		}
	}
	c *= fade;

	
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ);
	vec4 ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float a = fg.a;
	vec3 alb = a > 0.0 ? lin(saturate(fg.rgb / max(a, 1e-3))) : vec3(0.0);
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	if (mat == 4.0 && a > 0.0) c = c * (1.0 - a) + shade_prop(alb, N, (ax.b - 0.5) * 30.0, X, Y, h) * a;
	
	if (Y >= 780.0) {
		float g = exp(-(Y - 780.0) / 260.0) * exp(-sq((X - cSun.x) / 380.0)) * 0.22 * (mat == 4.0 && a > 0.0 ? saturate((Y - 780.0) / 60.0) : 1.0);
		c += g * (0.2 + h_dot(c, LUM)) * SUN_COL;
	}
	if (cPool.x > 0.0) {
		float dx = abs(X - cMisc.w), dy = abs(Y - (GROUND_Y + 10.0));
		float hw = 201.6 * sqrt(saturate(1.0 - sq(min(dy, 38.4) / 38.4)));
		float gx = saturate(0.5 + (201.6 - dx) / (2.5 * 26.0)), gy = saturate(0.5 + (38.4 - dy) / (2.5 * 26.0));
		float gg = gx * gy * gx * gy * (3.0 - 2.0 * gx) * (3.0 - 2.0 * gy);
		vec3 c0 = c; float I = cPool.x, k = saturate(gg * min(I, 1.5) / 1.5), lf = h_dot(c, LUM);
		c = c * (1.0 - 0.6 * k) + lf * 0.36 * k;
		vec3 pc = vec3(0.0); float pw = 0; int npl = int(cSun.w);
		 for (int q = 0; q < npl; ++q) { pc += lcol(q) * LZ(q).z; pw += LZ(q).z; }
		c += gg * (pw > 0.0 ? pc / pw : HADO_BLUE) * min(I, 3.0) * (0.08 + 0.8 * lf); c = h_mix(c0, c, FONDO);
	}
	float fxa = 0;
	if ((mat == 2.0 || mat == 3.0) && a > 0.0) {
		vec3 amb = mat == 2.0 ? cAmb0.rgb : cAmb1.rgb;
		float som = ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0 ? 1.0 : 0.0, tapa = h_mix(1.0 - a, h_pow(saturate(1.0 - a), 2.2), som);      
		vec3 cuerpo = shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, amb); cuerpo = h_mix(cuerpo, alb, som); c = c * tapa + cuerpo * (1.0 - tapa);
	}
	if (mat == 5.0 && a > 0.0) { c = c * (1.0 - a) + alb * a; fxa = a; }
	if (cSun.w > 0) c += fx_glow(h, X, Y, fxa) * ((mat == 2.0 || mat == 3.0 || mat == 5.0) && a > 0.0 ? 1.0 : FONDO);
	c += sun_flare(X, Y, vis);
	if (mat != 1.0) c += lens_flares(X, Y, vis) * (1.0 - 0.6 * (mat == 2.0 || mat == 3.0 ? a : 0.0));      
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a * T(sFg, hh - n, FG_SZ).a); }      
		}
	}
	if (mat == 1.0 && a > 0.0) o = o * (1.0 - a) + fg.rgb;      
	if (cPool.z == 1.0) o = vec3(mat / 6.0, a, 0);            
	return vec4(o, 1.0);
}


vec4 sunvis_ps(vec2 vpos) {
	float acc = 0, wsum = 0;
	vec2 s = vec2(cSun.x / 1.25, (cSun.y + 20.0) / 1.25);      
	float rh = SUN_R / 1.25;
	 for (int j = 0; j < 10; ++j)  for (int i = 0; i < 10; ++i) {
		vec2 o = (vec2(i, j) + 0.5) / 10.0 * 2.0 - 1.0;
		vec2 p = s + o * (rh + 2.0);
		float d = length(o * (rh + 2.0)) * 1.25;
		float w = saturate((SUN_R - d) / 2.0 + 0.5);
		if (w <= 0) continue;
		float onscreen = (p.y >= 0 && p.y < 896) ? 1.0 : 0.0;      
		acc += w * onscreen * (1.0 - front_alpha(p.x, p.y));
		wsum += w;
	}
	return vec4(acc / max(wsum, 1e-3), 0, 0, 1);
}


vec4 glint_ps(vec2 vpos) { return vec4(glint_core(vpos.x, vpos.y, vpos.x * 1.25, vpos.y * 1.25 - 20.0), 0, 0, 1); }

vec4 glq_ps(vec2 vpos) { vec2 P = floor(vpos) * 4.0; float a = 0;  for (int i = 0; i < 4; ++i) a += textureLod(sBlurIn, ((P + vec2((i % 2) != 0 ? 3.0 : 1.0, i > 1 ? 3.0 : 1.0)) / vec2(2048, 1024)), float(0)).r; return vec4(a * 0.25, a * 0.25, 0, 1); }
vec2 glq(vec2 vpos, vec2 dir) { vec2 P = floor(vpos) + 0.5; float a6 = 0, w6 = 0, a18 = 0, w18 = 0;
	 for (int i = -9; i <= 9; ++i) { float d = i * 4.0; vec2 v = textureLod(sBlurIn, (h_clamp(P + dir * i, 0.5, vec2(383.5, 223.5)) / GQ_SZ), float(0)).rg;
		float k18 = exp(-d * d / (2.0 * (14.4 * 14.4 - 1.5))); a18 += v.g * k18; w18 += k18; if (abs(d) <= 16.0) { float k6 = exp(-d * d / (2.0 * (4.8 * 4.8 - 1.5))); a6 += v.r * k6; w6 += k6; } }
	return vec2(a6 / w6, a18 / w18); }
vec4 glqh_ps(vec2 vpos) { return vec4(glq(vpos, vec2(1, 0)), 0, 1); }
vec4 glqv_ps(vec2 vpos) { return vec4(glq(vpos, vec2(0, 1)), 0, 1); }




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_guile_sunvis_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sSky;
uniform sampler2D sStrip;
uniform sampler2D sFloor;
uniform sampler2D sFloorN;
uniform sampler2D sPlane;
uniform sampler2D sPlaneND;
uniform sampler2D sPlaneG1;
uniform sampler2D sPlaneG2;
uniform sampler2D sFence;
uniform sampler2D sFenceN;
uniform sampler2D sSunVis;
uniform sampler2D sGlow;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cScroll uC[0]
#define cScroll2 uC[1]
#define cSun uC[2]
#define cFxBox uC[3]
#define cAmb0 uC[4]
#define cAmb1 uC[5]
#define cMisc uC[6]
#define cPool uC[7]
#define cGlowCol uC[8]
#define cFlare uC[9]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;







   
   
   
   
   
   


   
   
  
  

  
  
  

  
  
  
  
  
  
  
  
  
  
 
 
 
 

const vec2 SKY_SZ = vec2(2452, 896);
const vec2 S2_SZ = vec2(3412, 896);
const vec2 STRIP_SZ = vec2(3412, 200);
const vec2 FENCE_SZ = vec2(576, 576);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512), GQ_SZ = vec2(512, 256);
const float GROUND_Y = 982.0;
const float D0 = 900.0;
const float Z_PLANE = -295.832;      
const float Z_FENCE = -73.5017;      
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 lcol(int i) { return LC(i).w > 0.5 ? LC(i).rgb : HADO_BLUE; }
const vec3 SUN_COL = vec3(1.0, 0.62, 0.30);
const float SUN_R = 30.0;
const float FIELD_RANGE = 12.0;

const vec3 SUN_DIR = vec3(0.62, 0.22, -0.75);
const vec3 RIM_COL = vec3(1.0, 0.50, 0.14);
#define HORA max(vec3(0.0), 1.0 + vec3(cSun.z, cPool.w, cFlare.w))      

const vec3 AMB_PROPS = vec3(0.36, 0.30, 0.42);
const vec3 SUN_PROPS_COL = vec3(1.0, 0.6, 0.3);

const float FONDO = 0.800;      
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec2 plane_uv(float hx, float hy) {
	float u = hx + cMisc.y, v = hy + 4.0 * cScroll.z;
	
	float k = cScroll2.w;
	float s = (T(sPlaneG2, vec2(u, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	float u1 = u + s * k;
	s = (T(sPlaneG2, vec2(u1, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	return vec2(u + s * k, v);
}
float front_alpha(float hx, float hy) {      
	vec2 rd = rowdata(hy);
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	float sa = us2.y < 200.0 ? T(sStrip, us2, STRIP_SZ).a : 0.0;
	float pa = T(sPlane, plane_uv(hx, hy), S2_SZ).a;
	return 1.0 - (1.0 - sa) * (1.0 - pa);
}


void bg_light(inout vec3 E, inout vec3 Sp, vec3 n, vec3 P, float spec) {
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {
		vec3 v = vec3(LZ(i).x - P.x, -(LZ(i).y - P.y), 45.0 - P.z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;  if (d < 760.0) {
		float att = 1.0 / (1.0 + sq(d / 320.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float ndl = saturate((h_dot(n, Lv) + 0.15) / 1.15);
		float k = att * LZ(i).z * 1.4;
		E += ndl * k * lcol(i);
		if (spec > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); Sp += h_pow(saturate(h_dot(n, H)), 24.0) * k * spec * lcol(i); } }
	}
}
vec3 apply_bg_light(vec3 alb, vec3 n, vec3 P, float spec) {
	vec3 E = vec3(0.0), Sp = vec3(0.0); bg_light(E, Sp, n, P, spec);
	return (alb * E + Sp * (0.3 + alb)) * FONDO;
}


float glint_core(float hx, float hy, float X, float Y) {
	vec2 uv = plane_uv(hx, hy);
	vec4 g1 = T(sPlaneG1, uv, S2_SZ), g2 = T(sPlaneG2, uv, S2_SZ);
	float a = T(sPlane, uv, S2_SZ).a;
	if (a <= 0.0 || (g1.a <= 0.01 && g2.r <= 0.01)) return 0.0;
	vec3 N = normalize(g1.rgb * 2.0 - 1.0);
	vec3 V = normalize(vec3(960.0 - X, -(540.0 - Y), 2400.0));
	vec3 H = normalize(V + normalize(vec3(0.8, 0.3, 0.3)));
	float nh = h_pow(saturate(h_dot(N, H)), 60.0);
	float t = saturate((nh - 0.22) / (0.85 - 0.22));
	float g = g1.a * t * t * (3.0 - 2.0 * t) * 5.0;
	float ds = g2.g - cMisc.x;
	float prof = exp(-sq(ds / 0.035)) + 0.55 * exp(-max(-ds, 0.0) / 0.16) * (ds < 0.0 ? 1.0 : 0.0);
	return (g + g2.r * prof * 3.2) * a;
}


vec3 sun_sky(vec3 c, float X, float Y) {
	float d = length(vec2(X, Y) - cSun.xy);
	float disc = saturate((SUN_R - d) / 2.0 + 0.5);
	float halo = 0.8 * exp(-sq(d / (SUN_R * 2.0))) + 0.25 * exp(-sq(d / (SUN_R * 6.0))) + 0.08 * exp(-sq(d / (SUN_R * 14.0)));
	c = c * (1.0 - disc) + disc * vec3(1.0, 0.93, 0.78) * 6.0;
	return c + halo * SUN_COL * 1.1;
}
float blurdisc(float d, float s) {           
	if (s < SUN_R * 0.5) return saturate(0.5 - (d - SUN_R) / (2.5 * s));
	return (1.0 - exp(-SUN_R * SUN_R / (2.0 * s * s))) * exp(-d * d / (2.0 * s * s + SUN_R * SUN_R));
}
vec3 sun_flare(float X, float Y, float vis) {
	if (vis <= 0.002) return vec3(0.0);
	vec2 p = vec2(X, Y), s = cSun.xy; float d = length(p - s);
	vec3 o = (blurdisc(d, 8.0) * 2.5 + blurdisc(d, 30.0) * 5.0 + blurdisc(d, 90.0) * 16.0) * vis * SUN_COL * 0.9;
	float dy = Y - s.y;
	if (abs(dy) <= 30.0) o += exp(-sq(dy / 7.0)) * exp(-abs(X - s.x) / 420.0) * 0.55 * vis * vec3(1.0, 0.55, 0.35);
	float star = 0;
	 for (int k = 0; k < 3; ++k) {
		float a = k * 1.0471976; vec2 dir = vec2(cos(a), -sin(a)); vec2 q = p - s;
		float t = h_dot(q, dir), w = h_dot(q, vec2(-dir.y, dir.x));
		if (abs(t) < 260.0 && abs(w) < 260.0) star += exp(-abs(t) / 70.0) * 0.75 * exp(-w * w / (2.0 * 2.4 * 2.4));
	}
	o += star * 1.2 * vis * vec3(1.0, 0.8, 0.55);
	return o;
}




float hexdist(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 lens_flares(float X, float Y, float vis) {
	if (cFlare.x <= 0.0) return vec3(0.0);
	vec2 s = cSun.xy, c = vec2(960.0, 540.0), p = vec2(X, Y);
	vec2 outv = max(vec2(0, 0) - s, s - vec2(1920.0, 1080.0)); float dout = length(max(outv, 0.0));
	
	
	float I = cFlare.x * max(vis, 0.6 * saturate(dout / 150.0)) * exp(-dout / max(cFlare.z, 1.0));
	if (I <= 0.002) return vec3(0.0);
	
	vec3 o = vec3(0.0); vec2 q;
	q = p - (s + (c - s) * 0.42);  if (cFlare.y > 0.5 && h_dot(q, q) < 1549.0) o += saturate((34.0 - hexdist(q)) / 6.12000) * (0.55 + 0.45 * saturate(hexdist(q) / 34.0)) * 0.0700 * vec3(1.00, 0.62, 0.30);
	q = p - (s + (c - s) * 0.62);  if (cFlare.y > 1.5 && h_dot(q, q) < 4900.0) o += saturate((70.0 - length(q)) / 24.50000) * 0.0350 * vec3(0.95, 0.45, 0.25);
	q = p - (s + (c - s) * 0.86);  if (cFlare.y > 2.5 && h_dot(q, q) < 648.6) o += saturate((22.0 - hexdist(q)) / 3.96000) * (0.55 + 0.45 * saturate(hexdist(q) / 22.0)) * 0.0800 * vec3(1.00, 0.78, 0.45);
	q = p - (s + (c - s) * 1.18);  if (cFlare.y > 3.5 && h_dot(q, q) < 3623.4) o += saturate((52.0 - hexdist(q)) / 9.36000) * (0.55 + 0.45 * saturate(hexdist(q) / 52.0)) * 0.0500 * vec3(0.75, 0.50, 0.70);
	q = p - (s + (c - s) * 1.36);  if (cFlare.y > 4.5 && h_dot(q, q) < 20880.0) o += exp(-sq((length(q) - 120.0) / 7.20000)) * 0.0350 * vec3(1.00, 0.60, 0.35);
	q = p - (s + (c - s) * 1.55);  if (cFlare.y > 5.5 && h_dot(q, q) < 256.0) o += saturate((16.0 - length(q)) / 5.60000) * 0.0900 * vec3(1.00, 0.85, 0.55);
	q = p - (s + (c - s) * 1.78);  if (cFlare.y > 6.5 && h_dot(q, q) < 10854.0) o += saturate((90.0 - hexdist(q)) / 16.20000) * (0.55 + 0.45 * saturate(hexdist(q) / 90.0)) * 0.0300 * vec3(0.60, 0.45, 0.75);
	q = p - (s + (c - s) * 2.05);  if (cFlare.y > 7.5 && h_dot(q, q) < 1600.0) o += saturate((40.0 - length(q)) / 14.00000) * 0.0450 * vec3(1.00, 0.55, 0.30);
	
	float dy = Y - s.y;  if (abs(dy) < 32.0) o += exp(-sq(dy / 10.0)) * exp(-abs(X - s.x) / 650.0) * 0.10 * vec3(1.0, 0.6, 0.35);
	return o * I;
}





float own_pt(vec2 h, float mat) {
	vec4 a = T(sAux, h, FG_SZ);
	return abs(a.a * 255.0 - mat) < 0.5 ? T(sFg, h, FG_SZ).a : 0.0;
}
float own_alpha(vec2 p, float mat) {      
	vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y);
}
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm;
	vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0);
	if (outside <= 0.0) return 0.0;
	
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float nmap = N.x * dx + (-N.y) * dy;                       
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * nmap);    
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return max(1.0 - amb, 0.0) * cTopA.w * smoothstep(cTopU.w, cTopW.x, nu) + cTopA.rgb * saturate(nu);
}


const vec3 FILO_COL = vec3(1.0, 0.66, 0.30);
const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500, FILO_IN = 0.01725;
float filo_mat(vec2 p, float mat) { return h_step(abs(T(sAux, p, FG_SZ).a * 255.0 - mat), 0.5); }
vec2 filo_medio(vec2 h, float mat, vec3 N, vec3 L) {      
	float nr = length(L.xy) + 1e-4; vec2 d = vec2(L.x, -L.y) / nr; float s = 0, nm = N.x * d.x - N.y * d.y;
	 for (int k = 1; k <= 12; ++k) s += (13.0 - k) * filo_mat(floor(h + 0.5 + (d + vec2(-d.y, d.x) * (fmod(k, 2.0) - 0.5) * 0.9) * (k * FILO_W / 12.0)), mat);      
	float r = (1.0 - s / 78.0) * (0.35 + 0.65 * saturate(nm + 0.35));
	return vec2(r, FILO_IN * h_pow(saturate(0.6 + 0.4 * nm), 1.5) * saturate(nr)); }
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, vec3 amb) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (cSun.w > 0.5 && h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = amb + top_light(N, amb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.25) / 1.25);
	vec2 fm = filo_medio(h, mat, N, L);      
	E += (diff + fm.y * 4.0) * 0.55 * RIM_COL * HORA + fm.x * FILO_E * 2.3 * FILO_COL * HORA;
	spec += fm.y * 4.0 * 0.55 * 2.0 * RIM_COL * HORA + fm.x * fm.x * FILO_S * 1.2 * FILO_COL * HORA;
	int nl = int(cSun.w);
	if (nl > 0) {
		
		vec3 cen = vec3(0.0); float tot = 0;
		 for (int j = 0; j < nl; ++j) { cen += vec3(LZ(j).xy, 45.0) * LZ(j).z; tot += LZ(j).z; }
		cen /= max(tot, 1e-4);
		vec3 vc = vec3(cen.x - X, -(cen.y - Y), cen.z - Z);
		float rc = rim_side(h, mat, N, normalize(vc), 3.2);
		 for (int i = 0; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z);
			float d = length(v) + 1e-4; vec3 Lv = v / d;
			float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
			float df = saturate((h_dot(N, Lv) + 0.25) / 1.25);
			float k = att * LZ(i).z;
			E += (df + rc) * k * lcol(i);
			spec += rc * k * 0.12 * lcol(i);
		}
	}
	return alb * E + spec;
}
vec3 shade_prop(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), 4.0), own_pt(h - vec2(3, 0), 4.0), own_pt(h + vec2(0, 3), 4.0), own_pt(h - vec2(0, 3), 4.0));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), 4.0), own_pt(h - vec2(2, 2), 4.0), own_pt(h + vec2(2, -2), 4.0), own_pt(h - vec2(2, -2), 4.0));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, 4.0);      
	vec3 E = AMB_PROPS, spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.35) / 1.35);
	float r = rim_side(h, 4.0, N, L, 2.4) * 1.6;
	E += (diff + r) * 0.55 * SUN_PROPS_COL * HORA;
	spec += r * 0.55 * 0.08 * SUN_PROPS_COL * HORA;
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {        
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z_FENCE - Z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;
		float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float df = saturate((h_dot(N, Lv) + 0.35) / 1.35);
		E += df * att * LZ(i).z * 1.4 * FONDO * lcol(i);
	}
	return alb * E + spec;
}


vec3 fx_glow(vec2 h, float X, float Y, float fxa) {
	vec3 o = vec3(0.0);
	
	if (h.x >= cFxBox.x - 24 && h.x <= cFxBox.z + 24 && h.y >= cFxBox.y - 24 && h.y <= cFxBox.w + 24) {
		vec3 acc = vec3(0.0); float wsum = 0;
		 for (int k = 0; k < 12; ++k) {
			float odd = fmod(float(k), 2.0); float a = k * 0.5235988 + odd * 0.26; float r = odd > 0.5 ? 13.0 : 6.0;
			vec2 q = h + vec2(cos(a), sin(a)) * r;
			vec4 au = T(sAux, q, FG_SZ);
			if (abs(au.a * 255.0 - 5.0) < 0.5) {
				vec4 f = T(sFg, q, FG_SZ); vec3 l = lin(f.rgb / max(f.a, 1e-3)) * f.a * f.a;
				float g = h_dot(l, vec3(1, 1, 1)) / 3.0; acc += max(g + (l - g) * 1.6, 0.0);
			}
			wsum += 1.0;
		}
		o += acc / wsum * 0.7;
	}
	
	int nl = int(cSun.w); float ownc = 0;
	 for (int i = 0; i < nl; ++i) {
		ownc = max(ownc, LC(i).w);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y);
		 if (d2 < 120000.0) { float E = LZ(i).w * cGlowCol.w;
		o += E * (0.9 * exp(-d2 / (2.0 * 900.0)) / (6.2831853 * 900.0) + 0.5 * exp(-d2 / (2.0 * 4900.0)) / (6.2831853 * 4900.0)) * (LC(i).w > 0.5 ? LC(i).rgb : cGlowCol.rgb); }
	}
	return o * (1.0 - h_mix(0.75, 1.0, saturate(ownc)) * fxa) * cPool.y;      
}

vec3 tonemap_hue(vec3 c) {
	float m = max(c.r, max(c.g, c.b));
	float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m;
	return c * (m2 / max(m, 1e-6));
}


vec4 main_ps(vec2 vpos) {
	float hx = vpos.x, hy = vpos.y;
	float X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	float vis = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r;
	float fade = h_pow(cScroll2.y, 2.2);

	
	vec2 us = vec2(hx + 4.0 * cScroll.x, h_clamp(hy + 4.0 * cScroll.y, 0.0, 895.0));
	vec3 c = lin(T(sSky, us, SKY_SZ).rgb);
	
	c = sun_sky(c, X, Y);
	
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	if (us2.y < 200.0) { vec4 st = T(sStrip, us2, STRIP_SZ); c = c * (1.0 - st.a) + lin(st.rgb) * st.a; }
	
	vec4 fl = T(sFloor, us2, S2_SZ);
	if (fl.a > 0.0) {
		vec3 alb = lin(fl.rgb);
		vec3 col = alb;
		if (cSun.w > 0) {
			vec3 n = T(sFloorN, us2, S2_SZ).rgb * 2.0 - 1.0;
			col += apply_bg_light(alb, n, vec3(X, GROUND_Y, D0 * (1.0 - 1.0 / max(rd.y, 0.3))), 0.25);
		}
		c = c * (1.0 - fl.a) + col * fl.a;
	}
	
	vec2 up = plane_uv(hx, hy);
	vec4 pl = T(sPlane, up, S2_SZ);
	vec3 plc = lin(pl.rgb) * pl.a;
	if (pl.a > 0.0 && cSun.w > 0) {
		vec4 nd = T(sPlaneND, up, S2_SZ);
		plc += apply_bg_light(lin(pl.rgb), nd.rgb * 2.0 - 1.0, vec3(X, Y, Z_PLANE + (nd.a - 0.5) * 140.0), 0.8) * pl.a;
	}
	float gcore = glint_core(hx, hy, X, Y);
	plc += gcore * vec3(1.0, 0.86, 0.66);
	
	
	
	vec2 gb = textureLod(sGlow, vec2((hx + 0.5) * 0.25 / GQ_SZ.x, (hy + 0.5) * 0.25 / GQ_SZ.y), float(0)).rg;      
	float glow = gb.r * 0.9 + gb.g * 0.6;
	plc += glow * vec3(1.0, 0.70, 0.42);
	c = c * (1.0 - pl.a) + plc;
	
	vec2 uf = vec2(hx + 4.0 * cScroll.w, hy + 4.0 * cScroll2.x);
	if (uf.x >= 0 && uf.y >= 0 && uf.x < FENCE_SZ.x && uf.y < FENCE_SZ.y) {
		vec4 fe = T(sFence, uf, FENCE_SZ);
		if (fe.a > 0.0) {
			vec3 alb = lin(fe.rgb), col = alb;
			if (cSun.w > 0) col += apply_bg_light(alb, T(sFenceN, uf, FENCE_SZ).rgb * 2.0 - 1.0, vec3(X, Y, Z_FENCE), 0.3);
			c = c * (1.0 - fe.a) + col * fe.a;
		}
	}
	c *= fade;

	
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ);
	vec4 ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float a = fg.a;
	vec3 alb = a > 0.0 ? lin(saturate(fg.rgb / max(a, 1e-3))) : vec3(0.0);
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	if (mat == 4.0 && a > 0.0) c = c * (1.0 - a) + shade_prop(alb, N, (ax.b - 0.5) * 30.0, X, Y, h) * a;
	
	if (Y >= 780.0) {
		float g = exp(-(Y - 780.0) / 260.0) * exp(-sq((X - cSun.x) / 380.0)) * 0.22 * (mat == 4.0 && a > 0.0 ? saturate((Y - 780.0) / 60.0) : 1.0);
		c += g * (0.2 + h_dot(c, LUM)) * SUN_COL;
	}
	if (cPool.x > 0.0) {
		float dx = abs(X - cMisc.w), dy = abs(Y - (GROUND_Y + 10.0));
		float hw = 201.6 * sqrt(saturate(1.0 - sq(min(dy, 38.4) / 38.4)));
		float gx = saturate(0.5 + (201.6 - dx) / (2.5 * 26.0)), gy = saturate(0.5 + (38.4 - dy) / (2.5 * 26.0));
		float gg = gx * gy * gx * gy * (3.0 - 2.0 * gx) * (3.0 - 2.0 * gy);
		vec3 c0 = c; float I = cPool.x, k = saturate(gg * min(I, 1.5) / 1.5), lf = h_dot(c, LUM);
		c = c * (1.0 - 0.6 * k) + lf * 0.36 * k;
		vec3 pc = vec3(0.0); float pw = 0; int npl = int(cSun.w);
		 for (int q = 0; q < npl; ++q) { pc += lcol(q) * LZ(q).z; pw += LZ(q).z; }
		c += gg * (pw > 0.0 ? pc / pw : HADO_BLUE) * min(I, 3.0) * (0.08 + 0.8 * lf); c = h_mix(c0, c, FONDO);
	}
	float fxa = 0;
	if ((mat == 2.0 || mat == 3.0) && a > 0.0) {
		vec3 amb = mat == 2.0 ? cAmb0.rgb : cAmb1.rgb;
		float som = ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0 ? 1.0 : 0.0, tapa = h_mix(1.0 - a, h_pow(saturate(1.0 - a), 2.2), som);      
		vec3 cuerpo = shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, amb); cuerpo = h_mix(cuerpo, alb, som); c = c * tapa + cuerpo * (1.0 - tapa);
	}
	if (mat == 5.0 && a > 0.0) { c = c * (1.0 - a) + alb * a; fxa = a; }
	if (cSun.w > 0) c += fx_glow(h, X, Y, fxa) * ((mat == 2.0 || mat == 3.0 || mat == 5.0) && a > 0.0 ? 1.0 : FONDO);
	c += sun_flare(X, Y, vis);
	if (mat != 1.0) c += lens_flares(X, Y, vis) * (1.0 - 0.6 * (mat == 2.0 || mat == 3.0 ? a : 0.0));      
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a * T(sFg, hh - n, FG_SZ).a); }      
		}
	}
	if (mat == 1.0 && a > 0.0) o = o * (1.0 - a) + fg.rgb;      
	if (cPool.z == 1.0) o = vec3(mat / 6.0, a, 0);            
	return vec4(o, 1.0);
}


vec4 sunvis_ps(vec2 vpos) {
	float acc = 0, wsum = 0;
	vec2 s = vec2(cSun.x / 1.25, (cSun.y + 20.0) / 1.25);      
	float rh = SUN_R / 1.25;
	 for (int j = 0; j < 10; ++j)  for (int i = 0; i < 10; ++i) {
		vec2 o = (vec2(i, j) + 0.5) / 10.0 * 2.0 - 1.0;
		vec2 p = s + o * (rh + 2.0);
		float d = length(o * (rh + 2.0)) * 1.25;
		float w = saturate((SUN_R - d) / 2.0 + 0.5);
		if (w <= 0) continue;
		float onscreen = (p.y >= 0 && p.y < 896) ? 1.0 : 0.0;      
		acc += w * onscreen * (1.0 - front_alpha(p.x, p.y));
		wsum += w;
	}
	return vec4(acc / max(wsum, 1e-3), 0, 0, 1);
}


vec4 glint_ps(vec2 vpos) { return vec4(glint_core(vpos.x, vpos.y, vpos.x * 1.25, vpos.y * 1.25 - 20.0), 0, 0, 1); }

vec4 glq_ps(vec2 vpos) { vec2 P = floor(vpos) * 4.0; float a = 0;  for (int i = 0; i < 4; ++i) a += textureLod(sBlurIn, ((P + vec2((i % 2) != 0 ? 3.0 : 1.0, i > 1 ? 3.0 : 1.0)) / vec2(2048, 1024)), float(0)).r; return vec4(a * 0.25, a * 0.25, 0, 1); }
vec2 glq(vec2 vpos, vec2 dir) { vec2 P = floor(vpos) + 0.5; float a6 = 0, w6 = 0, a18 = 0, w18 = 0;
	 for (int i = -9; i <= 9; ++i) { float d = i * 4.0; vec2 v = textureLod(sBlurIn, (h_clamp(P + dir * i, 0.5, vec2(383.5, 223.5)) / GQ_SZ), float(0)).rg;
		float k18 = exp(-d * d / (2.0 * (14.4 * 14.4 - 1.5))); a18 += v.g * k18; w18 += k18; if (abs(d) <= 16.0) { float k6 = exp(-d * d / (2.0 * (4.8 * 4.8 - 1.5))); a6 += v.r * k6; w6 += k6; } }
	return vec2(a6 / w6, a18 / w18); }
vec4 glqh_ps(vec2 vpos) { return vec4(glq(vpos, vec2(1, 0)), 0, 1); }
vec4 glqv_ps(vec2 vpos) { return vec4(glq(vpos, vec2(0, 1)), 0, 1); }




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = sunvis_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_guile_glint_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sSky;
uniform sampler2D sStrip;
uniform sampler2D sFloor;
uniform sampler2D sFloorN;
uniform sampler2D sPlane;
uniform sampler2D sPlaneND;
uniform sampler2D sPlaneG1;
uniform sampler2D sPlaneG2;
uniform sampler2D sFence;
uniform sampler2D sFenceN;
uniform sampler2D sSunVis;
uniform sampler2D sGlow;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cScroll uC[0]
#define cScroll2 uC[1]
#define cSun uC[2]
#define cFxBox uC[3]
#define cAmb0 uC[4]
#define cAmb1 uC[5]
#define cMisc uC[6]
#define cPool uC[7]
#define cGlowCol uC[8]
#define cFlare uC[9]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;







   
   
   
   
   
   


   
   
  
  

  
  
  

  
  
  
  
  
  
  
  
  
  
 
 
 
 

const vec2 SKY_SZ = vec2(2452, 896);
const vec2 S2_SZ = vec2(3412, 896);
const vec2 STRIP_SZ = vec2(3412, 200);
const vec2 FENCE_SZ = vec2(576, 576);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512), GQ_SZ = vec2(512, 256);
const float GROUND_Y = 982.0;
const float D0 = 900.0;
const float Z_PLANE = -295.832;      
const float Z_FENCE = -73.5017;      
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 lcol(int i) { return LC(i).w > 0.5 ? LC(i).rgb : HADO_BLUE; }
const vec3 SUN_COL = vec3(1.0, 0.62, 0.30);
const float SUN_R = 30.0;
const float FIELD_RANGE = 12.0;

const vec3 SUN_DIR = vec3(0.62, 0.22, -0.75);
const vec3 RIM_COL = vec3(1.0, 0.50, 0.14);
#define HORA max(vec3(0.0), 1.0 + vec3(cSun.z, cPool.w, cFlare.w))      

const vec3 AMB_PROPS = vec3(0.36, 0.30, 0.42);
const vec3 SUN_PROPS_COL = vec3(1.0, 0.6, 0.3);

const float FONDO = 0.800;      
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec2 plane_uv(float hx, float hy) {
	float u = hx + cMisc.y, v = hy + 4.0 * cScroll.z;
	
	float k = cScroll2.w;
	float s = (T(sPlaneG2, vec2(u, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	float u1 = u + s * k;
	s = (T(sPlaneG2, vec2(u1, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	return vec2(u + s * k, v);
}
float front_alpha(float hx, float hy) {      
	vec2 rd = rowdata(hy);
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	float sa = us2.y < 200.0 ? T(sStrip, us2, STRIP_SZ).a : 0.0;
	float pa = T(sPlane, plane_uv(hx, hy), S2_SZ).a;
	return 1.0 - (1.0 - sa) * (1.0 - pa);
}


void bg_light(inout vec3 E, inout vec3 Sp, vec3 n, vec3 P, float spec) {
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {
		vec3 v = vec3(LZ(i).x - P.x, -(LZ(i).y - P.y), 45.0 - P.z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;  if (d < 760.0) {
		float att = 1.0 / (1.0 + sq(d / 320.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float ndl = saturate((h_dot(n, Lv) + 0.15) / 1.15);
		float k = att * LZ(i).z * 1.4;
		E += ndl * k * lcol(i);
		if (spec > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); Sp += h_pow(saturate(h_dot(n, H)), 24.0) * k * spec * lcol(i); } }
	}
}
vec3 apply_bg_light(vec3 alb, vec3 n, vec3 P, float spec) {
	vec3 E = vec3(0.0), Sp = vec3(0.0); bg_light(E, Sp, n, P, spec);
	return (alb * E + Sp * (0.3 + alb)) * FONDO;
}


float glint_core(float hx, float hy, float X, float Y) {
	vec2 uv = plane_uv(hx, hy);
	vec4 g1 = T(sPlaneG1, uv, S2_SZ), g2 = T(sPlaneG2, uv, S2_SZ);
	float a = T(sPlane, uv, S2_SZ).a;
	if (a <= 0.0 || (g1.a <= 0.01 && g2.r <= 0.01)) return 0.0;
	vec3 N = normalize(g1.rgb * 2.0 - 1.0);
	vec3 V = normalize(vec3(960.0 - X, -(540.0 - Y), 2400.0));
	vec3 H = normalize(V + normalize(vec3(0.8, 0.3, 0.3)));
	float nh = h_pow(saturate(h_dot(N, H)), 60.0);
	float t = saturate((nh - 0.22) / (0.85 - 0.22));
	float g = g1.a * t * t * (3.0 - 2.0 * t) * 5.0;
	float ds = g2.g - cMisc.x;
	float prof = exp(-sq(ds / 0.035)) + 0.55 * exp(-max(-ds, 0.0) / 0.16) * (ds < 0.0 ? 1.0 : 0.0);
	return (g + g2.r * prof * 3.2) * a;
}


vec3 sun_sky(vec3 c, float X, float Y) {
	float d = length(vec2(X, Y) - cSun.xy);
	float disc = saturate((SUN_R - d) / 2.0 + 0.5);
	float halo = 0.8 * exp(-sq(d / (SUN_R * 2.0))) + 0.25 * exp(-sq(d / (SUN_R * 6.0))) + 0.08 * exp(-sq(d / (SUN_R * 14.0)));
	c = c * (1.0 - disc) + disc * vec3(1.0, 0.93, 0.78) * 6.0;
	return c + halo * SUN_COL * 1.1;
}
float blurdisc(float d, float s) {           
	if (s < SUN_R * 0.5) return saturate(0.5 - (d - SUN_R) / (2.5 * s));
	return (1.0 - exp(-SUN_R * SUN_R / (2.0 * s * s))) * exp(-d * d / (2.0 * s * s + SUN_R * SUN_R));
}
vec3 sun_flare(float X, float Y, float vis) {
	if (vis <= 0.002) return vec3(0.0);
	vec2 p = vec2(X, Y), s = cSun.xy; float d = length(p - s);
	vec3 o = (blurdisc(d, 8.0) * 2.5 + blurdisc(d, 30.0) * 5.0 + blurdisc(d, 90.0) * 16.0) * vis * SUN_COL * 0.9;
	float dy = Y - s.y;
	if (abs(dy) <= 30.0) o += exp(-sq(dy / 7.0)) * exp(-abs(X - s.x) / 420.0) * 0.55 * vis * vec3(1.0, 0.55, 0.35);
	float star = 0;
	 for (int k = 0; k < 3; ++k) {
		float a = k * 1.0471976; vec2 dir = vec2(cos(a), -sin(a)); vec2 q = p - s;
		float t = h_dot(q, dir), w = h_dot(q, vec2(-dir.y, dir.x));
		if (abs(t) < 260.0 && abs(w) < 260.0) star += exp(-abs(t) / 70.0) * 0.75 * exp(-w * w / (2.0 * 2.4 * 2.4));
	}
	o += star * 1.2 * vis * vec3(1.0, 0.8, 0.55);
	return o;
}




float hexdist(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 lens_flares(float X, float Y, float vis) {
	if (cFlare.x <= 0.0) return vec3(0.0);
	vec2 s = cSun.xy, c = vec2(960.0, 540.0), p = vec2(X, Y);
	vec2 outv = max(vec2(0, 0) - s, s - vec2(1920.0, 1080.0)); float dout = length(max(outv, 0.0));
	
	
	float I = cFlare.x * max(vis, 0.6 * saturate(dout / 150.0)) * exp(-dout / max(cFlare.z, 1.0));
	if (I <= 0.002) return vec3(0.0);
	
	vec3 o = vec3(0.0); vec2 q;
	q = p - (s + (c - s) * 0.42);  if (cFlare.y > 0.5 && h_dot(q, q) < 1549.0) o += saturate((34.0 - hexdist(q)) / 6.12000) * (0.55 + 0.45 * saturate(hexdist(q) / 34.0)) * 0.0700 * vec3(1.00, 0.62, 0.30);
	q = p - (s + (c - s) * 0.62);  if (cFlare.y > 1.5 && h_dot(q, q) < 4900.0) o += saturate((70.0 - length(q)) / 24.50000) * 0.0350 * vec3(0.95, 0.45, 0.25);
	q = p - (s + (c - s) * 0.86);  if (cFlare.y > 2.5 && h_dot(q, q) < 648.6) o += saturate((22.0 - hexdist(q)) / 3.96000) * (0.55 + 0.45 * saturate(hexdist(q) / 22.0)) * 0.0800 * vec3(1.00, 0.78, 0.45);
	q = p - (s + (c - s) * 1.18);  if (cFlare.y > 3.5 && h_dot(q, q) < 3623.4) o += saturate((52.0 - hexdist(q)) / 9.36000) * (0.55 + 0.45 * saturate(hexdist(q) / 52.0)) * 0.0500 * vec3(0.75, 0.50, 0.70);
	q = p - (s + (c - s) * 1.36);  if (cFlare.y > 4.5 && h_dot(q, q) < 20880.0) o += exp(-sq((length(q) - 120.0) / 7.20000)) * 0.0350 * vec3(1.00, 0.60, 0.35);
	q = p - (s + (c - s) * 1.55);  if (cFlare.y > 5.5 && h_dot(q, q) < 256.0) o += saturate((16.0 - length(q)) / 5.60000) * 0.0900 * vec3(1.00, 0.85, 0.55);
	q = p - (s + (c - s) * 1.78);  if (cFlare.y > 6.5 && h_dot(q, q) < 10854.0) o += saturate((90.0 - hexdist(q)) / 16.20000) * (0.55 + 0.45 * saturate(hexdist(q) / 90.0)) * 0.0300 * vec3(0.60, 0.45, 0.75);
	q = p - (s + (c - s) * 2.05);  if (cFlare.y > 7.5 && h_dot(q, q) < 1600.0) o += saturate((40.0 - length(q)) / 14.00000) * 0.0450 * vec3(1.00, 0.55, 0.30);
	
	float dy = Y - s.y;  if (abs(dy) < 32.0) o += exp(-sq(dy / 10.0)) * exp(-abs(X - s.x) / 650.0) * 0.10 * vec3(1.0, 0.6, 0.35);
	return o * I;
}





float own_pt(vec2 h, float mat) {
	vec4 a = T(sAux, h, FG_SZ);
	return abs(a.a * 255.0 - mat) < 0.5 ? T(sFg, h, FG_SZ).a : 0.0;
}
float own_alpha(vec2 p, float mat) {      
	vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y);
}
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm;
	vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0);
	if (outside <= 0.0) return 0.0;
	
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float nmap = N.x * dx + (-N.y) * dy;                       
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * nmap);    
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return max(1.0 - amb, 0.0) * cTopA.w * smoothstep(cTopU.w, cTopW.x, nu) + cTopA.rgb * saturate(nu);
}


const vec3 FILO_COL = vec3(1.0, 0.66, 0.30);
const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500, FILO_IN = 0.01725;
float filo_mat(vec2 p, float mat) { return h_step(abs(T(sAux, p, FG_SZ).a * 255.0 - mat), 0.5); }
vec2 filo_medio(vec2 h, float mat, vec3 N, vec3 L) {      
	float nr = length(L.xy) + 1e-4; vec2 d = vec2(L.x, -L.y) / nr; float s = 0, nm = N.x * d.x - N.y * d.y;
	 for (int k = 1; k <= 12; ++k) s += (13.0 - k) * filo_mat(floor(h + 0.5 + (d + vec2(-d.y, d.x) * (fmod(k, 2.0) - 0.5) * 0.9) * (k * FILO_W / 12.0)), mat);      
	float r = (1.0 - s / 78.0) * (0.35 + 0.65 * saturate(nm + 0.35));
	return vec2(r, FILO_IN * h_pow(saturate(0.6 + 0.4 * nm), 1.5) * saturate(nr)); }
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, vec3 amb) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (cSun.w > 0.5 && h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = amb + top_light(N, amb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.25) / 1.25);
	vec2 fm = filo_medio(h, mat, N, L);      
	E += (diff + fm.y * 4.0) * 0.55 * RIM_COL * HORA + fm.x * FILO_E * 2.3 * FILO_COL * HORA;
	spec += fm.y * 4.0 * 0.55 * 2.0 * RIM_COL * HORA + fm.x * fm.x * FILO_S * 1.2 * FILO_COL * HORA;
	int nl = int(cSun.w);
	if (nl > 0) {
		
		vec3 cen = vec3(0.0); float tot = 0;
		 for (int j = 0; j < nl; ++j) { cen += vec3(LZ(j).xy, 45.0) * LZ(j).z; tot += LZ(j).z; }
		cen /= max(tot, 1e-4);
		vec3 vc = vec3(cen.x - X, -(cen.y - Y), cen.z - Z);
		float rc = rim_side(h, mat, N, normalize(vc), 3.2);
		 for (int i = 0; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z);
			float d = length(v) + 1e-4; vec3 Lv = v / d;
			float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
			float df = saturate((h_dot(N, Lv) + 0.25) / 1.25);
			float k = att * LZ(i).z;
			E += (df + rc) * k * lcol(i);
			spec += rc * k * 0.12 * lcol(i);
		}
	}
	return alb * E + spec;
}
vec3 shade_prop(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), 4.0), own_pt(h - vec2(3, 0), 4.0), own_pt(h + vec2(0, 3), 4.0), own_pt(h - vec2(0, 3), 4.0));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), 4.0), own_pt(h - vec2(2, 2), 4.0), own_pt(h + vec2(2, -2), 4.0), own_pt(h - vec2(2, -2), 4.0));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, 4.0);      
	vec3 E = AMB_PROPS, spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.35) / 1.35);
	float r = rim_side(h, 4.0, N, L, 2.4) * 1.6;
	E += (diff + r) * 0.55 * SUN_PROPS_COL * HORA;
	spec += r * 0.55 * 0.08 * SUN_PROPS_COL * HORA;
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {        
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z_FENCE - Z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;
		float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float df = saturate((h_dot(N, Lv) + 0.35) / 1.35);
		E += df * att * LZ(i).z * 1.4 * FONDO * lcol(i);
	}
	return alb * E + spec;
}


vec3 fx_glow(vec2 h, float X, float Y, float fxa) {
	vec3 o = vec3(0.0);
	
	if (h.x >= cFxBox.x - 24 && h.x <= cFxBox.z + 24 && h.y >= cFxBox.y - 24 && h.y <= cFxBox.w + 24) {
		vec3 acc = vec3(0.0); float wsum = 0;
		 for (int k = 0; k < 12; ++k) {
			float odd = fmod(float(k), 2.0); float a = k * 0.5235988 + odd * 0.26; float r = odd > 0.5 ? 13.0 : 6.0;
			vec2 q = h + vec2(cos(a), sin(a)) * r;
			vec4 au = T(sAux, q, FG_SZ);
			if (abs(au.a * 255.0 - 5.0) < 0.5) {
				vec4 f = T(sFg, q, FG_SZ); vec3 l = lin(f.rgb / max(f.a, 1e-3)) * f.a * f.a;
				float g = h_dot(l, vec3(1, 1, 1)) / 3.0; acc += max(g + (l - g) * 1.6, 0.0);
			}
			wsum += 1.0;
		}
		o += acc / wsum * 0.7;
	}
	
	int nl = int(cSun.w); float ownc = 0;
	 for (int i = 0; i < nl; ++i) {
		ownc = max(ownc, LC(i).w);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y);
		 if (d2 < 120000.0) { float E = LZ(i).w * cGlowCol.w;
		o += E * (0.9 * exp(-d2 / (2.0 * 900.0)) / (6.2831853 * 900.0) + 0.5 * exp(-d2 / (2.0 * 4900.0)) / (6.2831853 * 4900.0)) * (LC(i).w > 0.5 ? LC(i).rgb : cGlowCol.rgb); }
	}
	return o * (1.0 - h_mix(0.75, 1.0, saturate(ownc)) * fxa) * cPool.y;      
}

vec3 tonemap_hue(vec3 c) {
	float m = max(c.r, max(c.g, c.b));
	float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m;
	return c * (m2 / max(m, 1e-6));
}


vec4 main_ps(vec2 vpos) {
	float hx = vpos.x, hy = vpos.y;
	float X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	float vis = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r;
	float fade = h_pow(cScroll2.y, 2.2);

	
	vec2 us = vec2(hx + 4.0 * cScroll.x, h_clamp(hy + 4.0 * cScroll.y, 0.0, 895.0));
	vec3 c = lin(T(sSky, us, SKY_SZ).rgb);
	
	c = sun_sky(c, X, Y);
	
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	if (us2.y < 200.0) { vec4 st = T(sStrip, us2, STRIP_SZ); c = c * (1.0 - st.a) + lin(st.rgb) * st.a; }
	
	vec4 fl = T(sFloor, us2, S2_SZ);
	if (fl.a > 0.0) {
		vec3 alb = lin(fl.rgb);
		vec3 col = alb;
		if (cSun.w > 0) {
			vec3 n = T(sFloorN, us2, S2_SZ).rgb * 2.0 - 1.0;
			col += apply_bg_light(alb, n, vec3(X, GROUND_Y, D0 * (1.0 - 1.0 / max(rd.y, 0.3))), 0.25);
		}
		c = c * (1.0 - fl.a) + col * fl.a;
	}
	
	vec2 up = plane_uv(hx, hy);
	vec4 pl = T(sPlane, up, S2_SZ);
	vec3 plc = lin(pl.rgb) * pl.a;
	if (pl.a > 0.0 && cSun.w > 0) {
		vec4 nd = T(sPlaneND, up, S2_SZ);
		plc += apply_bg_light(lin(pl.rgb), nd.rgb * 2.0 - 1.0, vec3(X, Y, Z_PLANE + (nd.a - 0.5) * 140.0), 0.8) * pl.a;
	}
	float gcore = glint_core(hx, hy, X, Y);
	plc += gcore * vec3(1.0, 0.86, 0.66);
	
	
	
	vec2 gb = textureLod(sGlow, vec2((hx + 0.5) * 0.25 / GQ_SZ.x, (hy + 0.5) * 0.25 / GQ_SZ.y), float(0)).rg;      
	float glow = gb.r * 0.9 + gb.g * 0.6;
	plc += glow * vec3(1.0, 0.70, 0.42);
	c = c * (1.0 - pl.a) + plc;
	
	vec2 uf = vec2(hx + 4.0 * cScroll.w, hy + 4.0 * cScroll2.x);
	if (uf.x >= 0 && uf.y >= 0 && uf.x < FENCE_SZ.x && uf.y < FENCE_SZ.y) {
		vec4 fe = T(sFence, uf, FENCE_SZ);
		if (fe.a > 0.0) {
			vec3 alb = lin(fe.rgb), col = alb;
			if (cSun.w > 0) col += apply_bg_light(alb, T(sFenceN, uf, FENCE_SZ).rgb * 2.0 - 1.0, vec3(X, Y, Z_FENCE), 0.3);
			c = c * (1.0 - fe.a) + col * fe.a;
		}
	}
	c *= fade;

	
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ);
	vec4 ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float a = fg.a;
	vec3 alb = a > 0.0 ? lin(saturate(fg.rgb / max(a, 1e-3))) : vec3(0.0);
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	if (mat == 4.0 && a > 0.0) c = c * (1.0 - a) + shade_prop(alb, N, (ax.b - 0.5) * 30.0, X, Y, h) * a;
	
	if (Y >= 780.0) {
		float g = exp(-(Y - 780.0) / 260.0) * exp(-sq((X - cSun.x) / 380.0)) * 0.22 * (mat == 4.0 && a > 0.0 ? saturate((Y - 780.0) / 60.0) : 1.0);
		c += g * (0.2 + h_dot(c, LUM)) * SUN_COL;
	}
	if (cPool.x > 0.0) {
		float dx = abs(X - cMisc.w), dy = abs(Y - (GROUND_Y + 10.0));
		float hw = 201.6 * sqrt(saturate(1.0 - sq(min(dy, 38.4) / 38.4)));
		float gx = saturate(0.5 + (201.6 - dx) / (2.5 * 26.0)), gy = saturate(0.5 + (38.4 - dy) / (2.5 * 26.0));
		float gg = gx * gy * gx * gy * (3.0 - 2.0 * gx) * (3.0 - 2.0 * gy);
		vec3 c0 = c; float I = cPool.x, k = saturate(gg * min(I, 1.5) / 1.5), lf = h_dot(c, LUM);
		c = c * (1.0 - 0.6 * k) + lf * 0.36 * k;
		vec3 pc = vec3(0.0); float pw = 0; int npl = int(cSun.w);
		 for (int q = 0; q < npl; ++q) { pc += lcol(q) * LZ(q).z; pw += LZ(q).z; }
		c += gg * (pw > 0.0 ? pc / pw : HADO_BLUE) * min(I, 3.0) * (0.08 + 0.8 * lf); c = h_mix(c0, c, FONDO);
	}
	float fxa = 0;
	if ((mat == 2.0 || mat == 3.0) && a > 0.0) {
		vec3 amb = mat == 2.0 ? cAmb0.rgb : cAmb1.rgb;
		float som = ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0 ? 1.0 : 0.0, tapa = h_mix(1.0 - a, h_pow(saturate(1.0 - a), 2.2), som);      
		vec3 cuerpo = shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, amb); cuerpo = h_mix(cuerpo, alb, som); c = c * tapa + cuerpo * (1.0 - tapa);
	}
	if (mat == 5.0 && a > 0.0) { c = c * (1.0 - a) + alb * a; fxa = a; }
	if (cSun.w > 0) c += fx_glow(h, X, Y, fxa) * ((mat == 2.0 || mat == 3.0 || mat == 5.0) && a > 0.0 ? 1.0 : FONDO);
	c += sun_flare(X, Y, vis);
	if (mat != 1.0) c += lens_flares(X, Y, vis) * (1.0 - 0.6 * (mat == 2.0 || mat == 3.0 ? a : 0.0));      
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a * T(sFg, hh - n, FG_SZ).a); }      
		}
	}
	if (mat == 1.0 && a > 0.0) o = o * (1.0 - a) + fg.rgb;      
	if (cPool.z == 1.0) o = vec3(mat / 6.0, a, 0);            
	return vec4(o, 1.0);
}


vec4 sunvis_ps(vec2 vpos) {
	float acc = 0, wsum = 0;
	vec2 s = vec2(cSun.x / 1.25, (cSun.y + 20.0) / 1.25);      
	float rh = SUN_R / 1.25;
	 for (int j = 0; j < 10; ++j)  for (int i = 0; i < 10; ++i) {
		vec2 o = (vec2(i, j) + 0.5) / 10.0 * 2.0 - 1.0;
		vec2 p = s + o * (rh + 2.0);
		float d = length(o * (rh + 2.0)) * 1.25;
		float w = saturate((SUN_R - d) / 2.0 + 0.5);
		if (w <= 0) continue;
		float onscreen = (p.y >= 0 && p.y < 896) ? 1.0 : 0.0;      
		acc += w * onscreen * (1.0 - front_alpha(p.x, p.y));
		wsum += w;
	}
	return vec4(acc / max(wsum, 1e-3), 0, 0, 1);
}


vec4 glint_ps(vec2 vpos) { return vec4(glint_core(vpos.x, vpos.y, vpos.x * 1.25, vpos.y * 1.25 - 20.0), 0, 0, 1); }

vec4 glq_ps(vec2 vpos) { vec2 P = floor(vpos) * 4.0; float a = 0;  for (int i = 0; i < 4; ++i) a += textureLod(sBlurIn, ((P + vec2((i % 2) != 0 ? 3.0 : 1.0, i > 1 ? 3.0 : 1.0)) / vec2(2048, 1024)), float(0)).r; return vec4(a * 0.25, a * 0.25, 0, 1); }
vec2 glq(vec2 vpos, vec2 dir) { vec2 P = floor(vpos) + 0.5; float a6 = 0, w6 = 0, a18 = 0, w18 = 0;
	 for (int i = -9; i <= 9; ++i) { float d = i * 4.0; vec2 v = textureLod(sBlurIn, (h_clamp(P + dir * i, 0.5, vec2(383.5, 223.5)) / GQ_SZ), float(0)).rg;
		float k18 = exp(-d * d / (2.0 * (14.4 * 14.4 - 1.5))); a18 += v.g * k18; w18 += k18; if (abs(d) <= 16.0) { float k6 = exp(-d * d / (2.0 * (4.8 * 4.8 - 1.5))); a6 += v.r * k6; w6 += k6; } }
	return vec2(a6 / w6, a18 / w18); }
vec4 glqh_ps(vec2 vpos) { return vec4(glq(vpos, vec2(1, 0)), 0, 1); }
vec4 glqv_ps(vec2 vpos) { return vec4(glq(vpos, vec2(0, 1)), 0, 1); }




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = glint_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_guile_fast_glint_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sSky;
uniform sampler2D sStrip;
uniform sampler2D sFloor;
uniform sampler2D sFloorN;
uniform sampler2D sPlane;
uniform sampler2D sPlaneND;
uniform sampler2D sPlaneG1;
uniform sampler2D sPlaneG2;
uniform sampler2D sFence;
uniform sampler2D sFenceN;
uniform sampler2D sSunVis;
uniform sampler2D sGlow;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cScroll uC[0]
#define cScroll2 uC[1]
#define cSun uC[2]
#define cFxBox uC[3]
#define cAmb0 uC[4]
#define cAmb1 uC[5]
#define cMisc uC[6]
#define cPool uC[7]
#define cGlowCol uC[8]
#define cFlare uC[9]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;







   
   
   
   
   
   


   
   
  
  

  
  
  

  
  
  
  
  
  
  
  
  
  
 
 
 
 

const vec2 SKY_SZ = vec2(2452, 896);
const vec2 S2_SZ = vec2(3412, 896);
const vec2 STRIP_SZ = vec2(3412, 200);
const vec2 FENCE_SZ = vec2(576, 576);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512), GQ_SZ = vec2(512, 256);
const float GROUND_Y = 982.0;
const float D0 = 900.0;
const float Z_PLANE = -295.832;      
const float Z_FENCE = -73.5017;      
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 lcol(int i) { return LC(i).w > 0.5 ? LC(i).rgb : HADO_BLUE; }
const vec3 SUN_COL = vec3(1.0, 0.62, 0.30);
const float SUN_R = 30.0;
const float FIELD_RANGE = 12.0;

const vec3 SUN_DIR = vec3(0.62, 0.22, -0.75);
const vec3 RIM_COL = vec3(1.0, 0.50, 0.14);
#define HORA max(vec3(0.0), 1.0 + vec3(cSun.z, cPool.w, cFlare.w))      

const vec3 AMB_PROPS = vec3(0.36, 0.30, 0.42);
const vec3 SUN_PROPS_COL = vec3(1.0, 0.6, 0.3);

const float FONDO = 0.800;      
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec2 plane_uv(float hx, float hy) {
	float u = hx + cMisc.y, v = hy + 4.0 * cScroll.z;
	
	float k = cScroll2.w;
	float s = (T(sPlaneG2, vec2(u, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	float u1 = u + s * k;
	s = (T(sPlaneG2, vec2(u1, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	return vec2(u + s * k, v);
}
float front_alpha(float hx, float hy) {      
	vec2 rd = rowdata(hy);
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	float sa = us2.y < 200.0 ? T(sStrip, us2, STRIP_SZ).a : 0.0;
	float pa = T(sPlane, plane_uv(hx, hy), S2_SZ).a;
	return 1.0 - (1.0 - sa) * (1.0 - pa);
}


void bg_light(inout vec3 E, inout vec3 Sp, vec3 n, vec3 P, float spec) {
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {
		vec3 v = vec3(LZ(i).x - P.x, -(LZ(i).y - P.y), 45.0 - P.z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;  if (d < 760.0) {
		float att = 1.0 / (1.0 + sq(d / 320.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float ndl = saturate((h_dot(n, Lv) + 0.15) / 1.15);
		float k = att * LZ(i).z * 1.4;
		E += ndl * k * lcol(i);
		if (spec > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); Sp += h_pow(saturate(h_dot(n, H)), 24.0) * k * spec * lcol(i); } }
	}
}
vec3 apply_bg_light(vec3 alb, vec3 n, vec3 P, float spec) {
	vec3 E = vec3(0.0), Sp = vec3(0.0); bg_light(E, Sp, n, P, spec);
	return (alb * E + Sp * (0.3 + alb)) * FONDO;
}


float glint_core(float hx, float hy, float X, float Y) {
	vec2 uv = plane_uv(hx, hy);
	vec4 g1 = T(sPlaneG1, uv, S2_SZ), g2 = T(sPlaneG2, uv, S2_SZ);
	float a = T(sPlane, uv, S2_SZ).a;
	if (a <= 0.0 || (g1.a <= 0.01 && g2.r <= 0.01)) return 0.0;
	vec3 N = normalize(g1.rgb * 2.0 - 1.0);
	vec3 V = normalize(vec3(960.0 - X, -(540.0 - Y), 2400.0));
	vec3 H = normalize(V + normalize(vec3(0.8, 0.3, 0.3)));
	float nh = h_pow(saturate(h_dot(N, H)), 60.0);
	float t = saturate((nh - 0.22) / (0.85 - 0.22));
	float g = g1.a * t * t * (3.0 - 2.0 * t) * 5.0;
	float ds = g2.g - cMisc.x;
	float prof = exp(-sq(ds / 0.035)) + 0.55 * exp(-max(-ds, 0.0) / 0.16) * (ds < 0.0 ? 1.0 : 0.0);
	return (g + g2.r * prof * 3.2) * a;
}


vec3 sun_sky(vec3 c, float X, float Y) {
	float d = length(vec2(X, Y) - cSun.xy);
	float disc = saturate((SUN_R - d) / 2.0 + 0.5);
	float halo = 0.8 * exp(-sq(d / (SUN_R * 2.0))) + 0.25 * exp(-sq(d / (SUN_R * 6.0))) + 0.08 * exp(-sq(d / (SUN_R * 14.0)));
	c = c * (1.0 - disc) + disc * vec3(1.0, 0.93, 0.78) * 6.0;
	return c + halo * SUN_COL * 1.1;
}
float blurdisc(float d, float s) {           
	if (s < SUN_R * 0.5) return saturate(0.5 - (d - SUN_R) / (2.5 * s));
	return (1.0 - exp(-SUN_R * SUN_R / (2.0 * s * s))) * exp(-d * d / (2.0 * s * s + SUN_R * SUN_R));
}
vec3 sun_flare(float X, float Y, float vis) {
	if (vis <= 0.002) return vec3(0.0);
	vec2 p = vec2(X, Y), s = cSun.xy; float d = length(p - s);
	vec3 o = (blurdisc(d, 8.0) * 2.5 + blurdisc(d, 30.0) * 5.0 + blurdisc(d, 90.0) * 16.0) * vis * SUN_COL * 0.9;
	float dy = Y - s.y;
	if (abs(dy) <= 30.0) o += exp(-sq(dy / 7.0)) * exp(-abs(X - s.x) / 420.0) * 0.55 * vis * vec3(1.0, 0.55, 0.35);
	float star = 0;
	 for (int k = 0; k < 3; ++k) {
		float a = k * 1.0471976; vec2 dir = vec2(cos(a), -sin(a)); vec2 q = p - s;
		float t = h_dot(q, dir), w = h_dot(q, vec2(-dir.y, dir.x));
		if (abs(t) < 260.0 && abs(w) < 260.0) star += exp(-abs(t) / 70.0) * 0.75 * exp(-w * w / (2.0 * 2.4 * 2.4));
	}
	o += star * 1.2 * vis * vec3(1.0, 0.8, 0.55);
	return o;
}




float hexdist(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 lens_flares(float X, float Y, float vis) {
	if (cFlare.x <= 0.0) return vec3(0.0);
	vec2 s = cSun.xy, c = vec2(960.0, 540.0), p = vec2(X, Y);
	vec2 outv = max(vec2(0, 0) - s, s - vec2(1920.0, 1080.0)); float dout = length(max(outv, 0.0));
	
	
	float I = cFlare.x * max(vis, 0.6 * saturate(dout / 150.0)) * exp(-dout / max(cFlare.z, 1.0));
	if (I <= 0.002) return vec3(0.0);
	
	vec3 o = vec3(0.0); vec2 q;
	q = p - (s + (c - s) * 0.42);  if (cFlare.y > 0.5 && h_dot(q, q) < 1549.0) o += saturate((34.0 - hexdist(q)) / 6.12000) * (0.55 + 0.45 * saturate(hexdist(q) / 34.0)) * 0.0700 * vec3(1.00, 0.62, 0.30);
	q = p - (s + (c - s) * 0.62);  if (cFlare.y > 1.5 && h_dot(q, q) < 4900.0) o += saturate((70.0 - length(q)) / 24.50000) * 0.0350 * vec3(0.95, 0.45, 0.25);
	q = p - (s + (c - s) * 0.86);  if (cFlare.y > 2.5 && h_dot(q, q) < 648.6) o += saturate((22.0 - hexdist(q)) / 3.96000) * (0.55 + 0.45 * saturate(hexdist(q) / 22.0)) * 0.0800 * vec3(1.00, 0.78, 0.45);
	q = p - (s + (c - s) * 1.18);  if (cFlare.y > 3.5 && h_dot(q, q) < 3623.4) o += saturate((52.0 - hexdist(q)) / 9.36000) * (0.55 + 0.45 * saturate(hexdist(q) / 52.0)) * 0.0500 * vec3(0.75, 0.50, 0.70);
	q = p - (s + (c - s) * 1.36);  if (cFlare.y > 4.5 && h_dot(q, q) < 20880.0) o += exp(-sq((length(q) - 120.0) / 7.20000)) * 0.0350 * vec3(1.00, 0.60, 0.35);
	q = p - (s + (c - s) * 1.55);  if (cFlare.y > 5.5 && h_dot(q, q) < 256.0) o += saturate((16.0 - length(q)) / 5.60000) * 0.0900 * vec3(1.00, 0.85, 0.55);
	q = p - (s + (c - s) * 1.78);  if (cFlare.y > 6.5 && h_dot(q, q) < 10854.0) o += saturate((90.0 - hexdist(q)) / 16.20000) * (0.55 + 0.45 * saturate(hexdist(q) / 90.0)) * 0.0300 * vec3(0.60, 0.45, 0.75);
	q = p - (s + (c - s) * 2.05);  if (cFlare.y > 7.5 && h_dot(q, q) < 1600.0) o += saturate((40.0 - length(q)) / 14.00000) * 0.0450 * vec3(1.00, 0.55, 0.30);
	
	float dy = Y - s.y;  if (abs(dy) < 32.0) o += exp(-sq(dy / 10.0)) * exp(-abs(X - s.x) / 650.0) * 0.10 * vec3(1.0, 0.6, 0.35);
	return o * I;
}





float own_pt(vec2 h, float mat) {
	vec4 a = T(sAux, h, FG_SZ);
	return abs(a.a * 255.0 - mat) < 0.5 ? T(sFg, h, FG_SZ).a : 0.0;
}
float own_alpha(vec2 p, float mat) {      
	vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y);
}
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm;
	vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0);
	if (outside <= 0.0) return 0.0;
	
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float nmap = N.x * dx + (-N.y) * dy;                       
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * nmap);    
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return max(1.0 - amb, 0.0) * cTopA.w * smoothstep(cTopU.w, cTopW.x, nu) + cTopA.rgb * saturate(nu);
}


const vec3 FILO_COL = vec3(1.0, 0.66, 0.30);
const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500, FILO_IN = 0.01725;
float filo_mat(vec2 p, float mat) { return h_step(abs(T(sAux, p, FG_SZ).a * 255.0 - mat), 0.5); }
vec2 filo_medio(vec2 h, float mat, vec3 N, vec3 L) {      
	float nr = length(L.xy) + 1e-4; vec2 d = vec2(L.x, -L.y) / nr; float s = 0, nm = N.x * d.x - N.y * d.y;
	 for (int k = 1; k <= 12; ++k) s += (13.0 - k) * filo_mat(floor(h + 0.5 + (d + vec2(-d.y, d.x) * (fmod(k, 2.0) - 0.5) * 0.9) * (k * FILO_W / 12.0)), mat);      
	float r = (1.0 - s / 78.0) * (0.35 + 0.65 * saturate(nm + 0.35));
	return vec2(r, FILO_IN * h_pow(saturate(0.6 + 0.4 * nm), 1.5) * saturate(nr)); }
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, vec3 amb) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (cSun.w > 0.5 && h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = amb + top_light(N, amb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.25) / 1.25);
	vec2 fm = filo_medio(h, mat, N, L);      
	E += (diff + fm.y * 4.0) * 0.55 * RIM_COL * HORA + fm.x * FILO_E * 2.3 * FILO_COL * HORA;
	spec += fm.y * 4.0 * 0.55 * 2.0 * RIM_COL * HORA + fm.x * fm.x * FILO_S * 1.2 * FILO_COL * HORA;
	int nl = int(cSun.w);
	if (nl > 0) {
		
		vec3 cen = vec3(0.0); float tot = 0;
		 for (int j = 0; j < nl; ++j) { cen += vec3(LZ(j).xy, 45.0) * LZ(j).z; tot += LZ(j).z; }
		cen /= max(tot, 1e-4);
		vec3 vc = vec3(cen.x - X, -(cen.y - Y), cen.z - Z);
		float rc = rim_side(h, mat, N, normalize(vc), 3.2);
		 for (int i = 0; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z);
			float d = length(v) + 1e-4; vec3 Lv = v / d;
			float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
			float df = saturate((h_dot(N, Lv) + 0.25) / 1.25);
			float k = att * LZ(i).z;
			E += (df + rc) * k * lcol(i);
			spec += rc * k * 0.12 * lcol(i);
		}
	}
	return alb * E + spec;
}
vec3 shade_prop(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), 4.0), own_pt(h - vec2(3, 0), 4.0), own_pt(h + vec2(0, 3), 4.0), own_pt(h - vec2(0, 3), 4.0));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), 4.0), own_pt(h - vec2(2, 2), 4.0), own_pt(h + vec2(2, -2), 4.0), own_pt(h - vec2(2, -2), 4.0));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, 4.0);      
	vec3 E = AMB_PROPS, spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.35) / 1.35);
	float r = rim_side(h, 4.0, N, L, 2.4) * 1.6;
	E += (diff + r) * 0.55 * SUN_PROPS_COL * HORA;
	spec += r * 0.55 * 0.08 * SUN_PROPS_COL * HORA;
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {        
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z_FENCE - Z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;
		float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float df = saturate((h_dot(N, Lv) + 0.35) / 1.35);
		E += df * att * LZ(i).z * 1.4 * FONDO * lcol(i);
	}
	return alb * E + spec;
}


vec3 fx_glow(vec2 h, float X, float Y, float fxa) {
	vec3 o = vec3(0.0);
	
	if (h.x >= cFxBox.x - 24 && h.x <= cFxBox.z + 24 && h.y >= cFxBox.y - 24 && h.y <= cFxBox.w + 24) {
		vec3 acc = vec3(0.0); float wsum = 0;
		 for (int k = 0; k < 12; ++k) {
			float odd = fmod(float(k), 2.0); float a = k * 0.5235988 + odd * 0.26; float r = odd > 0.5 ? 13.0 : 6.0;
			vec2 q = h + vec2(cos(a), sin(a)) * r;
			vec4 au = T(sAux, q, FG_SZ);
			if (abs(au.a * 255.0 - 5.0) < 0.5) {
				vec4 f = T(sFg, q, FG_SZ); vec3 l = lin(f.rgb / max(f.a, 1e-3)) * f.a * f.a;
				float g = h_dot(l, vec3(1, 1, 1)) / 3.0; acc += max(g + (l - g) * 1.6, 0.0);
			}
			wsum += 1.0;
		}
		o += acc / wsum * 0.7;
	}
	
	int nl = int(cSun.w); float ownc = 0;
	 for (int i = 0; i < nl; ++i) {
		ownc = max(ownc, LC(i).w);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y);
		 if (d2 < 120000.0) { float E = LZ(i).w * cGlowCol.w;
		o += E * (0.9 * exp(-d2 / (2.0 * 900.0)) / (6.2831853 * 900.0) + 0.5 * exp(-d2 / (2.0 * 4900.0)) / (6.2831853 * 4900.0)) * (LC(i).w > 0.5 ? LC(i).rgb : cGlowCol.rgb); }
	}
	return o * (1.0 - h_mix(0.75, 1.0, saturate(ownc)) * fxa) * cPool.y;      
}

vec3 tonemap_hue(vec3 c) {
	float m = max(c.r, max(c.g, c.b));
	float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m;
	return c * (m2 / max(m, 1e-6));
}


vec4 main_ps(vec2 vpos) {
	float hx = vpos.x, hy = vpos.y;
	float X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	float vis = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r;
	float fade = h_pow(cScroll2.y, 2.2);

	
	vec2 us = vec2(hx + 4.0 * cScroll.x, h_clamp(hy + 4.0 * cScroll.y, 0.0, 895.0));
	vec3 c = lin(T(sSky, us, SKY_SZ).rgb);
	
	c = sun_sky(c, X, Y);
	
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	if (us2.y < 200.0) { vec4 st = T(sStrip, us2, STRIP_SZ); c = c * (1.0 - st.a) + lin(st.rgb) * st.a; }
	
	vec4 fl = T(sFloor, us2, S2_SZ);
	if (fl.a > 0.0) {
		vec3 alb = lin(fl.rgb);
		vec3 col = alb;
		if (cSun.w > 0) {
			vec3 n = T(sFloorN, us2, S2_SZ).rgb * 2.0 - 1.0;
			col += apply_bg_light(alb, n, vec3(X, GROUND_Y, D0 * (1.0 - 1.0 / max(rd.y, 0.3))), 0.25);
		}
		c = c * (1.0 - fl.a) + col * fl.a;
	}
	
	vec2 up = plane_uv(hx, hy);
	vec4 pl = T(sPlane, up, S2_SZ);
	vec3 plc = lin(pl.rgb) * pl.a;
	if (pl.a > 0.0 && cSun.w > 0) {
		vec4 nd = T(sPlaneND, up, S2_SZ);
		plc += apply_bg_light(lin(pl.rgb), nd.rgb * 2.0 - 1.0, vec3(X, Y, Z_PLANE + (nd.a - 0.5) * 140.0), 0.8) * pl.a;
	}
	float gcore = glint_core(hx, hy, X, Y);
	plc += gcore * vec3(1.0, 0.86, 0.66);
	
	
	
	vec2 gb = textureLod(sGlow, vec2((hx + 0.5) * 0.25 / GQ_SZ.x, (hy + 0.5) * 0.25 / GQ_SZ.y), float(0)).rg;      
	float glow = gb.r * 0.9 + gb.g * 0.6;
	plc += glow * vec3(1.0, 0.70, 0.42);
	c = c * (1.0 - pl.a) + plc;
	
	vec2 uf = vec2(hx + 4.0 * cScroll.w, hy + 4.0 * cScroll2.x);
	if (uf.x >= 0 && uf.y >= 0 && uf.x < FENCE_SZ.x && uf.y < FENCE_SZ.y) {
		vec4 fe = T(sFence, uf, FENCE_SZ);
		if (fe.a > 0.0) {
			vec3 alb = lin(fe.rgb), col = alb;
			if (cSun.w > 0) col += apply_bg_light(alb, T(sFenceN, uf, FENCE_SZ).rgb * 2.0 - 1.0, vec3(X, Y, Z_FENCE), 0.3);
			c = c * (1.0 - fe.a) + col * fe.a;
		}
	}
	c *= fade;

	
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ);
	vec4 ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float a = fg.a;
	vec3 alb = a > 0.0 ? lin(saturate(fg.rgb / max(a, 1e-3))) : vec3(0.0);
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	if (mat == 4.0 && a > 0.0) c = c * (1.0 - a) + shade_prop(alb, N, (ax.b - 0.5) * 30.0, X, Y, h) * a;
	
	if (Y >= 780.0) {
		float g = exp(-(Y - 780.0) / 260.0) * exp(-sq((X - cSun.x) / 380.0)) * 0.22 * (mat == 4.0 && a > 0.0 ? saturate((Y - 780.0) / 60.0) : 1.0);
		c += g * (0.2 + h_dot(c, LUM)) * SUN_COL;
	}
	if (cPool.x > 0.0) {
		float dx = abs(X - cMisc.w), dy = abs(Y - (GROUND_Y + 10.0));
		float hw = 201.6 * sqrt(saturate(1.0 - sq(min(dy, 38.4) / 38.4)));
		float gx = saturate(0.5 + (201.6 - dx) / (2.5 * 26.0)), gy = saturate(0.5 + (38.4 - dy) / (2.5 * 26.0));
		float gg = gx * gy * gx * gy * (3.0 - 2.0 * gx) * (3.0 - 2.0 * gy);
		vec3 c0 = c; float I = cPool.x, k = saturate(gg * min(I, 1.5) / 1.5), lf = h_dot(c, LUM);
		c = c * (1.0 - 0.6 * k) + lf * 0.36 * k;
		vec3 pc = vec3(0.0); float pw = 0; int npl = int(cSun.w);
		 for (int q = 0; q < npl; ++q) { pc += lcol(q) * LZ(q).z; pw += LZ(q).z; }
		c += gg * (pw > 0.0 ? pc / pw : HADO_BLUE) * min(I, 3.0) * (0.08 + 0.8 * lf); c = h_mix(c0, c, FONDO);
	}
	float fxa = 0;
	if ((mat == 2.0 || mat == 3.0) && a > 0.0) {
		vec3 amb = mat == 2.0 ? cAmb0.rgb : cAmb1.rgb;
		float som = ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0 ? 1.0 : 0.0, tapa = h_mix(1.0 - a, h_pow(saturate(1.0 - a), 2.2), som);      
		vec3 cuerpo = shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, amb); cuerpo = h_mix(cuerpo, alb, som); c = c * tapa + cuerpo * (1.0 - tapa);
	}
	if (mat == 5.0 && a > 0.0) { c = c * (1.0 - a) + alb * a; fxa = a; }
	if (cSun.w > 0) c += fx_glow(h, X, Y, fxa) * ((mat == 2.0 || mat == 3.0 || mat == 5.0) && a > 0.0 ? 1.0 : FONDO);
	c += sun_flare(X, Y, vis);
	if (mat != 1.0) c += lens_flares(X, Y, vis) * (1.0 - 0.6 * (mat == 2.0 || mat == 3.0 ? a : 0.0));      
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a * T(sFg, hh - n, FG_SZ).a); }      
		}
	}
	if (mat == 1.0 && a > 0.0) o = o * (1.0 - a) + fg.rgb;      
	if (cPool.z == 1.0) o = vec3(mat / 6.0, a, 0);            
	return vec4(o, 1.0);
}


vec4 sunvis_ps(vec2 vpos) {
	float acc = 0, wsum = 0;
	vec2 s = vec2(cSun.x / 1.25, (cSun.y + 20.0) / 1.25);      
	float rh = SUN_R / 1.25;
	 for (int j = 0; j < 10; ++j)  for (int i = 0; i < 10; ++i) {
		vec2 o = (vec2(i, j) + 0.5) / 10.0 * 2.0 - 1.0;
		vec2 p = s + o * (rh + 2.0);
		float d = length(o * (rh + 2.0)) * 1.25;
		float w = saturate((SUN_R - d) / 2.0 + 0.5);
		if (w <= 0) continue;
		float onscreen = (p.y >= 0 && p.y < 896) ? 1.0 : 0.0;      
		acc += w * onscreen * (1.0 - front_alpha(p.x, p.y));
		wsum += w;
	}
	return vec4(acc / max(wsum, 1e-3), 0, 0, 1);
}


vec4 glint_ps(vec2 vpos) { return vec4(glint_core(vpos.x, vpos.y, vpos.x * 1.25, vpos.y * 1.25 - 20.0), 0, 0, 1); }

vec4 glq_ps(vec2 vpos) { vec2 P = floor(vpos) * 4.0; float a = 0;  for (int i = 0; i < 4; ++i) a += textureLod(sBlurIn, ((P + vec2((i % 2) != 0 ? 3.0 : 1.0, i > 1 ? 3.0 : 1.0)) / vec2(2048, 1024)), float(0)).r; return vec4(a * 0.25, a * 0.25, 0, 1); }
vec2 glq(vec2 vpos, vec2 dir) { vec2 P = floor(vpos) + 0.5; float a6 = 0, w6 = 0, a18 = 0, w18 = 0;
	 for (int i = -9; i <= 9; ++i) { float d = i * 4.0; vec2 v = textureLod(sBlurIn, (h_clamp(P + dir * i, 0.5, vec2(383.5, 223.5)) / GQ_SZ), float(0)).rg;
		float k18 = exp(-d * d / (2.0 * (14.4 * 14.4 - 1.5))); a18 += v.g * k18; w18 += k18; if (abs(d) <= 16.0) { float k6 = exp(-d * d / (2.0 * (4.8 * 4.8 - 1.5))); a6 += v.r * k6; w6 += k6; } }
	return vec2(a6 / w6, a18 / w18); }
vec4 glqh_ps(vec2 vpos) { return vec4(glq(vpos, vec2(1, 0)), 0, 1); }
vec4 glqv_ps(vec2 vpos) { return vec4(glq(vpos, vec2(0, 1)), 0, 1); }




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy * 2.0);
    FragColor0 = glint_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_guile_glq_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sSky;
uniform sampler2D sStrip;
uniform sampler2D sFloor;
uniform sampler2D sFloorN;
uniform sampler2D sPlane;
uniform sampler2D sPlaneND;
uniform sampler2D sPlaneG1;
uniform sampler2D sPlaneG2;
uniform sampler2D sFence;
uniform sampler2D sFenceN;
uniform sampler2D sSunVis;
uniform sampler2D sGlow;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cScroll uC[0]
#define cScroll2 uC[1]
#define cSun uC[2]
#define cFxBox uC[3]
#define cAmb0 uC[4]
#define cAmb1 uC[5]
#define cMisc uC[6]
#define cPool uC[7]
#define cGlowCol uC[8]
#define cFlare uC[9]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;







   
   
   
   
   
   


   
   
  
  

  
  
  

  
  
  
  
  
  
  
  
  
  
 
 
 
 

const vec2 SKY_SZ = vec2(2452, 896);
const vec2 S2_SZ = vec2(3412, 896);
const vec2 STRIP_SZ = vec2(3412, 200);
const vec2 FENCE_SZ = vec2(576, 576);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512), GQ_SZ = vec2(512, 256);
const float GROUND_Y = 982.0;
const float D0 = 900.0;
const float Z_PLANE = -295.832;      
const float Z_FENCE = -73.5017;      
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 lcol(int i) { return LC(i).w > 0.5 ? LC(i).rgb : HADO_BLUE; }
const vec3 SUN_COL = vec3(1.0, 0.62, 0.30);
const float SUN_R = 30.0;
const float FIELD_RANGE = 12.0;

const vec3 SUN_DIR = vec3(0.62, 0.22, -0.75);
const vec3 RIM_COL = vec3(1.0, 0.50, 0.14);
#define HORA max(vec3(0.0), 1.0 + vec3(cSun.z, cPool.w, cFlare.w))      

const vec3 AMB_PROPS = vec3(0.36, 0.30, 0.42);
const vec3 SUN_PROPS_COL = vec3(1.0, 0.6, 0.3);

const float FONDO = 0.800;      
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec2 plane_uv(float hx, float hy) {
	float u = hx + cMisc.y, v = hy + 4.0 * cScroll.z;
	
	float k = cScroll2.w;
	float s = (T(sPlaneG2, vec2(u, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	float u1 = u + s * k;
	s = (T(sPlaneG2, vec2(u1, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	return vec2(u + s * k, v);
}
float front_alpha(float hx, float hy) {      
	vec2 rd = rowdata(hy);
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	float sa = us2.y < 200.0 ? T(sStrip, us2, STRIP_SZ).a : 0.0;
	float pa = T(sPlane, plane_uv(hx, hy), S2_SZ).a;
	return 1.0 - (1.0 - sa) * (1.0 - pa);
}


void bg_light(inout vec3 E, inout vec3 Sp, vec3 n, vec3 P, float spec) {
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {
		vec3 v = vec3(LZ(i).x - P.x, -(LZ(i).y - P.y), 45.0 - P.z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;  if (d < 760.0) {
		float att = 1.0 / (1.0 + sq(d / 320.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float ndl = saturate((h_dot(n, Lv) + 0.15) / 1.15);
		float k = att * LZ(i).z * 1.4;
		E += ndl * k * lcol(i);
		if (spec > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); Sp += h_pow(saturate(h_dot(n, H)), 24.0) * k * spec * lcol(i); } }
	}
}
vec3 apply_bg_light(vec3 alb, vec3 n, vec3 P, float spec) {
	vec3 E = vec3(0.0), Sp = vec3(0.0); bg_light(E, Sp, n, P, spec);
	return (alb * E + Sp * (0.3 + alb)) * FONDO;
}


float glint_core(float hx, float hy, float X, float Y) {
	vec2 uv = plane_uv(hx, hy);
	vec4 g1 = T(sPlaneG1, uv, S2_SZ), g2 = T(sPlaneG2, uv, S2_SZ);
	float a = T(sPlane, uv, S2_SZ).a;
	if (a <= 0.0 || (g1.a <= 0.01 && g2.r <= 0.01)) return 0.0;
	vec3 N = normalize(g1.rgb * 2.0 - 1.0);
	vec3 V = normalize(vec3(960.0 - X, -(540.0 - Y), 2400.0));
	vec3 H = normalize(V + normalize(vec3(0.8, 0.3, 0.3)));
	float nh = h_pow(saturate(h_dot(N, H)), 60.0);
	float t = saturate((nh - 0.22) / (0.85 - 0.22));
	float g = g1.a * t * t * (3.0 - 2.0 * t) * 5.0;
	float ds = g2.g - cMisc.x;
	float prof = exp(-sq(ds / 0.035)) + 0.55 * exp(-max(-ds, 0.0) / 0.16) * (ds < 0.0 ? 1.0 : 0.0);
	return (g + g2.r * prof * 3.2) * a;
}


vec3 sun_sky(vec3 c, float X, float Y) {
	float d = length(vec2(X, Y) - cSun.xy);
	float disc = saturate((SUN_R - d) / 2.0 + 0.5);
	float halo = 0.8 * exp(-sq(d / (SUN_R * 2.0))) + 0.25 * exp(-sq(d / (SUN_R * 6.0))) + 0.08 * exp(-sq(d / (SUN_R * 14.0)));
	c = c * (1.0 - disc) + disc * vec3(1.0, 0.93, 0.78) * 6.0;
	return c + halo * SUN_COL * 1.1;
}
float blurdisc(float d, float s) {           
	if (s < SUN_R * 0.5) return saturate(0.5 - (d - SUN_R) / (2.5 * s));
	return (1.0 - exp(-SUN_R * SUN_R / (2.0 * s * s))) * exp(-d * d / (2.0 * s * s + SUN_R * SUN_R));
}
vec3 sun_flare(float X, float Y, float vis) {
	if (vis <= 0.002) return vec3(0.0);
	vec2 p = vec2(X, Y), s = cSun.xy; float d = length(p - s);
	vec3 o = (blurdisc(d, 8.0) * 2.5 + blurdisc(d, 30.0) * 5.0 + blurdisc(d, 90.0) * 16.0) * vis * SUN_COL * 0.9;
	float dy = Y - s.y;
	if (abs(dy) <= 30.0) o += exp(-sq(dy / 7.0)) * exp(-abs(X - s.x) / 420.0) * 0.55 * vis * vec3(1.0, 0.55, 0.35);
	float star = 0;
	 for (int k = 0; k < 3; ++k) {
		float a = k * 1.0471976; vec2 dir = vec2(cos(a), -sin(a)); vec2 q = p - s;
		float t = h_dot(q, dir), w = h_dot(q, vec2(-dir.y, dir.x));
		if (abs(t) < 260.0 && abs(w) < 260.0) star += exp(-abs(t) / 70.0) * 0.75 * exp(-w * w / (2.0 * 2.4 * 2.4));
	}
	o += star * 1.2 * vis * vec3(1.0, 0.8, 0.55);
	return o;
}




float hexdist(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 lens_flares(float X, float Y, float vis) {
	if (cFlare.x <= 0.0) return vec3(0.0);
	vec2 s = cSun.xy, c = vec2(960.0, 540.0), p = vec2(X, Y);
	vec2 outv = max(vec2(0, 0) - s, s - vec2(1920.0, 1080.0)); float dout = length(max(outv, 0.0));
	
	
	float I = cFlare.x * max(vis, 0.6 * saturate(dout / 150.0)) * exp(-dout / max(cFlare.z, 1.0));
	if (I <= 0.002) return vec3(0.0);
	
	vec3 o = vec3(0.0); vec2 q;
	q = p - (s + (c - s) * 0.42);  if (cFlare.y > 0.5 && h_dot(q, q) < 1549.0) o += saturate((34.0 - hexdist(q)) / 6.12000) * (0.55 + 0.45 * saturate(hexdist(q) / 34.0)) * 0.0700 * vec3(1.00, 0.62, 0.30);
	q = p - (s + (c - s) * 0.62);  if (cFlare.y > 1.5 && h_dot(q, q) < 4900.0) o += saturate((70.0 - length(q)) / 24.50000) * 0.0350 * vec3(0.95, 0.45, 0.25);
	q = p - (s + (c - s) * 0.86);  if (cFlare.y > 2.5 && h_dot(q, q) < 648.6) o += saturate((22.0 - hexdist(q)) / 3.96000) * (0.55 + 0.45 * saturate(hexdist(q) / 22.0)) * 0.0800 * vec3(1.00, 0.78, 0.45);
	q = p - (s + (c - s) * 1.18);  if (cFlare.y > 3.5 && h_dot(q, q) < 3623.4) o += saturate((52.0 - hexdist(q)) / 9.36000) * (0.55 + 0.45 * saturate(hexdist(q) / 52.0)) * 0.0500 * vec3(0.75, 0.50, 0.70);
	q = p - (s + (c - s) * 1.36);  if (cFlare.y > 4.5 && h_dot(q, q) < 20880.0) o += exp(-sq((length(q) - 120.0) / 7.20000)) * 0.0350 * vec3(1.00, 0.60, 0.35);
	q = p - (s + (c - s) * 1.55);  if (cFlare.y > 5.5 && h_dot(q, q) < 256.0) o += saturate((16.0 - length(q)) / 5.60000) * 0.0900 * vec3(1.00, 0.85, 0.55);
	q = p - (s + (c - s) * 1.78);  if (cFlare.y > 6.5 && h_dot(q, q) < 10854.0) o += saturate((90.0 - hexdist(q)) / 16.20000) * (0.55 + 0.45 * saturate(hexdist(q) / 90.0)) * 0.0300 * vec3(0.60, 0.45, 0.75);
	q = p - (s + (c - s) * 2.05);  if (cFlare.y > 7.5 && h_dot(q, q) < 1600.0) o += saturate((40.0 - length(q)) / 14.00000) * 0.0450 * vec3(1.00, 0.55, 0.30);
	
	float dy = Y - s.y;  if (abs(dy) < 32.0) o += exp(-sq(dy / 10.0)) * exp(-abs(X - s.x) / 650.0) * 0.10 * vec3(1.0, 0.6, 0.35);
	return o * I;
}





float own_pt(vec2 h, float mat) {
	vec4 a = T(sAux, h, FG_SZ);
	return abs(a.a * 255.0 - mat) < 0.5 ? T(sFg, h, FG_SZ).a : 0.0;
}
float own_alpha(vec2 p, float mat) {      
	vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y);
}
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm;
	vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0);
	if (outside <= 0.0) return 0.0;
	
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float nmap = N.x * dx + (-N.y) * dy;                       
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * nmap);    
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return max(1.0 - amb, 0.0) * cTopA.w * smoothstep(cTopU.w, cTopW.x, nu) + cTopA.rgb * saturate(nu);
}


const vec3 FILO_COL = vec3(1.0, 0.66, 0.30);
const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500, FILO_IN = 0.01725;
float filo_mat(vec2 p, float mat) { return h_step(abs(T(sAux, p, FG_SZ).a * 255.0 - mat), 0.5); }
vec2 filo_medio(vec2 h, float mat, vec3 N, vec3 L) {      
	float nr = length(L.xy) + 1e-4; vec2 d = vec2(L.x, -L.y) / nr; float s = 0, nm = N.x * d.x - N.y * d.y;
	 for (int k = 1; k <= 12; ++k) s += (13.0 - k) * filo_mat(floor(h + 0.5 + (d + vec2(-d.y, d.x) * (fmod(k, 2.0) - 0.5) * 0.9) * (k * FILO_W / 12.0)), mat);      
	float r = (1.0 - s / 78.0) * (0.35 + 0.65 * saturate(nm + 0.35));
	return vec2(r, FILO_IN * h_pow(saturate(0.6 + 0.4 * nm), 1.5) * saturate(nr)); }
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, vec3 amb) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (cSun.w > 0.5 && h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = amb + top_light(N, amb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.25) / 1.25);
	vec2 fm = filo_medio(h, mat, N, L);      
	E += (diff + fm.y * 4.0) * 0.55 * RIM_COL * HORA + fm.x * FILO_E * 2.3 * FILO_COL * HORA;
	spec += fm.y * 4.0 * 0.55 * 2.0 * RIM_COL * HORA + fm.x * fm.x * FILO_S * 1.2 * FILO_COL * HORA;
	int nl = int(cSun.w);
	if (nl > 0) {
		
		vec3 cen = vec3(0.0); float tot = 0;
		 for (int j = 0; j < nl; ++j) { cen += vec3(LZ(j).xy, 45.0) * LZ(j).z; tot += LZ(j).z; }
		cen /= max(tot, 1e-4);
		vec3 vc = vec3(cen.x - X, -(cen.y - Y), cen.z - Z);
		float rc = rim_side(h, mat, N, normalize(vc), 3.2);
		 for (int i = 0; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z);
			float d = length(v) + 1e-4; vec3 Lv = v / d;
			float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
			float df = saturate((h_dot(N, Lv) + 0.25) / 1.25);
			float k = att * LZ(i).z;
			E += (df + rc) * k * lcol(i);
			spec += rc * k * 0.12 * lcol(i);
		}
	}
	return alb * E + spec;
}
vec3 shade_prop(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), 4.0), own_pt(h - vec2(3, 0), 4.0), own_pt(h + vec2(0, 3), 4.0), own_pt(h - vec2(0, 3), 4.0));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), 4.0), own_pt(h - vec2(2, 2), 4.0), own_pt(h + vec2(2, -2), 4.0), own_pt(h - vec2(2, -2), 4.0));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, 4.0);      
	vec3 E = AMB_PROPS, spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.35) / 1.35);
	float r = rim_side(h, 4.0, N, L, 2.4) * 1.6;
	E += (diff + r) * 0.55 * SUN_PROPS_COL * HORA;
	spec += r * 0.55 * 0.08 * SUN_PROPS_COL * HORA;
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {        
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z_FENCE - Z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;
		float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float df = saturate((h_dot(N, Lv) + 0.35) / 1.35);
		E += df * att * LZ(i).z * 1.4 * FONDO * lcol(i);
	}
	return alb * E + spec;
}


vec3 fx_glow(vec2 h, float X, float Y, float fxa) {
	vec3 o = vec3(0.0);
	
	if (h.x >= cFxBox.x - 24 && h.x <= cFxBox.z + 24 && h.y >= cFxBox.y - 24 && h.y <= cFxBox.w + 24) {
		vec3 acc = vec3(0.0); float wsum = 0;
		 for (int k = 0; k < 12; ++k) {
			float odd = fmod(float(k), 2.0); float a = k * 0.5235988 + odd * 0.26; float r = odd > 0.5 ? 13.0 : 6.0;
			vec2 q = h + vec2(cos(a), sin(a)) * r;
			vec4 au = T(sAux, q, FG_SZ);
			if (abs(au.a * 255.0 - 5.0) < 0.5) {
				vec4 f = T(sFg, q, FG_SZ); vec3 l = lin(f.rgb / max(f.a, 1e-3)) * f.a * f.a;
				float g = h_dot(l, vec3(1, 1, 1)) / 3.0; acc += max(g + (l - g) * 1.6, 0.0);
			}
			wsum += 1.0;
		}
		o += acc / wsum * 0.7;
	}
	
	int nl = int(cSun.w); float ownc = 0;
	 for (int i = 0; i < nl; ++i) {
		ownc = max(ownc, LC(i).w);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y);
		 if (d2 < 120000.0) { float E = LZ(i).w * cGlowCol.w;
		o += E * (0.9 * exp(-d2 / (2.0 * 900.0)) / (6.2831853 * 900.0) + 0.5 * exp(-d2 / (2.0 * 4900.0)) / (6.2831853 * 4900.0)) * (LC(i).w > 0.5 ? LC(i).rgb : cGlowCol.rgb); }
	}
	return o * (1.0 - h_mix(0.75, 1.0, saturate(ownc)) * fxa) * cPool.y;      
}

vec3 tonemap_hue(vec3 c) {
	float m = max(c.r, max(c.g, c.b));
	float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m;
	return c * (m2 / max(m, 1e-6));
}


vec4 main_ps(vec2 vpos) {
	float hx = vpos.x, hy = vpos.y;
	float X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	float vis = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r;
	float fade = h_pow(cScroll2.y, 2.2);

	
	vec2 us = vec2(hx + 4.0 * cScroll.x, h_clamp(hy + 4.0 * cScroll.y, 0.0, 895.0));
	vec3 c = lin(T(sSky, us, SKY_SZ).rgb);
	
	c = sun_sky(c, X, Y);
	
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	if (us2.y < 200.0) { vec4 st = T(sStrip, us2, STRIP_SZ); c = c * (1.0 - st.a) + lin(st.rgb) * st.a; }
	
	vec4 fl = T(sFloor, us2, S2_SZ);
	if (fl.a > 0.0) {
		vec3 alb = lin(fl.rgb);
		vec3 col = alb;
		if (cSun.w > 0) {
			vec3 n = T(sFloorN, us2, S2_SZ).rgb * 2.0 - 1.0;
			col += apply_bg_light(alb, n, vec3(X, GROUND_Y, D0 * (1.0 - 1.0 / max(rd.y, 0.3))), 0.25);
		}
		c = c * (1.0 - fl.a) + col * fl.a;
	}
	
	vec2 up = plane_uv(hx, hy);
	vec4 pl = T(sPlane, up, S2_SZ);
	vec3 plc = lin(pl.rgb) * pl.a;
	if (pl.a > 0.0 && cSun.w > 0) {
		vec4 nd = T(sPlaneND, up, S2_SZ);
		plc += apply_bg_light(lin(pl.rgb), nd.rgb * 2.0 - 1.0, vec3(X, Y, Z_PLANE + (nd.a - 0.5) * 140.0), 0.8) * pl.a;
	}
	float gcore = glint_core(hx, hy, X, Y);
	plc += gcore * vec3(1.0, 0.86, 0.66);
	
	
	
	vec2 gb = textureLod(sGlow, vec2((hx + 0.5) * 0.25 / GQ_SZ.x, (hy + 0.5) * 0.25 / GQ_SZ.y), float(0)).rg;      
	float glow = gb.r * 0.9 + gb.g * 0.6;
	plc += glow * vec3(1.0, 0.70, 0.42);
	c = c * (1.0 - pl.a) + plc;
	
	vec2 uf = vec2(hx + 4.0 * cScroll.w, hy + 4.0 * cScroll2.x);
	if (uf.x >= 0 && uf.y >= 0 && uf.x < FENCE_SZ.x && uf.y < FENCE_SZ.y) {
		vec4 fe = T(sFence, uf, FENCE_SZ);
		if (fe.a > 0.0) {
			vec3 alb = lin(fe.rgb), col = alb;
			if (cSun.w > 0) col += apply_bg_light(alb, T(sFenceN, uf, FENCE_SZ).rgb * 2.0 - 1.0, vec3(X, Y, Z_FENCE), 0.3);
			c = c * (1.0 - fe.a) + col * fe.a;
		}
	}
	c *= fade;

	
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ);
	vec4 ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float a = fg.a;
	vec3 alb = a > 0.0 ? lin(saturate(fg.rgb / max(a, 1e-3))) : vec3(0.0);
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	if (mat == 4.0 && a > 0.0) c = c * (1.0 - a) + shade_prop(alb, N, (ax.b - 0.5) * 30.0, X, Y, h) * a;
	
	if (Y >= 780.0) {
		float g = exp(-(Y - 780.0) / 260.0) * exp(-sq((X - cSun.x) / 380.0)) * 0.22 * (mat == 4.0 && a > 0.0 ? saturate((Y - 780.0) / 60.0) : 1.0);
		c += g * (0.2 + h_dot(c, LUM)) * SUN_COL;
	}
	if (cPool.x > 0.0) {
		float dx = abs(X - cMisc.w), dy = abs(Y - (GROUND_Y + 10.0));
		float hw = 201.6 * sqrt(saturate(1.0 - sq(min(dy, 38.4) / 38.4)));
		float gx = saturate(0.5 + (201.6 - dx) / (2.5 * 26.0)), gy = saturate(0.5 + (38.4 - dy) / (2.5 * 26.0));
		float gg = gx * gy * gx * gy * (3.0 - 2.0 * gx) * (3.0 - 2.0 * gy);
		vec3 c0 = c; float I = cPool.x, k = saturate(gg * min(I, 1.5) / 1.5), lf = h_dot(c, LUM);
		c = c * (1.0 - 0.6 * k) + lf * 0.36 * k;
		vec3 pc = vec3(0.0); float pw = 0; int npl = int(cSun.w);
		 for (int q = 0; q < npl; ++q) { pc += lcol(q) * LZ(q).z; pw += LZ(q).z; }
		c += gg * (pw > 0.0 ? pc / pw : HADO_BLUE) * min(I, 3.0) * (0.08 + 0.8 * lf); c = h_mix(c0, c, FONDO);
	}
	float fxa = 0;
	if ((mat == 2.0 || mat == 3.0) && a > 0.0) {
		vec3 amb = mat == 2.0 ? cAmb0.rgb : cAmb1.rgb;
		float som = ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0 ? 1.0 : 0.0, tapa = h_mix(1.0 - a, h_pow(saturate(1.0 - a), 2.2), som);      
		vec3 cuerpo = shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, amb); cuerpo = h_mix(cuerpo, alb, som); c = c * tapa + cuerpo * (1.0 - tapa);
	}
	if (mat == 5.0 && a > 0.0) { c = c * (1.0 - a) + alb * a; fxa = a; }
	if (cSun.w > 0) c += fx_glow(h, X, Y, fxa) * ((mat == 2.0 || mat == 3.0 || mat == 5.0) && a > 0.0 ? 1.0 : FONDO);
	c += sun_flare(X, Y, vis);
	if (mat != 1.0) c += lens_flares(X, Y, vis) * (1.0 - 0.6 * (mat == 2.0 || mat == 3.0 ? a : 0.0));      
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a * T(sFg, hh - n, FG_SZ).a); }      
		}
	}
	if (mat == 1.0 && a > 0.0) o = o * (1.0 - a) + fg.rgb;      
	if (cPool.z == 1.0) o = vec3(mat / 6.0, a, 0);            
	return vec4(o, 1.0);
}


vec4 sunvis_ps(vec2 vpos) {
	float acc = 0, wsum = 0;
	vec2 s = vec2(cSun.x / 1.25, (cSun.y + 20.0) / 1.25);      
	float rh = SUN_R / 1.25;
	 for (int j = 0; j < 10; ++j)  for (int i = 0; i < 10; ++i) {
		vec2 o = (vec2(i, j) + 0.5) / 10.0 * 2.0 - 1.0;
		vec2 p = s + o * (rh + 2.0);
		float d = length(o * (rh + 2.0)) * 1.25;
		float w = saturate((SUN_R - d) / 2.0 + 0.5);
		if (w <= 0) continue;
		float onscreen = (p.y >= 0 && p.y < 896) ? 1.0 : 0.0;      
		acc += w * onscreen * (1.0 - front_alpha(p.x, p.y));
		wsum += w;
	}
	return vec4(acc / max(wsum, 1e-3), 0, 0, 1);
}


vec4 glint_ps(vec2 vpos) { return vec4(glint_core(vpos.x, vpos.y, vpos.x * 1.25, vpos.y * 1.25 - 20.0), 0, 0, 1); }

vec4 glq_ps(vec2 vpos) { vec2 P = floor(vpos) * 4.0; float a = 0;  for (int i = 0; i < 4; ++i) a += textureLod(sBlurIn, ((P + vec2((i % 2) != 0 ? 3.0 : 1.0, i > 1 ? 3.0 : 1.0)) / vec2(2048, 1024)), float(0)).r; return vec4(a * 0.25, a * 0.25, 0, 1); }
vec2 glq(vec2 vpos, vec2 dir) { vec2 P = floor(vpos) + 0.5; float a6 = 0, w6 = 0, a18 = 0, w18 = 0;
	 for (int i = -9; i <= 9; ++i) { float d = i * 4.0; vec2 v = textureLod(sBlurIn, (h_clamp(P + dir * i, 0.5, vec2(383.5, 223.5)) / GQ_SZ), float(0)).rg;
		float k18 = exp(-d * d / (2.0 * (14.4 * 14.4 - 1.5))); a18 += v.g * k18; w18 += k18; if (abs(d) <= 16.0) { float k6 = exp(-d * d / (2.0 * (4.8 * 4.8 - 1.5))); a6 += v.r * k6; w6 += k6; } }
	return vec2(a6 / w6, a18 / w18); }
vec4 glqh_ps(vec2 vpos) { return vec4(glq(vpos, vec2(1, 0)), 0, 1); }
vec4 glqv_ps(vec2 vpos) { return vec4(glq(vpos, vec2(0, 1)), 0, 1); }




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = glq_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_guile_glqh_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sSky;
uniform sampler2D sStrip;
uniform sampler2D sFloor;
uniform sampler2D sFloorN;
uniform sampler2D sPlane;
uniform sampler2D sPlaneND;
uniform sampler2D sPlaneG1;
uniform sampler2D sPlaneG2;
uniform sampler2D sFence;
uniform sampler2D sFenceN;
uniform sampler2D sSunVis;
uniform sampler2D sGlow;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cScroll uC[0]
#define cScroll2 uC[1]
#define cSun uC[2]
#define cFxBox uC[3]
#define cAmb0 uC[4]
#define cAmb1 uC[5]
#define cMisc uC[6]
#define cPool uC[7]
#define cGlowCol uC[8]
#define cFlare uC[9]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;







   
   
   
   
   
   


   
   
  
  

  
  
  

  
  
  
  
  
  
  
  
  
  
 
 
 
 

const vec2 SKY_SZ = vec2(2452, 896);
const vec2 S2_SZ = vec2(3412, 896);
const vec2 STRIP_SZ = vec2(3412, 200);
const vec2 FENCE_SZ = vec2(576, 576);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512), GQ_SZ = vec2(512, 256);
const float GROUND_Y = 982.0;
const float D0 = 900.0;
const float Z_PLANE = -295.832;      
const float Z_FENCE = -73.5017;      
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 lcol(int i) { return LC(i).w > 0.5 ? LC(i).rgb : HADO_BLUE; }
const vec3 SUN_COL = vec3(1.0, 0.62, 0.30);
const float SUN_R = 30.0;
const float FIELD_RANGE = 12.0;

const vec3 SUN_DIR = vec3(0.62, 0.22, -0.75);
const vec3 RIM_COL = vec3(1.0, 0.50, 0.14);
#define HORA max(vec3(0.0), 1.0 + vec3(cSun.z, cPool.w, cFlare.w))      

const vec3 AMB_PROPS = vec3(0.36, 0.30, 0.42);
const vec3 SUN_PROPS_COL = vec3(1.0, 0.6, 0.3);

const float FONDO = 0.800;      
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec2 plane_uv(float hx, float hy) {
	float u = hx + cMisc.y, v = hy + 4.0 * cScroll.z;
	
	float k = cScroll2.w;
	float s = (T(sPlaneG2, vec2(u, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	float u1 = u + s * k;
	s = (T(sPlaneG2, vec2(u1, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	return vec2(u + s * k, v);
}
float front_alpha(float hx, float hy) {      
	vec2 rd = rowdata(hy);
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	float sa = us2.y < 200.0 ? T(sStrip, us2, STRIP_SZ).a : 0.0;
	float pa = T(sPlane, plane_uv(hx, hy), S2_SZ).a;
	return 1.0 - (1.0 - sa) * (1.0 - pa);
}


void bg_light(inout vec3 E, inout vec3 Sp, vec3 n, vec3 P, float spec) {
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {
		vec3 v = vec3(LZ(i).x - P.x, -(LZ(i).y - P.y), 45.0 - P.z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;  if (d < 760.0) {
		float att = 1.0 / (1.0 + sq(d / 320.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float ndl = saturate((h_dot(n, Lv) + 0.15) / 1.15);
		float k = att * LZ(i).z * 1.4;
		E += ndl * k * lcol(i);
		if (spec > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); Sp += h_pow(saturate(h_dot(n, H)), 24.0) * k * spec * lcol(i); } }
	}
}
vec3 apply_bg_light(vec3 alb, vec3 n, vec3 P, float spec) {
	vec3 E = vec3(0.0), Sp = vec3(0.0); bg_light(E, Sp, n, P, spec);
	return (alb * E + Sp * (0.3 + alb)) * FONDO;
}


float glint_core(float hx, float hy, float X, float Y) {
	vec2 uv = plane_uv(hx, hy);
	vec4 g1 = T(sPlaneG1, uv, S2_SZ), g2 = T(sPlaneG2, uv, S2_SZ);
	float a = T(sPlane, uv, S2_SZ).a;
	if (a <= 0.0 || (g1.a <= 0.01 && g2.r <= 0.01)) return 0.0;
	vec3 N = normalize(g1.rgb * 2.0 - 1.0);
	vec3 V = normalize(vec3(960.0 - X, -(540.0 - Y), 2400.0));
	vec3 H = normalize(V + normalize(vec3(0.8, 0.3, 0.3)));
	float nh = h_pow(saturate(h_dot(N, H)), 60.0);
	float t = saturate((nh - 0.22) / (0.85 - 0.22));
	float g = g1.a * t * t * (3.0 - 2.0 * t) * 5.0;
	float ds = g2.g - cMisc.x;
	float prof = exp(-sq(ds / 0.035)) + 0.55 * exp(-max(-ds, 0.0) / 0.16) * (ds < 0.0 ? 1.0 : 0.0);
	return (g + g2.r * prof * 3.2) * a;
}


vec3 sun_sky(vec3 c, float X, float Y) {
	float d = length(vec2(X, Y) - cSun.xy);
	float disc = saturate((SUN_R - d) / 2.0 + 0.5);
	float halo = 0.8 * exp(-sq(d / (SUN_R * 2.0))) + 0.25 * exp(-sq(d / (SUN_R * 6.0))) + 0.08 * exp(-sq(d / (SUN_R * 14.0)));
	c = c * (1.0 - disc) + disc * vec3(1.0, 0.93, 0.78) * 6.0;
	return c + halo * SUN_COL * 1.1;
}
float blurdisc(float d, float s) {           
	if (s < SUN_R * 0.5) return saturate(0.5 - (d - SUN_R) / (2.5 * s));
	return (1.0 - exp(-SUN_R * SUN_R / (2.0 * s * s))) * exp(-d * d / (2.0 * s * s + SUN_R * SUN_R));
}
vec3 sun_flare(float X, float Y, float vis) {
	if (vis <= 0.002) return vec3(0.0);
	vec2 p = vec2(X, Y), s = cSun.xy; float d = length(p - s);
	vec3 o = (blurdisc(d, 8.0) * 2.5 + blurdisc(d, 30.0) * 5.0 + blurdisc(d, 90.0) * 16.0) * vis * SUN_COL * 0.9;
	float dy = Y - s.y;
	if (abs(dy) <= 30.0) o += exp(-sq(dy / 7.0)) * exp(-abs(X - s.x) / 420.0) * 0.55 * vis * vec3(1.0, 0.55, 0.35);
	float star = 0;
	 for (int k = 0; k < 3; ++k) {
		float a = k * 1.0471976; vec2 dir = vec2(cos(a), -sin(a)); vec2 q = p - s;
		float t = h_dot(q, dir), w = h_dot(q, vec2(-dir.y, dir.x));
		if (abs(t) < 260.0 && abs(w) < 260.0) star += exp(-abs(t) / 70.0) * 0.75 * exp(-w * w / (2.0 * 2.4 * 2.4));
	}
	o += star * 1.2 * vis * vec3(1.0, 0.8, 0.55);
	return o;
}




float hexdist(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 lens_flares(float X, float Y, float vis) {
	if (cFlare.x <= 0.0) return vec3(0.0);
	vec2 s = cSun.xy, c = vec2(960.0, 540.0), p = vec2(X, Y);
	vec2 outv = max(vec2(0, 0) - s, s - vec2(1920.0, 1080.0)); float dout = length(max(outv, 0.0));
	
	
	float I = cFlare.x * max(vis, 0.6 * saturate(dout / 150.0)) * exp(-dout / max(cFlare.z, 1.0));
	if (I <= 0.002) return vec3(0.0);
	
	vec3 o = vec3(0.0); vec2 q;
	q = p - (s + (c - s) * 0.42);  if (cFlare.y > 0.5 && h_dot(q, q) < 1549.0) o += saturate((34.0 - hexdist(q)) / 6.12000) * (0.55 + 0.45 * saturate(hexdist(q) / 34.0)) * 0.0700 * vec3(1.00, 0.62, 0.30);
	q = p - (s + (c - s) * 0.62);  if (cFlare.y > 1.5 && h_dot(q, q) < 4900.0) o += saturate((70.0 - length(q)) / 24.50000) * 0.0350 * vec3(0.95, 0.45, 0.25);
	q = p - (s + (c - s) * 0.86);  if (cFlare.y > 2.5 && h_dot(q, q) < 648.6) o += saturate((22.0 - hexdist(q)) / 3.96000) * (0.55 + 0.45 * saturate(hexdist(q) / 22.0)) * 0.0800 * vec3(1.00, 0.78, 0.45);
	q = p - (s + (c - s) * 1.18);  if (cFlare.y > 3.5 && h_dot(q, q) < 3623.4) o += saturate((52.0 - hexdist(q)) / 9.36000) * (0.55 + 0.45 * saturate(hexdist(q) / 52.0)) * 0.0500 * vec3(0.75, 0.50, 0.70);
	q = p - (s + (c - s) * 1.36);  if (cFlare.y > 4.5 && h_dot(q, q) < 20880.0) o += exp(-sq((length(q) - 120.0) / 7.20000)) * 0.0350 * vec3(1.00, 0.60, 0.35);
	q = p - (s + (c - s) * 1.55);  if (cFlare.y > 5.5 && h_dot(q, q) < 256.0) o += saturate((16.0 - length(q)) / 5.60000) * 0.0900 * vec3(1.00, 0.85, 0.55);
	q = p - (s + (c - s) * 1.78);  if (cFlare.y > 6.5 && h_dot(q, q) < 10854.0) o += saturate((90.0 - hexdist(q)) / 16.20000) * (0.55 + 0.45 * saturate(hexdist(q) / 90.0)) * 0.0300 * vec3(0.60, 0.45, 0.75);
	q = p - (s + (c - s) * 2.05);  if (cFlare.y > 7.5 && h_dot(q, q) < 1600.0) o += saturate((40.0 - length(q)) / 14.00000) * 0.0450 * vec3(1.00, 0.55, 0.30);
	
	float dy = Y - s.y;  if (abs(dy) < 32.0) o += exp(-sq(dy / 10.0)) * exp(-abs(X - s.x) / 650.0) * 0.10 * vec3(1.0, 0.6, 0.35);
	return o * I;
}





float own_pt(vec2 h, float mat) {
	vec4 a = T(sAux, h, FG_SZ);
	return abs(a.a * 255.0 - mat) < 0.5 ? T(sFg, h, FG_SZ).a : 0.0;
}
float own_alpha(vec2 p, float mat) {      
	vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y);
}
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm;
	vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0);
	if (outside <= 0.0) return 0.0;
	
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float nmap = N.x * dx + (-N.y) * dy;                       
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * nmap);    
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return max(1.0 - amb, 0.0) * cTopA.w * smoothstep(cTopU.w, cTopW.x, nu) + cTopA.rgb * saturate(nu);
}


const vec3 FILO_COL = vec3(1.0, 0.66, 0.30);
const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500, FILO_IN = 0.01725;
float filo_mat(vec2 p, float mat) { return h_step(abs(T(sAux, p, FG_SZ).a * 255.0 - mat), 0.5); }
vec2 filo_medio(vec2 h, float mat, vec3 N, vec3 L) {      
	float nr = length(L.xy) + 1e-4; vec2 d = vec2(L.x, -L.y) / nr; float s = 0, nm = N.x * d.x - N.y * d.y;
	 for (int k = 1; k <= 12; ++k) s += (13.0 - k) * filo_mat(floor(h + 0.5 + (d + vec2(-d.y, d.x) * (fmod(k, 2.0) - 0.5) * 0.9) * (k * FILO_W / 12.0)), mat);      
	float r = (1.0 - s / 78.0) * (0.35 + 0.65 * saturate(nm + 0.35));
	return vec2(r, FILO_IN * h_pow(saturate(0.6 + 0.4 * nm), 1.5) * saturate(nr)); }
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, vec3 amb) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (cSun.w > 0.5 && h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = amb + top_light(N, amb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.25) / 1.25);
	vec2 fm = filo_medio(h, mat, N, L);      
	E += (diff + fm.y * 4.0) * 0.55 * RIM_COL * HORA + fm.x * FILO_E * 2.3 * FILO_COL * HORA;
	spec += fm.y * 4.0 * 0.55 * 2.0 * RIM_COL * HORA + fm.x * fm.x * FILO_S * 1.2 * FILO_COL * HORA;
	int nl = int(cSun.w);
	if (nl > 0) {
		
		vec3 cen = vec3(0.0); float tot = 0;
		 for (int j = 0; j < nl; ++j) { cen += vec3(LZ(j).xy, 45.0) * LZ(j).z; tot += LZ(j).z; }
		cen /= max(tot, 1e-4);
		vec3 vc = vec3(cen.x - X, -(cen.y - Y), cen.z - Z);
		float rc = rim_side(h, mat, N, normalize(vc), 3.2);
		 for (int i = 0; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z);
			float d = length(v) + 1e-4; vec3 Lv = v / d;
			float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
			float df = saturate((h_dot(N, Lv) + 0.25) / 1.25);
			float k = att * LZ(i).z;
			E += (df + rc) * k * lcol(i);
			spec += rc * k * 0.12 * lcol(i);
		}
	}
	return alb * E + spec;
}
vec3 shade_prop(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), 4.0), own_pt(h - vec2(3, 0), 4.0), own_pt(h + vec2(0, 3), 4.0), own_pt(h - vec2(0, 3), 4.0));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), 4.0), own_pt(h - vec2(2, 2), 4.0), own_pt(h + vec2(2, -2), 4.0), own_pt(h - vec2(2, -2), 4.0));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, 4.0);      
	vec3 E = AMB_PROPS, spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.35) / 1.35);
	float r = rim_side(h, 4.0, N, L, 2.4) * 1.6;
	E += (diff + r) * 0.55 * SUN_PROPS_COL * HORA;
	spec += r * 0.55 * 0.08 * SUN_PROPS_COL * HORA;
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {        
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z_FENCE - Z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;
		float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float df = saturate((h_dot(N, Lv) + 0.35) / 1.35);
		E += df * att * LZ(i).z * 1.4 * FONDO * lcol(i);
	}
	return alb * E + spec;
}


vec3 fx_glow(vec2 h, float X, float Y, float fxa) {
	vec3 o = vec3(0.0);
	
	if (h.x >= cFxBox.x - 24 && h.x <= cFxBox.z + 24 && h.y >= cFxBox.y - 24 && h.y <= cFxBox.w + 24) {
		vec3 acc = vec3(0.0); float wsum = 0;
		 for (int k = 0; k < 12; ++k) {
			float odd = fmod(float(k), 2.0); float a = k * 0.5235988 + odd * 0.26; float r = odd > 0.5 ? 13.0 : 6.0;
			vec2 q = h + vec2(cos(a), sin(a)) * r;
			vec4 au = T(sAux, q, FG_SZ);
			if (abs(au.a * 255.0 - 5.0) < 0.5) {
				vec4 f = T(sFg, q, FG_SZ); vec3 l = lin(f.rgb / max(f.a, 1e-3)) * f.a * f.a;
				float g = h_dot(l, vec3(1, 1, 1)) / 3.0; acc += max(g + (l - g) * 1.6, 0.0);
			}
			wsum += 1.0;
		}
		o += acc / wsum * 0.7;
	}
	
	int nl = int(cSun.w); float ownc = 0;
	 for (int i = 0; i < nl; ++i) {
		ownc = max(ownc, LC(i).w);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y);
		 if (d2 < 120000.0) { float E = LZ(i).w * cGlowCol.w;
		o += E * (0.9 * exp(-d2 / (2.0 * 900.0)) / (6.2831853 * 900.0) + 0.5 * exp(-d2 / (2.0 * 4900.0)) / (6.2831853 * 4900.0)) * (LC(i).w > 0.5 ? LC(i).rgb : cGlowCol.rgb); }
	}
	return o * (1.0 - h_mix(0.75, 1.0, saturate(ownc)) * fxa) * cPool.y;      
}

vec3 tonemap_hue(vec3 c) {
	float m = max(c.r, max(c.g, c.b));
	float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m;
	return c * (m2 / max(m, 1e-6));
}


vec4 main_ps(vec2 vpos) {
	float hx = vpos.x, hy = vpos.y;
	float X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	float vis = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r;
	float fade = h_pow(cScroll2.y, 2.2);

	
	vec2 us = vec2(hx + 4.0 * cScroll.x, h_clamp(hy + 4.0 * cScroll.y, 0.0, 895.0));
	vec3 c = lin(T(sSky, us, SKY_SZ).rgb);
	
	c = sun_sky(c, X, Y);
	
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	if (us2.y < 200.0) { vec4 st = T(sStrip, us2, STRIP_SZ); c = c * (1.0 - st.a) + lin(st.rgb) * st.a; }
	
	vec4 fl = T(sFloor, us2, S2_SZ);
	if (fl.a > 0.0) {
		vec3 alb = lin(fl.rgb);
		vec3 col = alb;
		if (cSun.w > 0) {
			vec3 n = T(sFloorN, us2, S2_SZ).rgb * 2.0 - 1.0;
			col += apply_bg_light(alb, n, vec3(X, GROUND_Y, D0 * (1.0 - 1.0 / max(rd.y, 0.3))), 0.25);
		}
		c = c * (1.0 - fl.a) + col * fl.a;
	}
	
	vec2 up = plane_uv(hx, hy);
	vec4 pl = T(sPlane, up, S2_SZ);
	vec3 plc = lin(pl.rgb) * pl.a;
	if (pl.a > 0.0 && cSun.w > 0) {
		vec4 nd = T(sPlaneND, up, S2_SZ);
		plc += apply_bg_light(lin(pl.rgb), nd.rgb * 2.0 - 1.0, vec3(X, Y, Z_PLANE + (nd.a - 0.5) * 140.0), 0.8) * pl.a;
	}
	float gcore = glint_core(hx, hy, X, Y);
	plc += gcore * vec3(1.0, 0.86, 0.66);
	
	
	
	vec2 gb = textureLod(sGlow, vec2((hx + 0.5) * 0.25 / GQ_SZ.x, (hy + 0.5) * 0.25 / GQ_SZ.y), float(0)).rg;      
	float glow = gb.r * 0.9 + gb.g * 0.6;
	plc += glow * vec3(1.0, 0.70, 0.42);
	c = c * (1.0 - pl.a) + plc;
	
	vec2 uf = vec2(hx + 4.0 * cScroll.w, hy + 4.0 * cScroll2.x);
	if (uf.x >= 0 && uf.y >= 0 && uf.x < FENCE_SZ.x && uf.y < FENCE_SZ.y) {
		vec4 fe = T(sFence, uf, FENCE_SZ);
		if (fe.a > 0.0) {
			vec3 alb = lin(fe.rgb), col = alb;
			if (cSun.w > 0) col += apply_bg_light(alb, T(sFenceN, uf, FENCE_SZ).rgb * 2.0 - 1.0, vec3(X, Y, Z_FENCE), 0.3);
			c = c * (1.0 - fe.a) + col * fe.a;
		}
	}
	c *= fade;

	
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ);
	vec4 ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float a = fg.a;
	vec3 alb = a > 0.0 ? lin(saturate(fg.rgb / max(a, 1e-3))) : vec3(0.0);
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	if (mat == 4.0 && a > 0.0) c = c * (1.0 - a) + shade_prop(alb, N, (ax.b - 0.5) * 30.0, X, Y, h) * a;
	
	if (Y >= 780.0) {
		float g = exp(-(Y - 780.0) / 260.0) * exp(-sq((X - cSun.x) / 380.0)) * 0.22 * (mat == 4.0 && a > 0.0 ? saturate((Y - 780.0) / 60.0) : 1.0);
		c += g * (0.2 + h_dot(c, LUM)) * SUN_COL;
	}
	if (cPool.x > 0.0) {
		float dx = abs(X - cMisc.w), dy = abs(Y - (GROUND_Y + 10.0));
		float hw = 201.6 * sqrt(saturate(1.0 - sq(min(dy, 38.4) / 38.4)));
		float gx = saturate(0.5 + (201.6 - dx) / (2.5 * 26.0)), gy = saturate(0.5 + (38.4 - dy) / (2.5 * 26.0));
		float gg = gx * gy * gx * gy * (3.0 - 2.0 * gx) * (3.0 - 2.0 * gy);
		vec3 c0 = c; float I = cPool.x, k = saturate(gg * min(I, 1.5) / 1.5), lf = h_dot(c, LUM);
		c = c * (1.0 - 0.6 * k) + lf * 0.36 * k;
		vec3 pc = vec3(0.0); float pw = 0; int npl = int(cSun.w);
		 for (int q = 0; q < npl; ++q) { pc += lcol(q) * LZ(q).z; pw += LZ(q).z; }
		c += gg * (pw > 0.0 ? pc / pw : HADO_BLUE) * min(I, 3.0) * (0.08 + 0.8 * lf); c = h_mix(c0, c, FONDO);
	}
	float fxa = 0;
	if ((mat == 2.0 || mat == 3.0) && a > 0.0) {
		vec3 amb = mat == 2.0 ? cAmb0.rgb : cAmb1.rgb;
		float som = ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0 ? 1.0 : 0.0, tapa = h_mix(1.0 - a, h_pow(saturate(1.0 - a), 2.2), som);      
		vec3 cuerpo = shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, amb); cuerpo = h_mix(cuerpo, alb, som); c = c * tapa + cuerpo * (1.0 - tapa);
	}
	if (mat == 5.0 && a > 0.0) { c = c * (1.0 - a) + alb * a; fxa = a; }
	if (cSun.w > 0) c += fx_glow(h, X, Y, fxa) * ((mat == 2.0 || mat == 3.0 || mat == 5.0) && a > 0.0 ? 1.0 : FONDO);
	c += sun_flare(X, Y, vis);
	if (mat != 1.0) c += lens_flares(X, Y, vis) * (1.0 - 0.6 * (mat == 2.0 || mat == 3.0 ? a : 0.0));      
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a * T(sFg, hh - n, FG_SZ).a); }      
		}
	}
	if (mat == 1.0 && a > 0.0) o = o * (1.0 - a) + fg.rgb;      
	if (cPool.z == 1.0) o = vec3(mat / 6.0, a, 0);            
	return vec4(o, 1.0);
}


vec4 sunvis_ps(vec2 vpos) {
	float acc = 0, wsum = 0;
	vec2 s = vec2(cSun.x / 1.25, (cSun.y + 20.0) / 1.25);      
	float rh = SUN_R / 1.25;
	 for (int j = 0; j < 10; ++j)  for (int i = 0; i < 10; ++i) {
		vec2 o = (vec2(i, j) + 0.5) / 10.0 * 2.0 - 1.0;
		vec2 p = s + o * (rh + 2.0);
		float d = length(o * (rh + 2.0)) * 1.25;
		float w = saturate((SUN_R - d) / 2.0 + 0.5);
		if (w <= 0) continue;
		float onscreen = (p.y >= 0 && p.y < 896) ? 1.0 : 0.0;      
		acc += w * onscreen * (1.0 - front_alpha(p.x, p.y));
		wsum += w;
	}
	return vec4(acc / max(wsum, 1e-3), 0, 0, 1);
}


vec4 glint_ps(vec2 vpos) { return vec4(glint_core(vpos.x, vpos.y, vpos.x * 1.25, vpos.y * 1.25 - 20.0), 0, 0, 1); }

vec4 glq_ps(vec2 vpos) { vec2 P = floor(vpos) * 4.0; float a = 0;  for (int i = 0; i < 4; ++i) a += textureLod(sBlurIn, ((P + vec2((i % 2) != 0 ? 3.0 : 1.0, i > 1 ? 3.0 : 1.0)) / vec2(2048, 1024)), float(0)).r; return vec4(a * 0.25, a * 0.25, 0, 1); }
vec2 glq(vec2 vpos, vec2 dir) { vec2 P = floor(vpos) + 0.5; float a6 = 0, w6 = 0, a18 = 0, w18 = 0;
	 for (int i = -9; i <= 9; ++i) { float d = i * 4.0; vec2 v = textureLod(sBlurIn, (h_clamp(P + dir * i, 0.5, vec2(383.5, 223.5)) / GQ_SZ), float(0)).rg;
		float k18 = exp(-d * d / (2.0 * (14.4 * 14.4 - 1.5))); a18 += v.g * k18; w18 += k18; if (abs(d) <= 16.0) { float k6 = exp(-d * d / (2.0 * (4.8 * 4.8 - 1.5))); a6 += v.r * k6; w6 += k6; } }
	return vec2(a6 / w6, a18 / w18); }
vec4 glqh_ps(vec2 vpos) { return vec4(glq(vpos, vec2(1, 0)), 0, 1); }
vec4 glqv_ps(vec2 vpos) { return vec4(glq(vpos, vec2(0, 1)), 0, 1); }




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = glqh_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_guile_glqv_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sSky;
uniform sampler2D sStrip;
uniform sampler2D sFloor;
uniform sampler2D sFloorN;
uniform sampler2D sPlane;
uniform sampler2D sPlaneND;
uniform sampler2D sPlaneG1;
uniform sampler2D sPlaneG2;
uniform sampler2D sFence;
uniform sampler2D sFenceN;
uniform sampler2D sSunVis;
uniform sampler2D sGlow;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cScroll uC[0]
#define cScroll2 uC[1]
#define cSun uC[2]
#define cFxBox uC[3]
#define cAmb0 uC[4]
#define cAmb1 uC[5]
#define cMisc uC[6]
#define cPool uC[7]
#define cGlowCol uC[8]
#define cFlare uC[9]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;







   
   
   
   
   
   


   
   
  
  

  
  
  

  
  
  
  
  
  
  
  
  
  
 
 
 
 

const vec2 SKY_SZ = vec2(2452, 896);
const vec2 S2_SZ = vec2(3412, 896);
const vec2 STRIP_SZ = vec2(3412, 200);
const vec2 FENCE_SZ = vec2(576, 576);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512), GQ_SZ = vec2(512, 256);
const float GROUND_Y = 982.0;
const float D0 = 900.0;
const float Z_PLANE = -295.832;      
const float Z_FENCE = -73.5017;      
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
vec3 lcol(int i) { return LC(i).w > 0.5 ? LC(i).rgb : HADO_BLUE; }
const vec3 SUN_COL = vec3(1.0, 0.62, 0.30);
const float SUN_R = 30.0;
const float FIELD_RANGE = 12.0;

const vec3 SUN_DIR = vec3(0.62, 0.22, -0.75);
const vec3 RIM_COL = vec3(1.0, 0.50, 0.14);
#define HORA max(vec3(0.0), 1.0 + vec3(cSun.z, cPool.w, cFlare.w))      

const vec3 AMB_PROPS = vec3(0.36, 0.30, 0.42);
const vec3 SUN_PROPS_COL = vec3(1.0, 0.6, 0.3);

const float FONDO = 0.800;      
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }


vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec2 plane_uv(float hx, float hy) {
	float u = hx + cMisc.y, v = hy + 4.0 * cScroll.z;
	
	float k = cScroll2.w;
	float s = (T(sPlaneG2, vec2(u, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	float u1 = u + s * k;
	s = (T(sPlaneG2, vec2(u1, v), S2_SZ).b * 2.0 - 1.0) * FIELD_RANGE;
	return vec2(u + s * k, v);
}
float front_alpha(float hx, float hy) {      
	vec2 rd = rowdata(hy);
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	float sa = us2.y < 200.0 ? T(sStrip, us2, STRIP_SZ).a : 0.0;
	float pa = T(sPlane, plane_uv(hx, hy), S2_SZ).a;
	return 1.0 - (1.0 - sa) * (1.0 - pa);
}


void bg_light(inout vec3 E, inout vec3 Sp, vec3 n, vec3 P, float spec) {
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {
		vec3 v = vec3(LZ(i).x - P.x, -(LZ(i).y - P.y), 45.0 - P.z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;  if (d < 760.0) {
		float att = 1.0 / (1.0 + sq(d / 320.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float ndl = saturate((h_dot(n, Lv) + 0.15) / 1.15);
		float k = att * LZ(i).z * 1.4;
		E += ndl * k * lcol(i);
		if (spec > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); Sp += h_pow(saturate(h_dot(n, H)), 24.0) * k * spec * lcol(i); } }
	}
}
vec3 apply_bg_light(vec3 alb, vec3 n, vec3 P, float spec) {
	vec3 E = vec3(0.0), Sp = vec3(0.0); bg_light(E, Sp, n, P, spec);
	return (alb * E + Sp * (0.3 + alb)) * FONDO;
}


float glint_core(float hx, float hy, float X, float Y) {
	vec2 uv = plane_uv(hx, hy);
	vec4 g1 = T(sPlaneG1, uv, S2_SZ), g2 = T(sPlaneG2, uv, S2_SZ);
	float a = T(sPlane, uv, S2_SZ).a;
	if (a <= 0.0 || (g1.a <= 0.01 && g2.r <= 0.01)) return 0.0;
	vec3 N = normalize(g1.rgb * 2.0 - 1.0);
	vec3 V = normalize(vec3(960.0 - X, -(540.0 - Y), 2400.0));
	vec3 H = normalize(V + normalize(vec3(0.8, 0.3, 0.3)));
	float nh = h_pow(saturate(h_dot(N, H)), 60.0);
	float t = saturate((nh - 0.22) / (0.85 - 0.22));
	float g = g1.a * t * t * (3.0 - 2.0 * t) * 5.0;
	float ds = g2.g - cMisc.x;
	float prof = exp(-sq(ds / 0.035)) + 0.55 * exp(-max(-ds, 0.0) / 0.16) * (ds < 0.0 ? 1.0 : 0.0);
	return (g + g2.r * prof * 3.2) * a;
}


vec3 sun_sky(vec3 c, float X, float Y) {
	float d = length(vec2(X, Y) - cSun.xy);
	float disc = saturate((SUN_R - d) / 2.0 + 0.5);
	float halo = 0.8 * exp(-sq(d / (SUN_R * 2.0))) + 0.25 * exp(-sq(d / (SUN_R * 6.0))) + 0.08 * exp(-sq(d / (SUN_R * 14.0)));
	c = c * (1.0 - disc) + disc * vec3(1.0, 0.93, 0.78) * 6.0;
	return c + halo * SUN_COL * 1.1;
}
float blurdisc(float d, float s) {           
	if (s < SUN_R * 0.5) return saturate(0.5 - (d - SUN_R) / (2.5 * s));
	return (1.0 - exp(-SUN_R * SUN_R / (2.0 * s * s))) * exp(-d * d / (2.0 * s * s + SUN_R * SUN_R));
}
vec3 sun_flare(float X, float Y, float vis) {
	if (vis <= 0.002) return vec3(0.0);
	vec2 p = vec2(X, Y), s = cSun.xy; float d = length(p - s);
	vec3 o = (blurdisc(d, 8.0) * 2.5 + blurdisc(d, 30.0) * 5.0 + blurdisc(d, 90.0) * 16.0) * vis * SUN_COL * 0.9;
	float dy = Y - s.y;
	if (abs(dy) <= 30.0) o += exp(-sq(dy / 7.0)) * exp(-abs(X - s.x) / 420.0) * 0.55 * vis * vec3(1.0, 0.55, 0.35);
	float star = 0;
	 for (int k = 0; k < 3; ++k) {
		float a = k * 1.0471976; vec2 dir = vec2(cos(a), -sin(a)); vec2 q = p - s;
		float t = h_dot(q, dir), w = h_dot(q, vec2(-dir.y, dir.x));
		if (abs(t) < 260.0 && abs(w) < 260.0) star += exp(-abs(t) / 70.0) * 0.75 * exp(-w * w / (2.0 * 2.4 * 2.4));
	}
	o += star * 1.2 * vis * vec3(1.0, 0.8, 0.55);
	return o;
}




float hexdist(vec2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }
vec3 lens_flares(float X, float Y, float vis) {
	if (cFlare.x <= 0.0) return vec3(0.0);
	vec2 s = cSun.xy, c = vec2(960.0, 540.0), p = vec2(X, Y);
	vec2 outv = max(vec2(0, 0) - s, s - vec2(1920.0, 1080.0)); float dout = length(max(outv, 0.0));
	
	
	float I = cFlare.x * max(vis, 0.6 * saturate(dout / 150.0)) * exp(-dout / max(cFlare.z, 1.0));
	if (I <= 0.002) return vec3(0.0);
	
	vec3 o = vec3(0.0); vec2 q;
	q = p - (s + (c - s) * 0.42);  if (cFlare.y > 0.5 && h_dot(q, q) < 1549.0) o += saturate((34.0 - hexdist(q)) / 6.12000) * (0.55 + 0.45 * saturate(hexdist(q) / 34.0)) * 0.0700 * vec3(1.00, 0.62, 0.30);
	q = p - (s + (c - s) * 0.62);  if (cFlare.y > 1.5 && h_dot(q, q) < 4900.0) o += saturate((70.0 - length(q)) / 24.50000) * 0.0350 * vec3(0.95, 0.45, 0.25);
	q = p - (s + (c - s) * 0.86);  if (cFlare.y > 2.5 && h_dot(q, q) < 648.6) o += saturate((22.0 - hexdist(q)) / 3.96000) * (0.55 + 0.45 * saturate(hexdist(q) / 22.0)) * 0.0800 * vec3(1.00, 0.78, 0.45);
	q = p - (s + (c - s) * 1.18);  if (cFlare.y > 3.5 && h_dot(q, q) < 3623.4) o += saturate((52.0 - hexdist(q)) / 9.36000) * (0.55 + 0.45 * saturate(hexdist(q) / 52.0)) * 0.0500 * vec3(0.75, 0.50, 0.70);
	q = p - (s + (c - s) * 1.36);  if (cFlare.y > 4.5 && h_dot(q, q) < 20880.0) o += exp(-sq((length(q) - 120.0) / 7.20000)) * 0.0350 * vec3(1.00, 0.60, 0.35);
	q = p - (s + (c - s) * 1.55);  if (cFlare.y > 5.5 && h_dot(q, q) < 256.0) o += saturate((16.0 - length(q)) / 5.60000) * 0.0900 * vec3(1.00, 0.85, 0.55);
	q = p - (s + (c - s) * 1.78);  if (cFlare.y > 6.5 && h_dot(q, q) < 10854.0) o += saturate((90.0 - hexdist(q)) / 16.20000) * (0.55 + 0.45 * saturate(hexdist(q) / 90.0)) * 0.0300 * vec3(0.60, 0.45, 0.75);
	q = p - (s + (c - s) * 2.05);  if (cFlare.y > 7.5 && h_dot(q, q) < 1600.0) o += saturate((40.0 - length(q)) / 14.00000) * 0.0450 * vec3(1.00, 0.55, 0.30);
	
	float dy = Y - s.y;  if (abs(dy) < 32.0) o += exp(-sq(dy / 10.0)) * exp(-abs(X - s.x) / 650.0) * 0.10 * vec3(1.0, 0.6, 0.35);
	return o * I;
}





float own_pt(vec2 h, float mat) {
	vec4 a = T(sAux, h, FG_SZ);
	return abs(a.a * 255.0 - mat) < 0.5 ? T(sFg, h, FG_SZ).a : 0.0;
}
float own_alpha(vec2 p, float mat) {      
	vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y);
}
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_side(vec2 h, float mat, vec3 N, vec3 L, float width_hd) {
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm;
	vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0);
	if (outside <= 0.0) return 0.0;
	
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float nmap = N.x * dx + (-N.y) * dy;                       
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * nmap);    
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}


vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return max(1.0 - amb, 0.0) * cTopA.w * smoothstep(cTopU.w, cTopW.x, nu) + cTopA.rgb * saturate(nu);
}


const vec3 FILO_COL = vec3(1.0, 0.66, 0.30);
const float FILO_W = 15.00, FILO_E = 1.000, FILO_S = 0.500, FILO_IN = 0.01725;
float filo_mat(vec2 p, float mat) { return h_step(abs(T(sAux, p, FG_SZ).a * 255.0 - mat), 0.5); }
vec2 filo_medio(vec2 h, float mat, vec3 N, vec3 L) {      
	float nr = length(L.xy) + 1e-4; vec2 d = vec2(L.x, -L.y) / nr; float s = 0, nm = N.x * d.x - N.y * d.y;
	 for (int k = 1; k <= 12; ++k) s += (13.0 - k) * filo_mat(floor(h + 0.5 + (d + vec2(-d.y, d.x) * (fmod(k, 2.0) - 0.5) * 0.9) * (k * FILO_W / 12.0)), mat);      
	float r = (1.0 - s / 78.0) * (0.35 + 0.65 * saturate(nm + 0.35));
	return vec2(r, FILO_IN * h_pow(saturate(0.6 + 0.4 * nm), 1.5) * saturate(nr)); }
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, vec3 amb) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (cSun.w > 0.5 && h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = amb + top_light(N, amb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.25) / 1.25);
	vec2 fm = filo_medio(h, mat, N, L);      
	E += (diff + fm.y * 4.0) * 0.55 * RIM_COL * HORA + fm.x * FILO_E * 2.3 * FILO_COL * HORA;
	spec += fm.y * 4.0 * 0.55 * 2.0 * RIM_COL * HORA + fm.x * fm.x * FILO_S * 1.2 * FILO_COL * HORA;
	int nl = int(cSun.w);
	if (nl > 0) {
		
		vec3 cen = vec3(0.0); float tot = 0;
		 for (int j = 0; j < nl; ++j) { cen += vec3(LZ(j).xy, 45.0) * LZ(j).z; tot += LZ(j).z; }
		cen /= max(tot, 1e-4);
		vec3 vc = vec3(cen.x - X, -(cen.y - Y), cen.z - Z);
		float rc = rim_side(h, mat, N, normalize(vc), 3.2);
		 for (int i = 0; i < nl; ++i) {
			vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z);
			float d = length(v) + 1e-4; vec3 Lv = v / d;
			float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
			float df = saturate((h_dot(N, Lv) + 0.25) / 1.25);
			float k = att * LZ(i).z;
			E += (df + rc) * k * lcol(i);
			spec += rc * k * 0.12 * lcol(i);
		}
	}
	return alb * E + spec;
}
vec3 shade_prop(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), 4.0), own_pt(h - vec2(3, 0), 4.0), own_pt(h + vec2(0, 3), 4.0), own_pt(h - vec2(0, 3), 4.0));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), 4.0), own_pt(h - vec2(2, 2), 4.0), own_pt(h + vec2(2, -2), 4.0), own_pt(h - vec2(2, -2), 4.0));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, 4.0);      
	vec3 E = AMB_PROPS, spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	float diff = saturate((h_dot(N, L) + 0.35) / 1.35);
	float r = rim_side(h, 4.0, N, L, 2.4) * 1.6;
	E += (diff + r) * 0.55 * SUN_PROPS_COL * HORA;
	spec += r * 0.55 * 0.08 * SUN_PROPS_COL * HORA;
	int nl = int(cSun.w);
	 for (int i = 0; i < nl; ++i) {        
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 45.0 - Z_FENCE - Z);
		float d = length(v) + 1e-4; vec3 Lv = v / d;
		float att = 1.0 / (1.0 + sq(d / 170.0)) * sq(saturate(1.0 - sq(d / 760.0)));
		float df = saturate((h_dot(N, Lv) + 0.35) / 1.35);
		E += df * att * LZ(i).z * 1.4 * FONDO * lcol(i);
	}
	return alb * E + spec;
}


vec3 fx_glow(vec2 h, float X, float Y, float fxa) {
	vec3 o = vec3(0.0);
	
	if (h.x >= cFxBox.x - 24 && h.x <= cFxBox.z + 24 && h.y >= cFxBox.y - 24 && h.y <= cFxBox.w + 24) {
		vec3 acc = vec3(0.0); float wsum = 0;
		 for (int k = 0; k < 12; ++k) {
			float odd = fmod(float(k), 2.0); float a = k * 0.5235988 + odd * 0.26; float r = odd > 0.5 ? 13.0 : 6.0;
			vec2 q = h + vec2(cos(a), sin(a)) * r;
			vec4 au = T(sAux, q, FG_SZ);
			if (abs(au.a * 255.0 - 5.0) < 0.5) {
				vec4 f = T(sFg, q, FG_SZ); vec3 l = lin(f.rgb / max(f.a, 1e-3)) * f.a * f.a;
				float g = h_dot(l, vec3(1, 1, 1)) / 3.0; acc += max(g + (l - g) * 1.6, 0.0);
			}
			wsum += 1.0;
		}
		o += acc / wsum * 0.7;
	}
	
	int nl = int(cSun.w); float ownc = 0;
	 for (int i = 0; i < nl; ++i) {
		ownc = max(ownc, LC(i).w);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y);
		 if (d2 < 120000.0) { float E = LZ(i).w * cGlowCol.w;
		o += E * (0.9 * exp(-d2 / (2.0 * 900.0)) / (6.2831853 * 900.0) + 0.5 * exp(-d2 / (2.0 * 4900.0)) / (6.2831853 * 4900.0)) * (LC(i).w > 0.5 ? LC(i).rgb : cGlowCol.rgb); }
	}
	return o * (1.0 - h_mix(0.75, 1.0, saturate(ownc)) * fxa) * cPool.y;      
}

vec3 tonemap_hue(vec3 c) {
	float m = max(c.r, max(c.g, c.b));
	float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m;
	return c * (m2 / max(m, 1e-6));
}


vec4 main_ps(vec2 vpos) {
	float hx = vpos.x, hy = vpos.y;
	float X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	float vis = textureLod(sSunVis, vec2(0.5, 0.5), float(0)).r;
	float fade = h_pow(cScroll2.y, 2.2);

	
	vec2 us = vec2(hx + 4.0 * cScroll.x, h_clamp(hy + 4.0 * cScroll.y, 0.0, 895.0));
	vec3 c = lin(T(sSky, us, SKY_SZ).rgb);
	
	c = sun_sky(c, X, Y);
	
	vec2 us2 = vec2(hx + 4.0 * rd.x, hy + 4.0 * cScroll.z);
	if (us2.y < 200.0) { vec4 st = T(sStrip, us2, STRIP_SZ); c = c * (1.0 - st.a) + lin(st.rgb) * st.a; }
	
	vec4 fl = T(sFloor, us2, S2_SZ);
	if (fl.a > 0.0) {
		vec3 alb = lin(fl.rgb);
		vec3 col = alb;
		if (cSun.w > 0) {
			vec3 n = T(sFloorN, us2, S2_SZ).rgb * 2.0 - 1.0;
			col += apply_bg_light(alb, n, vec3(X, GROUND_Y, D0 * (1.0 - 1.0 / max(rd.y, 0.3))), 0.25);
		}
		c = c * (1.0 - fl.a) + col * fl.a;
	}
	
	vec2 up = plane_uv(hx, hy);
	vec4 pl = T(sPlane, up, S2_SZ);
	vec3 plc = lin(pl.rgb) * pl.a;
	if (pl.a > 0.0 && cSun.w > 0) {
		vec4 nd = T(sPlaneND, up, S2_SZ);
		plc += apply_bg_light(lin(pl.rgb), nd.rgb * 2.0 - 1.0, vec3(X, Y, Z_PLANE + (nd.a - 0.5) * 140.0), 0.8) * pl.a;
	}
	float gcore = glint_core(hx, hy, X, Y);
	plc += gcore * vec3(1.0, 0.86, 0.66);
	
	
	
	vec2 gb = textureLod(sGlow, vec2((hx + 0.5) * 0.25 / GQ_SZ.x, (hy + 0.5) * 0.25 / GQ_SZ.y), float(0)).rg;      
	float glow = gb.r * 0.9 + gb.g * 0.6;
	plc += glow * vec3(1.0, 0.70, 0.42);
	c = c * (1.0 - pl.a) + plc;
	
	vec2 uf = vec2(hx + 4.0 * cScroll.w, hy + 4.0 * cScroll2.x);
	if (uf.x >= 0 && uf.y >= 0 && uf.x < FENCE_SZ.x && uf.y < FENCE_SZ.y) {
		vec4 fe = T(sFence, uf, FENCE_SZ);
		if (fe.a > 0.0) {
			vec3 alb = lin(fe.rgb), col = alb;
			if (cSun.w > 0) col += apply_bg_light(alb, T(sFenceN, uf, FENCE_SZ).rgb * 2.0 - 1.0, vec3(X, Y, Z_FENCE), 0.3);
			c = c * (1.0 - fe.a) + col * fe.a;
		}
	}
	c *= fade;

	
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ);
	vec4 ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float a = fg.a;
	vec3 alb = a > 0.0 ? lin(saturate(fg.rgb / max(a, 1e-3))) : vec3(0.0);
	vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
	if (mat == 4.0 && a > 0.0) c = c * (1.0 - a) + shade_prop(alb, N, (ax.b - 0.5) * 30.0, X, Y, h) * a;
	
	if (Y >= 780.0) {
		float g = exp(-(Y - 780.0) / 260.0) * exp(-sq((X - cSun.x) / 380.0)) * 0.22 * (mat == 4.0 && a > 0.0 ? saturate((Y - 780.0) / 60.0) : 1.0);
		c += g * (0.2 + h_dot(c, LUM)) * SUN_COL;
	}
	if (cPool.x > 0.0) {
		float dx = abs(X - cMisc.w), dy = abs(Y - (GROUND_Y + 10.0));
		float hw = 201.6 * sqrt(saturate(1.0 - sq(min(dy, 38.4) / 38.4)));
		float gx = saturate(0.5 + (201.6 - dx) / (2.5 * 26.0)), gy = saturate(0.5 + (38.4 - dy) / (2.5 * 26.0));
		float gg = gx * gy * gx * gy * (3.0 - 2.0 * gx) * (3.0 - 2.0 * gy);
		vec3 c0 = c; float I = cPool.x, k = saturate(gg * min(I, 1.5) / 1.5), lf = h_dot(c, LUM);
		c = c * (1.0 - 0.6 * k) + lf * 0.36 * k;
		vec3 pc = vec3(0.0); float pw = 0; int npl = int(cSun.w);
		 for (int q = 0; q < npl; ++q) { pc += lcol(q) * LZ(q).z; pw += LZ(q).z; }
		c += gg * (pw > 0.0 ? pc / pw : HADO_BLUE) * min(I, 3.0) * (0.08 + 0.8 * lf); c = h_mix(c0, c, FONDO);
	}
	float fxa = 0;
	if ((mat == 2.0 || mat == 3.0) && a > 0.0) {
		vec3 amb = mat == 2.0 ? cAmb0.rgb : cAmb1.rgb;
		float som = ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0 ? 1.0 : 0.0, tapa = h_mix(1.0 - a, h_pow(saturate(1.0 - a), 2.2), som);      
		vec3 cuerpo = shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, amb); cuerpo = h_mix(cuerpo, alb, som); c = c * tapa + cuerpo * (1.0 - tapa);
	}
	if (mat == 5.0 && a > 0.0) { c = c * (1.0 - a) + alb * a; fxa = a; }
	if (cSun.w > 0) c += fx_glow(h, X, Y, fxa) * ((mat == 2.0 || mat == 3.0 || mat == 5.0) && a > 0.0 ? 1.0 : FONDO);
	c += sun_flare(X, Y, vis);
	if (mat != 1.0) c += lens_flares(X, Y, vis) * (1.0 - 0.6 * (mat == 2.0 || mat == 3.0 ? a : 0.0));      
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a * T(sFg, hh - n, FG_SZ).a); }      
		}
	}
	if (mat == 1.0 && a > 0.0) o = o * (1.0 - a) + fg.rgb;      
	if (cPool.z == 1.0) o = vec3(mat / 6.0, a, 0);            
	return vec4(o, 1.0);
}


vec4 sunvis_ps(vec2 vpos) {
	float acc = 0, wsum = 0;
	vec2 s = vec2(cSun.x / 1.25, (cSun.y + 20.0) / 1.25);      
	float rh = SUN_R / 1.25;
	 for (int j = 0; j < 10; ++j)  for (int i = 0; i < 10; ++i) {
		vec2 o = (vec2(i, j) + 0.5) / 10.0 * 2.0 - 1.0;
		vec2 p = s + o * (rh + 2.0);
		float d = length(o * (rh + 2.0)) * 1.25;
		float w = saturate((SUN_R - d) / 2.0 + 0.5);
		if (w <= 0) continue;
		float onscreen = (p.y >= 0 && p.y < 896) ? 1.0 : 0.0;      
		acc += w * onscreen * (1.0 - front_alpha(p.x, p.y));
		wsum += w;
	}
	return vec4(acc / max(wsum, 1e-3), 0, 0, 1);
}


vec4 glint_ps(vec2 vpos) { return vec4(glint_core(vpos.x, vpos.y, vpos.x * 1.25, vpos.y * 1.25 - 20.0), 0, 0, 1); }

vec4 glq_ps(vec2 vpos) { vec2 P = floor(vpos) * 4.0; float a = 0;  for (int i = 0; i < 4; ++i) a += textureLod(sBlurIn, ((P + vec2((i % 2) != 0 ? 3.0 : 1.0, i > 1 ? 3.0 : 1.0)) / vec2(2048, 1024)), float(0)).r; return vec4(a * 0.25, a * 0.25, 0, 1); }
vec2 glq(vec2 vpos, vec2 dir) { vec2 P = floor(vpos) + 0.5; float a6 = 0, w6 = 0, a18 = 0, w18 = 0;
	 for (int i = -9; i <= 9; ++i) { float d = i * 4.0; vec2 v = textureLod(sBlurIn, (h_clamp(P + dir * i, 0.5, vec2(383.5, 223.5)) / GQ_SZ), float(0)).rg;
		float k18 = exp(-d * d / (2.0 * (14.4 * 14.4 - 1.5))); a18 += v.g * k18; w18 += k18; if (abs(d) <= 16.0) { float k6 = exp(-d * d / (2.0 * (4.8 * 4.8 - 1.5))); a6 += v.r * k6; w6 += k6; } }
	return vec2(a6 / w6, a18 / w18); }
vec4 glqh_ps(vec2 vpos) { return vec4(glq(vpos, vec2(1, 0)), 0, 1); }
vec4 glqv_ps(vec2 vpos) { return vec4(glq(vpos, vec2(0, 1)), 0, 1); }




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = glqv_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_bison_compose_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sS2;
uniform sampler2D sBg1;
uniform sampler2D sRefl;
uniform sampler2D sScene;
uniform sampler2D sAxis;
uniform sampler2D sBl1;
uniform sampler2D sBl2;
uniform sampler2D sBl3;
uniform sampler2D sObj;
uniform sampler2D sObj1;
uniform sampler2D sObj2;
uniform sampler2D sObj3;
uniform sampler2D sBlurIn3;
uniform sampler2D sBg2;
uniform sampler2D sBlurIn2;
uniform sampler2D sBg3;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cFxBox uC[2]
#define cB uC[3]
#define cC uC[4]
#define cBlur uC[5]
#define cBox0 uC[6]
#define cBox1 uC[7]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;
layout(location = 1) out vec4 FragColor1;
layout(location = 2) out vec4 FragColor2;








   
   
   
   
   
   
   
   



   


  




   
   
   

   
   

   
   
   
   
   
   
   
   
   
   

const vec2 S2_SZ = vec2(3412, 1152);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512);
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const float FEET_Y = 1005.0;
const float D0 = 900.0;
const float Z_S1 = -73.69;          
const float Z_S3 = -271.15;         
const vec3 VIOLET = vec3(0.62, 0.42, 1.0);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
const vec3 SUN_DIR = vec3(-0.6, 0.3, -0.7);
const vec3 SUN_COL = vec3(1.0, 0.55, 0.25);
const vec3 LAMP_COL = vec3(1.0, 0.62, 0.28);

vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }
vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec3 grade(vec3 c) {          
	float dip = cA.y; if (dip <= 0.0) return c;
	vec3 p = saturate(srgb(c)); vec3 s = p * p * (3.0 - 2.0 * p);
	p = p + dip * 0.65 * (s - p);
	return lin(p) * (1.0 - dip * 0.18);
}
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
void light_par(int i, vec4 L, out vec3 col, out float R, out float DM) {
	vec4 lc = LC(i); vec3 own = lc.w > 0.5 ? lc.rgb : HADO_BLUE;      
	col = L.w < 0 ? VIOLET : own; R = L.w < 0 ? 300.0 : 170.0; DM = L.w < 0 ? 1100.0 : 760.0;
}
float att_of(float d, float R, float DM) { return 1.0 / (1.0 + sq(d / R)) * sq(saturate(1.0 - sq(d / DM))); }
float metal_of(vec3 alb) { float mx = max(alb.r, max(alb.g, alb.b)); float gold = saturate((alb.r - alb.b) / 0.25) * saturate(mx / 0.25); return saturate(0.35 + 0.65 * gold); }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5);      
	bool own = abs(m - mat) < 0.5 || (cA.w >= 0.0 && ((mat == 8.0 && m == 2.0 + cA.w) || (m == 8.0 && mat == 2.0 + cA.w)));
	return own ? T(sFg, h, FG_SZ).a : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_interior(vec2 h, float mat, vec3 N, vec3 L, float width_hd, float a) {
	if (a < 0.97) return 0.0;                                    
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}



vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return cTopA.rgb * saturate(nu);      
}
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y;      
}
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, float a, bool emitter) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = cAmb.rgb + top_light(N, cAmb.rgb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	 if (cTopW.z > 0.0) {      
		float fx = mat == 2.0 ? 0.5 * (cBox0.x + cBox0.z) : (mat == 3.0 ? 0.5 * (cBox1.x + cBox1.z) : h.x), sx = h_clamp((cTopW.w - fx) / 260.0, -1.0, 1.0);
		L = normalize(vec3(sx, 0.32, -0.5)); vec2 d = normalize(vec2(sx, -0.32)); float s = 0;  for (int q = 1; q <= 8; ++q) s += own_pt(floor(h + 0.5 + d * (q * 2.0)), mat);
		float b = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); b = b * b * (3.0 - 2.0 * b) * (0.45 + 0.55 * t) * t; float g = rim_interior(h, mat, N, L, 3.0, a);
		E = (E + saturate((h_dot(N, L) + 0.25) / 1.25) * 0.45 * vec3(1.0, 0.68, 0.40)) * vec3(0.97, 0.92, 0.85) + (b * 1.5 + g * 2.2) * cTopW.z * vec3(1.0, 0.64, 0.26); spec += (b * 0.05 + g * 0.22) * cTopW.z * vec3(1.0, 0.62, 0.24);
	} else {
	float r = rim_interior(h, mat, N, L, 2.4, a) * 2.0;
	E += (saturate((h_dot(N, L) + 0.25) / 1.25) + r) * 0.5 * SUN_COL;
	spec += r * 0.5 * 0.25 * SUN_COL; }
	E = top_fill(E, N);      
	int nl = int(cA.z);
	 for (int i = 0; i < nl; ++i) {
		if (emitter && LZ(i).w < 0) continue;
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float k = att_of(d, R, DM) * LZ(i).z;
		float rr = rim_interior(h, mat, N, Lv, 2.4, a);
		E += (saturate((h_dot(N, Lv) + 0.25) / 1.25) + rr) * k * col;
		spec += rr * k * 0.12 * col;
	}
	return alb * E + spec;
}

vec3 light_stage(vec3 alb, vec3 n, float Z, float X, float Y, float kd, float ks, float rim) {
	vec3 acc = vec3(0.0); int nl = int(cA.z); float met = metal_of(alb); float mx = max(alb.r, max(alb.g, alb.b));
	 for (int i = 0; i < nl; ++i) {
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		 if (d < DM) { float k = att_of(d, R, DM) * LZ(i).z;
		acc += alb * saturate((h_dot(n, Lv) + 0.1) / 1.1) * k * kd * col;
		if (ks > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); float nh = saturate(h_dot(n, H));
			acc += (h_pow(nh, 24.0) * 0.35 + h_pow(nh, 140.0)) * ks * k * met * (0.6 + 0.4 * alb / max(mx, 1e-3)) * col; }
		if (rim > 0) { float dx = Lv.x, dy = -Lv.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; float n2 = (n.x * dx + (-n.y) * dy) / nrm;
			acc += alb * h_pow(saturate(n2), 3.0) * (1.0 - n.z) * k * rim * col; } }
	}
	return acc;
}






struct PSOut2 { vec4 scene; vec4 bg; vec4 obj; };
PSOut2 compose_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	vec2 us = vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x);
	vec4 s2 = T(sS2, us, S2_SZ);
	vec3 c = grade(lin(s2.rgb));
	bool floorRow = hy >= 640.0;
	int nl = int(cA.z);
	if (floorRow && nl > 0) {           
		float Zf = D0 * (1.0 - 1.0 / max(rd.y, 0.3)); vec3 acc = vec3(0.0);
		 for (int i = 0; i < nl; ++i) {
			vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
			vec3 v = vec3(LZ(i).x - X, FEET_Y - LZ(i).y + 8.0, 40.0 - Zf); float d = length(v) + 1e-4;
			 if (d < DM) acc += c * saturate(v.y / d) * att_of(d, R, DM) * LZ(i).z * 0.22 * col;
		}
		c += acc;
	}
	c *= h_pow(cB.x, 2.2);
	vec3 bgc = c; vec4 objp = vec4(0.0);
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5), a = fg.a;
	float occ = 0; bool own = false;
	if (a > 0.0 && mat != 1.0) {
		vec3 alb = lin(saturate(fg.rgb / max(a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		bool emis = ax.b < 0.5 / 255.0;
		if ((mat == 2.0 || mat == 3.0) && ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0) a = 1.0 - h_pow(saturate(1.0 - a), 2.2);      
		vec3 o;
		if (mat == 2.0 || mat == 3.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, (mat - 2.0) == cA.w);
		else if (mat == 8.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, true);
		else if (mat == 5.0) o = alb;
		else if (mat == 6.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S1, X, Y, 0.5, 3.2, 0.0); }
		else if (mat == 7.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.5, 3.2 * 0.55, 0.0); }
		else { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.55, 0.0, 0.7); }       
		if (mat >= 4.0 && mat != 5.0 && mat != 8.0) o *= h_pow(cB.x, 2.2);
		c = c * (1.0 - a) + o * a;
		occ = a;
		own = (mat == 2.0 || mat == 3.0 || mat == 5.0 || mat == 8.0) && a > 0.5;
		if (mat != 2.0 && mat != 3.0 && mat != 5.0 && mat != 8.0) objp = vec4(o * a, a);
	}
	PSOut2 r;
	r.scene = vec4(c, (floorRow ? 1.0 - occ : 0.0) + (own ? 2.0 : 0.0));
	r.bg = vec4(bgc, 1.0); r.obj = objp;
	return r;
}
bool is_fighter(float A) { return A >= 1.5; }
float floor_vis(float A) { return A >= 1.5 ? A - 2.0 : A; }



vec4 axis_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float x = vpos.x;
	if (vpos.y < 1.0) {
		vec4 b = vec4(-1.0); int n = 0; float prev = 0;
		 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i;      
			float cv = textureLod(sObj, vec2((x + 0.5) / 2048.0, (y + 0.5) / 1024.0), float(0)).a;
			if (prev > 0.5 && cv <= 0.5 && n < 4) { float e = y - 0.5; if (n == 0) b.x = e; else if (n == 1) b.y = e; else if (n == 2) b.z = e; else b.w = e; ++n; }      
			prev = cv;
		}
		return b;
	}
	float H = 896.0;
	 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i; if (H < 896.0) break;
		vec2 rd = rowdata(y);
		if (T(sRefl, vec2(x + 4.0 * rd.x, y + 4.0 * cA.x), S2_SZ).r > 0.05) H = y; }
	return vec4(H, 0, 0, 1);
}


struct PSOut2b { vec4 a; vec4 b; vec4 c; };


PSOut2b cascada(vec2 vpos, vec2 dir) {
	bool pri = cBlur.w > 0.5 && cBlur.w < 1.5; vec2 P = floor(vpos) + 0.5, sz = pri ? vec2(2048, 1024) : MV_SZ, lim = pri ? vec2(1535.5, 895.5) : cBlur.w > 2.5 ? vec2(383.5, 223.5) : vec2(767.5, 447.5); if (cBlur.w > 0.5 && cBlur.w < 2.5) P *= 2.0;
	int N = int(cBlur.z); vec4 acc = vec4(0.0), acb = vec4(0.0), aco = vec4(0.0); float w = 0;
	 for (int i = -N; i <= N; ++i) { float d = i * cBlur.y, k = exp(-d * d / (2.0 * cBlur.x * cBlur.x)); vec4 uv = vec4(h_clamp(P + dir * d, 0.5, lim) / sz, 0, 0);
		vec4 sv = textureLod(sBlurIn, (uv).xy, float((uv).w)); if (pri) sv.a = is_fighter(sv.a) ? 1.0 : 0.0; acc += sv * k; acb += textureLod(sBlurIn2, (uv).xy, float((uv).w)) * k; aco += textureLod(sBlurIn3, (uv).xy, float((uv).w)) * k; w += k; }
	PSOut2b r; r.a = acc / w; r.b = acb / w; r.c = aco / w; return r; }
PSOut2b cascadah_ps(vec2 vpos) { return cascada(vpos, vec2(1, 0)); }
PSOut2b cascadav_ps(vec2 vpos) { return cascada(vpos, vec2(0, 1)); }

vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }




vec4 refl_at(float hx, float hy, float y0, int which) {
	float srcy = 2.0 * y0 - hy; if (srcy < 0.0) return vec4(0.0);
	float d = (hy - y0) * 1.25;
	float t = h_clamp((d - cB.z) / cB.w, 0.0, 3.0);
	vec4 uv0 = vec4((hx + 0.5) / 2048.0, (srcy + 0.5) / 1024.0, 0, 0);
	vec4 hu = vec4((hx + 0.5) * 0.5 / MV_SZ.x, (srcy + 0.5) * 0.5 / MV_SZ.y, 0, 0);
	vec4 hq = vec4(min((vec2(hx, srcy) + 0.5) * 0.25, vec2(383.5, 223.5)) / MV_SZ, 0, 0);
	vec4 s0, l1, l2, l3;
	if (which == 1) { l1 = textureLod(sBg1, (hu).xy, float((hu).w)); s0 = l1; l2 = textureLod(sBg2, (hq).xy, float((hq).w)); l3 = textureLod(sBg3, (hq).xy, float((hq).w)); }      
	else if (which == 2) { s0 = textureLod(sObj, (uv0).xy, float((uv0).w)); l1 = textureLod(sObj1, (hu).xy, float((hu).w)); l2 = textureLod(sObj2, (hq).xy, float((hq).w)); l3 = textureLod(sObj3, (hq).xy, float((hq).w)); }
	else { s0 = textureLod(sScene, (uv0).xy, float((uv0).w)); l1 = textureLod(sBl1, (hu).xy, float((hu).w)); l2 = textureLod(sBl2, (hq).xy, float((hq).w)); l3 = textureLod(sBl3, (hq).xy, float((hq).w)); }
	if (which == 0) s0.a = is_fighter(s0.a) ? 1.0 : 0.0;
	vec4 V = t < 1.0 ? h_mix(s0, l1, t) : (t < 2.0 ? h_mix(l1, l2, t - 1.0) : h_mix(l2, l3, t - 2.0));
	vec3 R = V.rgb; float A = which == 1 ? 1.0 : V.a;      
	return vec4(R * exp(-d / cC.x), A);
}


vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec4 sc = textureLod(sScene, vec2((hx + 0.5) / 2048.0, (hy + 0.5) / 1024.0), float(0));
	vec3 c = sc.rgb;
	vec2 rd = rowdata(hy);
	float refl = T(sRefl, vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x), S2_SZ).r;
	float fv = floor_vis(sc.a);                                        
	if (fv > 0.0) {
		float G = cC.w;
		 if (cB.y * refl > 0.0) {      
		float H = textureLod(sAxis, vec2((hx + 0.5) / 2048.0, 0.75), float(0)).r;
		
		vec3 R = vec3(0.0);
		if (hy > H) R = refl_at(hx, hy, H, 1).rgb;
		
		
		
		vec3 Po = vec3(0.0); float Ao = 0;
		 for (int q = -3; q <= 3; ++q) {
			float wq = exp(-q * q / 4.5) / 3.6942;
			vec4 bs = textureLod(sAxis, vec2((h_clamp(hx + q * 8.0, 0.0, 1535.0) + 0.5) / 2048.0, 0.25), float(0));
			float b = -1.0;
			if (bs.x >= 0 && bs.x < hy) b = max(b, bs.x);
			if (bs.y >= 0 && bs.y < hy) b = max(b, bs.y);
			if (bs.z >= 0 && bs.z < hy) b = max(b, bs.z);
			if (bs.w >= 0 && bs.w < hy) b = max(b, bs.w);
			if (b >= 0) { vec4 o = refl_at(hx, hy, b, 2); Po += o.rgb * wq; Ao += saturate(o.a) * exp(-(hy - b) * 1.25 / cC.x) * wq; }
		}
		R = R * (1.0 - saturate(Ao)) + Po;      
		
		
		
		float ax = G, best = 1e9;
		 for (int k = 0; k < 2; ++k) { vec4 bx = k == 0 ? cBox0 : cBox1;
			if (bx.z > bx.x && bx.w > 0 && hx >= bx.x - 96 && hx < bx.z + 96) { float dc = abs(hx - 0.5 * (bx.x + bx.z)); if (dc < best) { best = dc; ax = bx.w; } } }
		if (ax > 0 && hy > ax) { vec4 r = refl_at(hx, hy, ax, 0); R = h_mix(R, r.rgb, saturate(r.a)); }
		c += R * cB.y * refl * fv; }
		
		float ytop = 780.0, prof = saturate((Y - ytop) / 25.0) * exp(-max(Y - ytop, 0.0) / 210.0); float acc = 0;
		int nlp = int(cC.z);
		 for (int l = 0; l < 8; ++l) { float xl = uC[30 + int(l)].x - X;  if (l < nlp && abs(xl) < 30.0) acc += uC[30 + int(l)].z * exp(-sq(xl / 9.0)); }
		c += prof * acc * LAMP_COL * 0.35 * refl * fv;
		
		
		
		int nl = int(cA.z); vec3 st = vec3(0.0), dfl = vec3(0.0);
		float Gy = (G > 0 ? G : 820.0) * 1.25 - 20.0;
		 for (int i = 0; i < nl; ++i) { vec3 col; float R2, DM; light_par(i, LZ(i), col, R2, DM);
			float e = LZ(i).z / 13.0, ym = 2.0 * Gy - LZ(i).y, h = max(Gy - LZ(i).y, 0.0);
			st += col * e * exp(-sq((X - LZ(i).x) / 85.0) * 0.5 - sq((Y - ym) / 150.0) * 0.5);
			float sx = 150.0 + 0.35 * h, yc = Gy + 25.0, sy = Y < yc ? 90.0 + 0.4 * h : 80.0;      
			dfl += col * e * exp(-sq((X - LZ(i).x) / sx) * 0.5 - sq((Y - yc) / sy) * 0.5); }
		float fm = 1.0;
		c += fm * (st * 1.1 + dfl * 0.45) * refl * fv;      
	}
	
	int nlp2 = int(cC.z);
	 for (int l = 0; l < 8; ++l) {
		vec2 pl = vec2(X, Y) - uC[30 + int(l)].xy; float d2 = h_dot(pl, pl);  if (l < nlp2 && d2 < 25000.0)
		c += LAMP_COL * uC[30 + int(l)].z * (0.10 * exp(-d2 / (2.0 * 14.0 * 14.0)) + 0.04 * exp(-d2 / (2.0 * 45.0 * 45.0)));
	}
	
	int nl2 = int(cA.z); vec3 gl = vec3(0.0);
	 for (int i = 0; i < nl2; ++i) { vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y); float e = LZ(i).z / 13.0;
		 if (d2 < 150000.0) gl += col * e * (0.30 * exp(-d2 / (2.0 * 30.0 * 30.0)) + 0.16 * exp(-d2 / (2.0 * 80.0 * 80.0))); }
	vec4 fg = T(sFg, vec2(hx, hy), FG_SZ), ax = T(sAux, vec2(hx, hy), FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float selfk = (mat == 8.0 && ax.b >= 0.5 / 255.0) ? 1.0 - 0.85 * fg.a : 1.0;      
	c += gl * 0.6 * selfk;
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a); }
		}
	}
	if (mat == 1.0 && fg.a > 0.0) o = o * (1.0 - fg.a) + fg.rgb;      
	if (cC.y == 1.0) o = vec3(mat / 8.0, fv, refl);
	return vec4(o, 1.0);
}




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    PSOut2 _r = compose_ps(_vpos);
    FragColor0 = _r.scene;
    FragColor1 = _r.bg;
    FragColor2 = _r.obj;
}

)SFGLSL";

static const char* const kSfGlsl_bison_axis_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sS2;
uniform sampler2D sBg1;
uniform sampler2D sRefl;
uniform sampler2D sScene;
uniform sampler2D sAxis;
uniform sampler2D sBl1;
uniform sampler2D sBl2;
uniform sampler2D sBl3;
uniform sampler2D sObj;
uniform sampler2D sObj1;
uniform sampler2D sObj2;
uniform sampler2D sObj3;
uniform sampler2D sBlurIn3;
uniform sampler2D sBg2;
uniform sampler2D sBlurIn2;
uniform sampler2D sBg3;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cFxBox uC[2]
#define cB uC[3]
#define cC uC[4]
#define cBlur uC[5]
#define cBox0 uC[6]
#define cBox1 uC[7]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;








   
   
   
   
   
   
   
   



   


  




   
   
   

   
   

   
   
   
   
   
   
   
   
   
   

const vec2 S2_SZ = vec2(3412, 1152);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512);
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const float FEET_Y = 1005.0;
const float D0 = 900.0;
const float Z_S1 = -73.69;          
const float Z_S3 = -271.15;         
const vec3 VIOLET = vec3(0.62, 0.42, 1.0);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
const vec3 SUN_DIR = vec3(-0.6, 0.3, -0.7);
const vec3 SUN_COL = vec3(1.0, 0.55, 0.25);
const vec3 LAMP_COL = vec3(1.0, 0.62, 0.28);

vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }
vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec3 grade(vec3 c) {          
	float dip = cA.y; if (dip <= 0.0) return c;
	vec3 p = saturate(srgb(c)); vec3 s = p * p * (3.0 - 2.0 * p);
	p = p + dip * 0.65 * (s - p);
	return lin(p) * (1.0 - dip * 0.18);
}
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
void light_par(int i, vec4 L, out vec3 col, out float R, out float DM) {
	vec4 lc = LC(i); vec3 own = lc.w > 0.5 ? lc.rgb : HADO_BLUE;      
	col = L.w < 0 ? VIOLET : own; R = L.w < 0 ? 300.0 : 170.0; DM = L.w < 0 ? 1100.0 : 760.0;
}
float att_of(float d, float R, float DM) { return 1.0 / (1.0 + sq(d / R)) * sq(saturate(1.0 - sq(d / DM))); }
float metal_of(vec3 alb) { float mx = max(alb.r, max(alb.g, alb.b)); float gold = saturate((alb.r - alb.b) / 0.25) * saturate(mx / 0.25); return saturate(0.35 + 0.65 * gold); }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5);      
	bool own = abs(m - mat) < 0.5 || (cA.w >= 0.0 && ((mat == 8.0 && m == 2.0 + cA.w) || (m == 8.0 && mat == 2.0 + cA.w)));
	return own ? T(sFg, h, FG_SZ).a : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_interior(vec2 h, float mat, vec3 N, vec3 L, float width_hd, float a) {
	if (a < 0.97) return 0.0;                                    
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}



vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return cTopA.rgb * saturate(nu);      
}
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y;      
}
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, float a, bool emitter) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = cAmb.rgb + top_light(N, cAmb.rgb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	 if (cTopW.z > 0.0) {      
		float fx = mat == 2.0 ? 0.5 * (cBox0.x + cBox0.z) : (mat == 3.0 ? 0.5 * (cBox1.x + cBox1.z) : h.x), sx = h_clamp((cTopW.w - fx) / 260.0, -1.0, 1.0);
		L = normalize(vec3(sx, 0.32, -0.5)); vec2 d = normalize(vec2(sx, -0.32)); float s = 0;  for (int q = 1; q <= 8; ++q) s += own_pt(floor(h + 0.5 + d * (q * 2.0)), mat);
		float b = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); b = b * b * (3.0 - 2.0 * b) * (0.45 + 0.55 * t) * t; float g = rim_interior(h, mat, N, L, 3.0, a);
		E = (E + saturate((h_dot(N, L) + 0.25) / 1.25) * 0.45 * vec3(1.0, 0.68, 0.40)) * vec3(0.97, 0.92, 0.85) + (b * 1.5 + g * 2.2) * cTopW.z * vec3(1.0, 0.64, 0.26); spec += (b * 0.05 + g * 0.22) * cTopW.z * vec3(1.0, 0.62, 0.24);
	} else {
	float r = rim_interior(h, mat, N, L, 2.4, a) * 2.0;
	E += (saturate((h_dot(N, L) + 0.25) / 1.25) + r) * 0.5 * SUN_COL;
	spec += r * 0.5 * 0.25 * SUN_COL; }
	E = top_fill(E, N);      
	int nl = int(cA.z);
	 for (int i = 0; i < nl; ++i) {
		if (emitter && LZ(i).w < 0) continue;
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float k = att_of(d, R, DM) * LZ(i).z;
		float rr = rim_interior(h, mat, N, Lv, 2.4, a);
		E += (saturate((h_dot(N, Lv) + 0.25) / 1.25) + rr) * k * col;
		spec += rr * k * 0.12 * col;
	}
	return alb * E + spec;
}

vec3 light_stage(vec3 alb, vec3 n, float Z, float X, float Y, float kd, float ks, float rim) {
	vec3 acc = vec3(0.0); int nl = int(cA.z); float met = metal_of(alb); float mx = max(alb.r, max(alb.g, alb.b));
	 for (int i = 0; i < nl; ++i) {
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		 if (d < DM) { float k = att_of(d, R, DM) * LZ(i).z;
		acc += alb * saturate((h_dot(n, Lv) + 0.1) / 1.1) * k * kd * col;
		if (ks > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); float nh = saturate(h_dot(n, H));
			acc += (h_pow(nh, 24.0) * 0.35 + h_pow(nh, 140.0)) * ks * k * met * (0.6 + 0.4 * alb / max(mx, 1e-3)) * col; }
		if (rim > 0) { float dx = Lv.x, dy = -Lv.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; float n2 = (n.x * dx + (-n.y) * dy) / nrm;
			acc += alb * h_pow(saturate(n2), 3.0) * (1.0 - n.z) * k * rim * col; } }
	}
	return acc;
}






struct PSOut2 { vec4 scene; vec4 bg; vec4 obj; };
PSOut2 compose_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	vec2 us = vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x);
	vec4 s2 = T(sS2, us, S2_SZ);
	vec3 c = grade(lin(s2.rgb));
	bool floorRow = hy >= 640.0;
	int nl = int(cA.z);
	if (floorRow && nl > 0) {           
		float Zf = D0 * (1.0 - 1.0 / max(rd.y, 0.3)); vec3 acc = vec3(0.0);
		 for (int i = 0; i < nl; ++i) {
			vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
			vec3 v = vec3(LZ(i).x - X, FEET_Y - LZ(i).y + 8.0, 40.0 - Zf); float d = length(v) + 1e-4;
			 if (d < DM) acc += c * saturate(v.y / d) * att_of(d, R, DM) * LZ(i).z * 0.22 * col;
		}
		c += acc;
	}
	c *= h_pow(cB.x, 2.2);
	vec3 bgc = c; vec4 objp = vec4(0.0);
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5), a = fg.a;
	float occ = 0; bool own = false;
	if (a > 0.0 && mat != 1.0) {
		vec3 alb = lin(saturate(fg.rgb / max(a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		bool emis = ax.b < 0.5 / 255.0;
		if ((mat == 2.0 || mat == 3.0) && ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0) a = 1.0 - h_pow(saturate(1.0 - a), 2.2);      
		vec3 o;
		if (mat == 2.0 || mat == 3.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, (mat - 2.0) == cA.w);
		else if (mat == 8.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, true);
		else if (mat == 5.0) o = alb;
		else if (mat == 6.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S1, X, Y, 0.5, 3.2, 0.0); }
		else if (mat == 7.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.5, 3.2 * 0.55, 0.0); }
		else { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.55, 0.0, 0.7); }       
		if (mat >= 4.0 && mat != 5.0 && mat != 8.0) o *= h_pow(cB.x, 2.2);
		c = c * (1.0 - a) + o * a;
		occ = a;
		own = (mat == 2.0 || mat == 3.0 || mat == 5.0 || mat == 8.0) && a > 0.5;
		if (mat != 2.0 && mat != 3.0 && mat != 5.0 && mat != 8.0) objp = vec4(o * a, a);
	}
	PSOut2 r;
	r.scene = vec4(c, (floorRow ? 1.0 - occ : 0.0) + (own ? 2.0 : 0.0));
	r.bg = vec4(bgc, 1.0); r.obj = objp;
	return r;
}
bool is_fighter(float A) { return A >= 1.5; }
float floor_vis(float A) { return A >= 1.5 ? A - 2.0 : A; }



vec4 axis_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float x = vpos.x;
	if (vpos.y < 1.0) {
		vec4 b = vec4(-1.0); int n = 0; float prev = 0;
		 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i;      
			float cv = textureLod(sObj, vec2((x + 0.5) / 2048.0, (y + 0.5) / 1024.0), float(0)).a;
			if (prev > 0.5 && cv <= 0.5 && n < 4) { float e = y - 0.5; if (n == 0) b.x = e; else if (n == 1) b.y = e; else if (n == 2) b.z = e; else b.w = e; ++n; }      
			prev = cv;
		}
		return b;
	}
	float H = 896.0;
	 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i; if (H < 896.0) break;
		vec2 rd = rowdata(y);
		if (T(sRefl, vec2(x + 4.0 * rd.x, y + 4.0 * cA.x), S2_SZ).r > 0.05) H = y; }
	return vec4(H, 0, 0, 1);
}


struct PSOut2b { vec4 a; vec4 b; vec4 c; };


PSOut2b cascada(vec2 vpos, vec2 dir) {
	bool pri = cBlur.w > 0.5 && cBlur.w < 1.5; vec2 P = floor(vpos) + 0.5, sz = pri ? vec2(2048, 1024) : MV_SZ, lim = pri ? vec2(1535.5, 895.5) : cBlur.w > 2.5 ? vec2(383.5, 223.5) : vec2(767.5, 447.5); if (cBlur.w > 0.5 && cBlur.w < 2.5) P *= 2.0;
	int N = int(cBlur.z); vec4 acc = vec4(0.0), acb = vec4(0.0), aco = vec4(0.0); float w = 0;
	 for (int i = -N; i <= N; ++i) { float d = i * cBlur.y, k = exp(-d * d / (2.0 * cBlur.x * cBlur.x)); vec4 uv = vec4(h_clamp(P + dir * d, 0.5, lim) / sz, 0, 0);
		vec4 sv = textureLod(sBlurIn, (uv).xy, float((uv).w)); if (pri) sv.a = is_fighter(sv.a) ? 1.0 : 0.0; acc += sv * k; acb += textureLod(sBlurIn2, (uv).xy, float((uv).w)) * k; aco += textureLod(sBlurIn3, (uv).xy, float((uv).w)) * k; w += k; }
	PSOut2b r; r.a = acc / w; r.b = acb / w; r.c = aco / w; return r; }
PSOut2b cascadah_ps(vec2 vpos) { return cascada(vpos, vec2(1, 0)); }
PSOut2b cascadav_ps(vec2 vpos) { return cascada(vpos, vec2(0, 1)); }

vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }




vec4 refl_at(float hx, float hy, float y0, int which) {
	float srcy = 2.0 * y0 - hy; if (srcy < 0.0) return vec4(0.0);
	float d = (hy - y0) * 1.25;
	float t = h_clamp((d - cB.z) / cB.w, 0.0, 3.0);
	vec4 uv0 = vec4((hx + 0.5) / 2048.0, (srcy + 0.5) / 1024.0, 0, 0);
	vec4 hu = vec4((hx + 0.5) * 0.5 / MV_SZ.x, (srcy + 0.5) * 0.5 / MV_SZ.y, 0, 0);
	vec4 hq = vec4(min((vec2(hx, srcy) + 0.5) * 0.25, vec2(383.5, 223.5)) / MV_SZ, 0, 0);
	vec4 s0, l1, l2, l3;
	if (which == 1) { l1 = textureLod(sBg1, (hu).xy, float((hu).w)); s0 = l1; l2 = textureLod(sBg2, (hq).xy, float((hq).w)); l3 = textureLod(sBg3, (hq).xy, float((hq).w)); }      
	else if (which == 2) { s0 = textureLod(sObj, (uv0).xy, float((uv0).w)); l1 = textureLod(sObj1, (hu).xy, float((hu).w)); l2 = textureLod(sObj2, (hq).xy, float((hq).w)); l3 = textureLod(sObj3, (hq).xy, float((hq).w)); }
	else { s0 = textureLod(sScene, (uv0).xy, float((uv0).w)); l1 = textureLod(sBl1, (hu).xy, float((hu).w)); l2 = textureLod(sBl2, (hq).xy, float((hq).w)); l3 = textureLod(sBl3, (hq).xy, float((hq).w)); }
	if (which == 0) s0.a = is_fighter(s0.a) ? 1.0 : 0.0;
	vec4 V = t < 1.0 ? h_mix(s0, l1, t) : (t < 2.0 ? h_mix(l1, l2, t - 1.0) : h_mix(l2, l3, t - 2.0));
	vec3 R = V.rgb; float A = which == 1 ? 1.0 : V.a;      
	return vec4(R * exp(-d / cC.x), A);
}


vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec4 sc = textureLod(sScene, vec2((hx + 0.5) / 2048.0, (hy + 0.5) / 1024.0), float(0));
	vec3 c = sc.rgb;
	vec2 rd = rowdata(hy);
	float refl = T(sRefl, vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x), S2_SZ).r;
	float fv = floor_vis(sc.a);                                        
	if (fv > 0.0) {
		float G = cC.w;
		 if (cB.y * refl > 0.0) {      
		float H = textureLod(sAxis, vec2((hx + 0.5) / 2048.0, 0.75), float(0)).r;
		
		vec3 R = vec3(0.0);
		if (hy > H) R = refl_at(hx, hy, H, 1).rgb;
		
		
		
		vec3 Po = vec3(0.0); float Ao = 0;
		 for (int q = -3; q <= 3; ++q) {
			float wq = exp(-q * q / 4.5) / 3.6942;
			vec4 bs = textureLod(sAxis, vec2((h_clamp(hx + q * 8.0, 0.0, 1535.0) + 0.5) / 2048.0, 0.25), float(0));
			float b = -1.0;
			if (bs.x >= 0 && bs.x < hy) b = max(b, bs.x);
			if (bs.y >= 0 && bs.y < hy) b = max(b, bs.y);
			if (bs.z >= 0 && bs.z < hy) b = max(b, bs.z);
			if (bs.w >= 0 && bs.w < hy) b = max(b, bs.w);
			if (b >= 0) { vec4 o = refl_at(hx, hy, b, 2); Po += o.rgb * wq; Ao += saturate(o.a) * exp(-(hy - b) * 1.25 / cC.x) * wq; }
		}
		R = R * (1.0 - saturate(Ao)) + Po;      
		
		
		
		float ax = G, best = 1e9;
		 for (int k = 0; k < 2; ++k) { vec4 bx = k == 0 ? cBox0 : cBox1;
			if (bx.z > bx.x && bx.w > 0 && hx >= bx.x - 96 && hx < bx.z + 96) { float dc = abs(hx - 0.5 * (bx.x + bx.z)); if (dc < best) { best = dc; ax = bx.w; } } }
		if (ax > 0 && hy > ax) { vec4 r = refl_at(hx, hy, ax, 0); R = h_mix(R, r.rgb, saturate(r.a)); }
		c += R * cB.y * refl * fv; }
		
		float ytop = 780.0, prof = saturate((Y - ytop) / 25.0) * exp(-max(Y - ytop, 0.0) / 210.0); float acc = 0;
		int nlp = int(cC.z);
		 for (int l = 0; l < 8; ++l) { float xl = uC[30 + int(l)].x - X;  if (l < nlp && abs(xl) < 30.0) acc += uC[30 + int(l)].z * exp(-sq(xl / 9.0)); }
		c += prof * acc * LAMP_COL * 0.35 * refl * fv;
		
		
		
		int nl = int(cA.z); vec3 st = vec3(0.0), dfl = vec3(0.0);
		float Gy = (G > 0 ? G : 820.0) * 1.25 - 20.0;
		 for (int i = 0; i < nl; ++i) { vec3 col; float R2, DM; light_par(i, LZ(i), col, R2, DM);
			float e = LZ(i).z / 13.0, ym = 2.0 * Gy - LZ(i).y, h = max(Gy - LZ(i).y, 0.0);
			st += col * e * exp(-sq((X - LZ(i).x) / 85.0) * 0.5 - sq((Y - ym) / 150.0) * 0.5);
			float sx = 150.0 + 0.35 * h, yc = Gy + 25.0, sy = Y < yc ? 90.0 + 0.4 * h : 80.0;      
			dfl += col * e * exp(-sq((X - LZ(i).x) / sx) * 0.5 - sq((Y - yc) / sy) * 0.5); }
		float fm = 1.0;
		c += fm * (st * 1.1 + dfl * 0.45) * refl * fv;      
	}
	
	int nlp2 = int(cC.z);
	 for (int l = 0; l < 8; ++l) {
		vec2 pl = vec2(X, Y) - uC[30 + int(l)].xy; float d2 = h_dot(pl, pl);  if (l < nlp2 && d2 < 25000.0)
		c += LAMP_COL * uC[30 + int(l)].z * (0.10 * exp(-d2 / (2.0 * 14.0 * 14.0)) + 0.04 * exp(-d2 / (2.0 * 45.0 * 45.0)));
	}
	
	int nl2 = int(cA.z); vec3 gl = vec3(0.0);
	 for (int i = 0; i < nl2; ++i) { vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y); float e = LZ(i).z / 13.0;
		 if (d2 < 150000.0) gl += col * e * (0.30 * exp(-d2 / (2.0 * 30.0 * 30.0)) + 0.16 * exp(-d2 / (2.0 * 80.0 * 80.0))); }
	vec4 fg = T(sFg, vec2(hx, hy), FG_SZ), ax = T(sAux, vec2(hx, hy), FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float selfk = (mat == 8.0 && ax.b >= 0.5 / 255.0) ? 1.0 - 0.85 * fg.a : 1.0;      
	c += gl * 0.6 * selfk;
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a); }
		}
	}
	if (mat == 1.0 && fg.a > 0.0) o = o * (1.0 - fg.a) + fg.rgb;      
	if (cC.y == 1.0) o = vec3(mat / 8.0, fv, refl);
	return vec4(o, 1.0);
}




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = axis_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_bison_cascadah_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sS2;
uniform sampler2D sBg1;
uniform sampler2D sRefl;
uniform sampler2D sScene;
uniform sampler2D sAxis;
uniform sampler2D sBl1;
uniform sampler2D sBl2;
uniform sampler2D sBl3;
uniform sampler2D sObj;
uniform sampler2D sObj1;
uniform sampler2D sObj2;
uniform sampler2D sObj3;
uniform sampler2D sBlurIn3;
uniform sampler2D sBg2;
uniform sampler2D sBlurIn2;
uniform sampler2D sBg3;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cFxBox uC[2]
#define cB uC[3]
#define cC uC[4]
#define cBlur uC[5]
#define cBox0 uC[6]
#define cBox1 uC[7]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;
layout(location = 1) out vec4 FragColor1;
layout(location = 2) out vec4 FragColor2;








   
   
   
   
   
   
   
   



   


  




   
   
   

   
   

   
   
   
   
   
   
   
   
   
   

const vec2 S2_SZ = vec2(3412, 1152);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512);
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const float FEET_Y = 1005.0;
const float D0 = 900.0;
const float Z_S1 = -73.69;          
const float Z_S3 = -271.15;         
const vec3 VIOLET = vec3(0.62, 0.42, 1.0);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
const vec3 SUN_DIR = vec3(-0.6, 0.3, -0.7);
const vec3 SUN_COL = vec3(1.0, 0.55, 0.25);
const vec3 LAMP_COL = vec3(1.0, 0.62, 0.28);

vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }
vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec3 grade(vec3 c) {          
	float dip = cA.y; if (dip <= 0.0) return c;
	vec3 p = saturate(srgb(c)); vec3 s = p * p * (3.0 - 2.0 * p);
	p = p + dip * 0.65 * (s - p);
	return lin(p) * (1.0 - dip * 0.18);
}
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
void light_par(int i, vec4 L, out vec3 col, out float R, out float DM) {
	vec4 lc = LC(i); vec3 own = lc.w > 0.5 ? lc.rgb : HADO_BLUE;      
	col = L.w < 0 ? VIOLET : own; R = L.w < 0 ? 300.0 : 170.0; DM = L.w < 0 ? 1100.0 : 760.0;
}
float att_of(float d, float R, float DM) { return 1.0 / (1.0 + sq(d / R)) * sq(saturate(1.0 - sq(d / DM))); }
float metal_of(vec3 alb) { float mx = max(alb.r, max(alb.g, alb.b)); float gold = saturate((alb.r - alb.b) / 0.25) * saturate(mx / 0.25); return saturate(0.35 + 0.65 * gold); }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5);      
	bool own = abs(m - mat) < 0.5 || (cA.w >= 0.0 && ((mat == 8.0 && m == 2.0 + cA.w) || (m == 8.0 && mat == 2.0 + cA.w)));
	return own ? T(sFg, h, FG_SZ).a : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_interior(vec2 h, float mat, vec3 N, vec3 L, float width_hd, float a) {
	if (a < 0.97) return 0.0;                                    
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}



vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return cTopA.rgb * saturate(nu);      
}
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y;      
}
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, float a, bool emitter) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = cAmb.rgb + top_light(N, cAmb.rgb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	 if (cTopW.z > 0.0) {      
		float fx = mat == 2.0 ? 0.5 * (cBox0.x + cBox0.z) : (mat == 3.0 ? 0.5 * (cBox1.x + cBox1.z) : h.x), sx = h_clamp((cTopW.w - fx) / 260.0, -1.0, 1.0);
		L = normalize(vec3(sx, 0.32, -0.5)); vec2 d = normalize(vec2(sx, -0.32)); float s = 0;  for (int q = 1; q <= 8; ++q) s += own_pt(floor(h + 0.5 + d * (q * 2.0)), mat);
		float b = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); b = b * b * (3.0 - 2.0 * b) * (0.45 + 0.55 * t) * t; float g = rim_interior(h, mat, N, L, 3.0, a);
		E = (E + saturate((h_dot(N, L) + 0.25) / 1.25) * 0.45 * vec3(1.0, 0.68, 0.40)) * vec3(0.97, 0.92, 0.85) + (b * 1.5 + g * 2.2) * cTopW.z * vec3(1.0, 0.64, 0.26); spec += (b * 0.05 + g * 0.22) * cTopW.z * vec3(1.0, 0.62, 0.24);
	} else {
	float r = rim_interior(h, mat, N, L, 2.4, a) * 2.0;
	E += (saturate((h_dot(N, L) + 0.25) / 1.25) + r) * 0.5 * SUN_COL;
	spec += r * 0.5 * 0.25 * SUN_COL; }
	E = top_fill(E, N);      
	int nl = int(cA.z);
	 for (int i = 0; i < nl; ++i) {
		if (emitter && LZ(i).w < 0) continue;
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float k = att_of(d, R, DM) * LZ(i).z;
		float rr = rim_interior(h, mat, N, Lv, 2.4, a);
		E += (saturate((h_dot(N, Lv) + 0.25) / 1.25) + rr) * k * col;
		spec += rr * k * 0.12 * col;
	}
	return alb * E + spec;
}

vec3 light_stage(vec3 alb, vec3 n, float Z, float X, float Y, float kd, float ks, float rim) {
	vec3 acc = vec3(0.0); int nl = int(cA.z); float met = metal_of(alb); float mx = max(alb.r, max(alb.g, alb.b));
	 for (int i = 0; i < nl; ++i) {
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		 if (d < DM) { float k = att_of(d, R, DM) * LZ(i).z;
		acc += alb * saturate((h_dot(n, Lv) + 0.1) / 1.1) * k * kd * col;
		if (ks > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); float nh = saturate(h_dot(n, H));
			acc += (h_pow(nh, 24.0) * 0.35 + h_pow(nh, 140.0)) * ks * k * met * (0.6 + 0.4 * alb / max(mx, 1e-3)) * col; }
		if (rim > 0) { float dx = Lv.x, dy = -Lv.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; float n2 = (n.x * dx + (-n.y) * dy) / nrm;
			acc += alb * h_pow(saturate(n2), 3.0) * (1.0 - n.z) * k * rim * col; } }
	}
	return acc;
}






struct PSOut2 { vec4 scene; vec4 bg; vec4 obj; };
PSOut2 compose_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	vec2 us = vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x);
	vec4 s2 = T(sS2, us, S2_SZ);
	vec3 c = grade(lin(s2.rgb));
	bool floorRow = hy >= 640.0;
	int nl = int(cA.z);
	if (floorRow && nl > 0) {           
		float Zf = D0 * (1.0 - 1.0 / max(rd.y, 0.3)); vec3 acc = vec3(0.0);
		 for (int i = 0; i < nl; ++i) {
			vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
			vec3 v = vec3(LZ(i).x - X, FEET_Y - LZ(i).y + 8.0, 40.0 - Zf); float d = length(v) + 1e-4;
			 if (d < DM) acc += c * saturate(v.y / d) * att_of(d, R, DM) * LZ(i).z * 0.22 * col;
		}
		c += acc;
	}
	c *= h_pow(cB.x, 2.2);
	vec3 bgc = c; vec4 objp = vec4(0.0);
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5), a = fg.a;
	float occ = 0; bool own = false;
	if (a > 0.0 && mat != 1.0) {
		vec3 alb = lin(saturate(fg.rgb / max(a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		bool emis = ax.b < 0.5 / 255.0;
		if ((mat == 2.0 || mat == 3.0) && ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0) a = 1.0 - h_pow(saturate(1.0 - a), 2.2);      
		vec3 o;
		if (mat == 2.0 || mat == 3.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, (mat - 2.0) == cA.w);
		else if (mat == 8.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, true);
		else if (mat == 5.0) o = alb;
		else if (mat == 6.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S1, X, Y, 0.5, 3.2, 0.0); }
		else if (mat == 7.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.5, 3.2 * 0.55, 0.0); }
		else { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.55, 0.0, 0.7); }       
		if (mat >= 4.0 && mat != 5.0 && mat != 8.0) o *= h_pow(cB.x, 2.2);
		c = c * (1.0 - a) + o * a;
		occ = a;
		own = (mat == 2.0 || mat == 3.0 || mat == 5.0 || mat == 8.0) && a > 0.5;
		if (mat != 2.0 && mat != 3.0 && mat != 5.0 && mat != 8.0) objp = vec4(o * a, a);
	}
	PSOut2 r;
	r.scene = vec4(c, (floorRow ? 1.0 - occ : 0.0) + (own ? 2.0 : 0.0));
	r.bg = vec4(bgc, 1.0); r.obj = objp;
	return r;
}
bool is_fighter(float A) { return A >= 1.5; }
float floor_vis(float A) { return A >= 1.5 ? A - 2.0 : A; }



vec4 axis_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float x = vpos.x;
	if (vpos.y < 1.0) {
		vec4 b = vec4(-1.0); int n = 0; float prev = 0;
		 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i;      
			float cv = textureLod(sObj, vec2((x + 0.5) / 2048.0, (y + 0.5) / 1024.0), float(0)).a;
			if (prev > 0.5 && cv <= 0.5 && n < 4) { float e = y - 0.5; if (n == 0) b.x = e; else if (n == 1) b.y = e; else if (n == 2) b.z = e; else b.w = e; ++n; }      
			prev = cv;
		}
		return b;
	}
	float H = 896.0;
	 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i; if (H < 896.0) break;
		vec2 rd = rowdata(y);
		if (T(sRefl, vec2(x + 4.0 * rd.x, y + 4.0 * cA.x), S2_SZ).r > 0.05) H = y; }
	return vec4(H, 0, 0, 1);
}


struct PSOut2b { vec4 a; vec4 b; vec4 c; };


PSOut2b cascada(vec2 vpos, vec2 dir) {
	bool pri = cBlur.w > 0.5 && cBlur.w < 1.5; vec2 P = floor(vpos) + 0.5, sz = pri ? vec2(2048, 1024) : MV_SZ, lim = pri ? vec2(1535.5, 895.5) : cBlur.w > 2.5 ? vec2(383.5, 223.5) : vec2(767.5, 447.5); if (cBlur.w > 0.5 && cBlur.w < 2.5) P *= 2.0;
	int N = int(cBlur.z); vec4 acc = vec4(0.0), acb = vec4(0.0), aco = vec4(0.0); float w = 0;
	 for (int i = -N; i <= N; ++i) { float d = i * cBlur.y, k = exp(-d * d / (2.0 * cBlur.x * cBlur.x)); vec4 uv = vec4(h_clamp(P + dir * d, 0.5, lim) / sz, 0, 0);
		vec4 sv = textureLod(sBlurIn, (uv).xy, float((uv).w)); if (pri) sv.a = is_fighter(sv.a) ? 1.0 : 0.0; acc += sv * k; acb += textureLod(sBlurIn2, (uv).xy, float((uv).w)) * k; aco += textureLod(sBlurIn3, (uv).xy, float((uv).w)) * k; w += k; }
	PSOut2b r; r.a = acc / w; r.b = acb / w; r.c = aco / w; return r; }
PSOut2b cascadah_ps(vec2 vpos) { return cascada(vpos, vec2(1, 0)); }
PSOut2b cascadav_ps(vec2 vpos) { return cascada(vpos, vec2(0, 1)); }

vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }




vec4 refl_at(float hx, float hy, float y0, int which) {
	float srcy = 2.0 * y0 - hy; if (srcy < 0.0) return vec4(0.0);
	float d = (hy - y0) * 1.25;
	float t = h_clamp((d - cB.z) / cB.w, 0.0, 3.0);
	vec4 uv0 = vec4((hx + 0.5) / 2048.0, (srcy + 0.5) / 1024.0, 0, 0);
	vec4 hu = vec4((hx + 0.5) * 0.5 / MV_SZ.x, (srcy + 0.5) * 0.5 / MV_SZ.y, 0, 0);
	vec4 hq = vec4(min((vec2(hx, srcy) + 0.5) * 0.25, vec2(383.5, 223.5)) / MV_SZ, 0, 0);
	vec4 s0, l1, l2, l3;
	if (which == 1) { l1 = textureLod(sBg1, (hu).xy, float((hu).w)); s0 = l1; l2 = textureLod(sBg2, (hq).xy, float((hq).w)); l3 = textureLod(sBg3, (hq).xy, float((hq).w)); }      
	else if (which == 2) { s0 = textureLod(sObj, (uv0).xy, float((uv0).w)); l1 = textureLod(sObj1, (hu).xy, float((hu).w)); l2 = textureLod(sObj2, (hq).xy, float((hq).w)); l3 = textureLod(sObj3, (hq).xy, float((hq).w)); }
	else { s0 = textureLod(sScene, (uv0).xy, float((uv0).w)); l1 = textureLod(sBl1, (hu).xy, float((hu).w)); l2 = textureLod(sBl2, (hq).xy, float((hq).w)); l3 = textureLod(sBl3, (hq).xy, float((hq).w)); }
	if (which == 0) s0.a = is_fighter(s0.a) ? 1.0 : 0.0;
	vec4 V = t < 1.0 ? h_mix(s0, l1, t) : (t < 2.0 ? h_mix(l1, l2, t - 1.0) : h_mix(l2, l3, t - 2.0));
	vec3 R = V.rgb; float A = which == 1 ? 1.0 : V.a;      
	return vec4(R * exp(-d / cC.x), A);
}


vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec4 sc = textureLod(sScene, vec2((hx + 0.5) / 2048.0, (hy + 0.5) / 1024.0), float(0));
	vec3 c = sc.rgb;
	vec2 rd = rowdata(hy);
	float refl = T(sRefl, vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x), S2_SZ).r;
	float fv = floor_vis(sc.a);                                        
	if (fv > 0.0) {
		float G = cC.w;
		 if (cB.y * refl > 0.0) {      
		float H = textureLod(sAxis, vec2((hx + 0.5) / 2048.0, 0.75), float(0)).r;
		
		vec3 R = vec3(0.0);
		if (hy > H) R = refl_at(hx, hy, H, 1).rgb;
		
		
		
		vec3 Po = vec3(0.0); float Ao = 0;
		 for (int q = -3; q <= 3; ++q) {
			float wq = exp(-q * q / 4.5) / 3.6942;
			vec4 bs = textureLod(sAxis, vec2((h_clamp(hx + q * 8.0, 0.0, 1535.0) + 0.5) / 2048.0, 0.25), float(0));
			float b = -1.0;
			if (bs.x >= 0 && bs.x < hy) b = max(b, bs.x);
			if (bs.y >= 0 && bs.y < hy) b = max(b, bs.y);
			if (bs.z >= 0 && bs.z < hy) b = max(b, bs.z);
			if (bs.w >= 0 && bs.w < hy) b = max(b, bs.w);
			if (b >= 0) { vec4 o = refl_at(hx, hy, b, 2); Po += o.rgb * wq; Ao += saturate(o.a) * exp(-(hy - b) * 1.25 / cC.x) * wq; }
		}
		R = R * (1.0 - saturate(Ao)) + Po;      
		
		
		
		float ax = G, best = 1e9;
		 for (int k = 0; k < 2; ++k) { vec4 bx = k == 0 ? cBox0 : cBox1;
			if (bx.z > bx.x && bx.w > 0 && hx >= bx.x - 96 && hx < bx.z + 96) { float dc = abs(hx - 0.5 * (bx.x + bx.z)); if (dc < best) { best = dc; ax = bx.w; } } }
		if (ax > 0 && hy > ax) { vec4 r = refl_at(hx, hy, ax, 0); R = h_mix(R, r.rgb, saturate(r.a)); }
		c += R * cB.y * refl * fv; }
		
		float ytop = 780.0, prof = saturate((Y - ytop) / 25.0) * exp(-max(Y - ytop, 0.0) / 210.0); float acc = 0;
		int nlp = int(cC.z);
		 for (int l = 0; l < 8; ++l) { float xl = uC[30 + int(l)].x - X;  if (l < nlp && abs(xl) < 30.0) acc += uC[30 + int(l)].z * exp(-sq(xl / 9.0)); }
		c += prof * acc * LAMP_COL * 0.35 * refl * fv;
		
		
		
		int nl = int(cA.z); vec3 st = vec3(0.0), dfl = vec3(0.0);
		float Gy = (G > 0 ? G : 820.0) * 1.25 - 20.0;
		 for (int i = 0; i < nl; ++i) { vec3 col; float R2, DM; light_par(i, LZ(i), col, R2, DM);
			float e = LZ(i).z / 13.0, ym = 2.0 * Gy - LZ(i).y, h = max(Gy - LZ(i).y, 0.0);
			st += col * e * exp(-sq((X - LZ(i).x) / 85.0) * 0.5 - sq((Y - ym) / 150.0) * 0.5);
			float sx = 150.0 + 0.35 * h, yc = Gy + 25.0, sy = Y < yc ? 90.0 + 0.4 * h : 80.0;      
			dfl += col * e * exp(-sq((X - LZ(i).x) / sx) * 0.5 - sq((Y - yc) / sy) * 0.5); }
		float fm = 1.0;
		c += fm * (st * 1.1 + dfl * 0.45) * refl * fv;      
	}
	
	int nlp2 = int(cC.z);
	 for (int l = 0; l < 8; ++l) {
		vec2 pl = vec2(X, Y) - uC[30 + int(l)].xy; float d2 = h_dot(pl, pl);  if (l < nlp2 && d2 < 25000.0)
		c += LAMP_COL * uC[30 + int(l)].z * (0.10 * exp(-d2 / (2.0 * 14.0 * 14.0)) + 0.04 * exp(-d2 / (2.0 * 45.0 * 45.0)));
	}
	
	int nl2 = int(cA.z); vec3 gl = vec3(0.0);
	 for (int i = 0; i < nl2; ++i) { vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y); float e = LZ(i).z / 13.0;
		 if (d2 < 150000.0) gl += col * e * (0.30 * exp(-d2 / (2.0 * 30.0 * 30.0)) + 0.16 * exp(-d2 / (2.0 * 80.0 * 80.0))); }
	vec4 fg = T(sFg, vec2(hx, hy), FG_SZ), ax = T(sAux, vec2(hx, hy), FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float selfk = (mat == 8.0 && ax.b >= 0.5 / 255.0) ? 1.0 - 0.85 * fg.a : 1.0;      
	c += gl * 0.6 * selfk;
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a); }
		}
	}
	if (mat == 1.0 && fg.a > 0.0) o = o * (1.0 - fg.a) + fg.rgb;      
	if (cC.y == 1.0) o = vec3(mat / 8.0, fv, refl);
	return vec4(o, 1.0);
}




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    PSOut2b _r = cascadah_ps(_vpos);
    FragColor0 = _r.a;
    FragColor1 = _r.b;
    FragColor2 = _r.c;
}

)SFGLSL";

static const char* const kSfGlsl_bison_cascadav_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sS2;
uniform sampler2D sBg1;
uniform sampler2D sRefl;
uniform sampler2D sScene;
uniform sampler2D sAxis;
uniform sampler2D sBl1;
uniform sampler2D sBl2;
uniform sampler2D sBl3;
uniform sampler2D sObj;
uniform sampler2D sObj1;
uniform sampler2D sObj2;
uniform sampler2D sObj3;
uniform sampler2D sBlurIn3;
uniform sampler2D sBg2;
uniform sampler2D sBlurIn2;
uniform sampler2D sBg3;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cFxBox uC[2]
#define cB uC[3]
#define cC uC[4]
#define cBlur uC[5]
#define cBox0 uC[6]
#define cBox1 uC[7]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;
layout(location = 1) out vec4 FragColor1;
layout(location = 2) out vec4 FragColor2;








   
   
   
   
   
   
   
   



   


  




   
   
   

   
   

   
   
   
   
   
   
   
   
   
   

const vec2 S2_SZ = vec2(3412, 1152);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512);
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const float FEET_Y = 1005.0;
const float D0 = 900.0;
const float Z_S1 = -73.69;          
const float Z_S3 = -271.15;         
const vec3 VIOLET = vec3(0.62, 0.42, 1.0);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
const vec3 SUN_DIR = vec3(-0.6, 0.3, -0.7);
const vec3 SUN_COL = vec3(1.0, 0.55, 0.25);
const vec3 LAMP_COL = vec3(1.0, 0.62, 0.28);

vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }
vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec3 grade(vec3 c) {          
	float dip = cA.y; if (dip <= 0.0) return c;
	vec3 p = saturate(srgb(c)); vec3 s = p * p * (3.0 - 2.0 * p);
	p = p + dip * 0.65 * (s - p);
	return lin(p) * (1.0 - dip * 0.18);
}
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
void light_par(int i, vec4 L, out vec3 col, out float R, out float DM) {
	vec4 lc = LC(i); vec3 own = lc.w > 0.5 ? lc.rgb : HADO_BLUE;      
	col = L.w < 0 ? VIOLET : own; R = L.w < 0 ? 300.0 : 170.0; DM = L.w < 0 ? 1100.0 : 760.0;
}
float att_of(float d, float R, float DM) { return 1.0 / (1.0 + sq(d / R)) * sq(saturate(1.0 - sq(d / DM))); }
float metal_of(vec3 alb) { float mx = max(alb.r, max(alb.g, alb.b)); float gold = saturate((alb.r - alb.b) / 0.25) * saturate(mx / 0.25); return saturate(0.35 + 0.65 * gold); }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5);      
	bool own = abs(m - mat) < 0.5 || (cA.w >= 0.0 && ((mat == 8.0 && m == 2.0 + cA.w) || (m == 8.0 && mat == 2.0 + cA.w)));
	return own ? T(sFg, h, FG_SZ).a : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_interior(vec2 h, float mat, vec3 N, vec3 L, float width_hd, float a) {
	if (a < 0.97) return 0.0;                                    
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}



vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return cTopA.rgb * saturate(nu);      
}
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y;      
}
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, float a, bool emitter) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = cAmb.rgb + top_light(N, cAmb.rgb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	 if (cTopW.z > 0.0) {      
		float fx = mat == 2.0 ? 0.5 * (cBox0.x + cBox0.z) : (mat == 3.0 ? 0.5 * (cBox1.x + cBox1.z) : h.x), sx = h_clamp((cTopW.w - fx) / 260.0, -1.0, 1.0);
		L = normalize(vec3(sx, 0.32, -0.5)); vec2 d = normalize(vec2(sx, -0.32)); float s = 0;  for (int q = 1; q <= 8; ++q) s += own_pt(floor(h + 0.5 + d * (q * 2.0)), mat);
		float b = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); b = b * b * (3.0 - 2.0 * b) * (0.45 + 0.55 * t) * t; float g = rim_interior(h, mat, N, L, 3.0, a);
		E = (E + saturate((h_dot(N, L) + 0.25) / 1.25) * 0.45 * vec3(1.0, 0.68, 0.40)) * vec3(0.97, 0.92, 0.85) + (b * 1.5 + g * 2.2) * cTopW.z * vec3(1.0, 0.64, 0.26); spec += (b * 0.05 + g * 0.22) * cTopW.z * vec3(1.0, 0.62, 0.24);
	} else {
	float r = rim_interior(h, mat, N, L, 2.4, a) * 2.0;
	E += (saturate((h_dot(N, L) + 0.25) / 1.25) + r) * 0.5 * SUN_COL;
	spec += r * 0.5 * 0.25 * SUN_COL; }
	E = top_fill(E, N);      
	int nl = int(cA.z);
	 for (int i = 0; i < nl; ++i) {
		if (emitter && LZ(i).w < 0) continue;
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float k = att_of(d, R, DM) * LZ(i).z;
		float rr = rim_interior(h, mat, N, Lv, 2.4, a);
		E += (saturate((h_dot(N, Lv) + 0.25) / 1.25) + rr) * k * col;
		spec += rr * k * 0.12 * col;
	}
	return alb * E + spec;
}

vec3 light_stage(vec3 alb, vec3 n, float Z, float X, float Y, float kd, float ks, float rim) {
	vec3 acc = vec3(0.0); int nl = int(cA.z); float met = metal_of(alb); float mx = max(alb.r, max(alb.g, alb.b));
	 for (int i = 0; i < nl; ++i) {
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		 if (d < DM) { float k = att_of(d, R, DM) * LZ(i).z;
		acc += alb * saturate((h_dot(n, Lv) + 0.1) / 1.1) * k * kd * col;
		if (ks > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); float nh = saturate(h_dot(n, H));
			acc += (h_pow(nh, 24.0) * 0.35 + h_pow(nh, 140.0)) * ks * k * met * (0.6 + 0.4 * alb / max(mx, 1e-3)) * col; }
		if (rim > 0) { float dx = Lv.x, dy = -Lv.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; float n2 = (n.x * dx + (-n.y) * dy) / nrm;
			acc += alb * h_pow(saturate(n2), 3.0) * (1.0 - n.z) * k * rim * col; } }
	}
	return acc;
}






struct PSOut2 { vec4 scene; vec4 bg; vec4 obj; };
PSOut2 compose_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	vec2 us = vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x);
	vec4 s2 = T(sS2, us, S2_SZ);
	vec3 c = grade(lin(s2.rgb));
	bool floorRow = hy >= 640.0;
	int nl = int(cA.z);
	if (floorRow && nl > 0) {           
		float Zf = D0 * (1.0 - 1.0 / max(rd.y, 0.3)); vec3 acc = vec3(0.0);
		 for (int i = 0; i < nl; ++i) {
			vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
			vec3 v = vec3(LZ(i).x - X, FEET_Y - LZ(i).y + 8.0, 40.0 - Zf); float d = length(v) + 1e-4;
			 if (d < DM) acc += c * saturate(v.y / d) * att_of(d, R, DM) * LZ(i).z * 0.22 * col;
		}
		c += acc;
	}
	c *= h_pow(cB.x, 2.2);
	vec3 bgc = c; vec4 objp = vec4(0.0);
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5), a = fg.a;
	float occ = 0; bool own = false;
	if (a > 0.0 && mat != 1.0) {
		vec3 alb = lin(saturate(fg.rgb / max(a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		bool emis = ax.b < 0.5 / 255.0;
		if ((mat == 2.0 || mat == 3.0) && ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0) a = 1.0 - h_pow(saturate(1.0 - a), 2.2);      
		vec3 o;
		if (mat == 2.0 || mat == 3.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, (mat - 2.0) == cA.w);
		else if (mat == 8.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, true);
		else if (mat == 5.0) o = alb;
		else if (mat == 6.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S1, X, Y, 0.5, 3.2, 0.0); }
		else if (mat == 7.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.5, 3.2 * 0.55, 0.0); }
		else { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.55, 0.0, 0.7); }       
		if (mat >= 4.0 && mat != 5.0 && mat != 8.0) o *= h_pow(cB.x, 2.2);
		c = c * (1.0 - a) + o * a;
		occ = a;
		own = (mat == 2.0 || mat == 3.0 || mat == 5.0 || mat == 8.0) && a > 0.5;
		if (mat != 2.0 && mat != 3.0 && mat != 5.0 && mat != 8.0) objp = vec4(o * a, a);
	}
	PSOut2 r;
	r.scene = vec4(c, (floorRow ? 1.0 - occ : 0.0) + (own ? 2.0 : 0.0));
	r.bg = vec4(bgc, 1.0); r.obj = objp;
	return r;
}
bool is_fighter(float A) { return A >= 1.5; }
float floor_vis(float A) { return A >= 1.5 ? A - 2.0 : A; }



vec4 axis_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float x = vpos.x;
	if (vpos.y < 1.0) {
		vec4 b = vec4(-1.0); int n = 0; float prev = 0;
		 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i;      
			float cv = textureLod(sObj, vec2((x + 0.5) / 2048.0, (y + 0.5) / 1024.0), float(0)).a;
			if (prev > 0.5 && cv <= 0.5 && n < 4) { float e = y - 0.5; if (n == 0) b.x = e; else if (n == 1) b.y = e; else if (n == 2) b.z = e; else b.w = e; ++n; }      
			prev = cv;
		}
		return b;
	}
	float H = 896.0;
	 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i; if (H < 896.0) break;
		vec2 rd = rowdata(y);
		if (T(sRefl, vec2(x + 4.0 * rd.x, y + 4.0 * cA.x), S2_SZ).r > 0.05) H = y; }
	return vec4(H, 0, 0, 1);
}


struct PSOut2b { vec4 a; vec4 b; vec4 c; };


PSOut2b cascada(vec2 vpos, vec2 dir) {
	bool pri = cBlur.w > 0.5 && cBlur.w < 1.5; vec2 P = floor(vpos) + 0.5, sz = pri ? vec2(2048, 1024) : MV_SZ, lim = pri ? vec2(1535.5, 895.5) : cBlur.w > 2.5 ? vec2(383.5, 223.5) : vec2(767.5, 447.5); if (cBlur.w > 0.5 && cBlur.w < 2.5) P *= 2.0;
	int N = int(cBlur.z); vec4 acc = vec4(0.0), acb = vec4(0.0), aco = vec4(0.0); float w = 0;
	 for (int i = -N; i <= N; ++i) { float d = i * cBlur.y, k = exp(-d * d / (2.0 * cBlur.x * cBlur.x)); vec4 uv = vec4(h_clamp(P + dir * d, 0.5, lim) / sz, 0, 0);
		vec4 sv = textureLod(sBlurIn, (uv).xy, float((uv).w)); if (pri) sv.a = is_fighter(sv.a) ? 1.0 : 0.0; acc += sv * k; acb += textureLod(sBlurIn2, (uv).xy, float((uv).w)) * k; aco += textureLod(sBlurIn3, (uv).xy, float((uv).w)) * k; w += k; }
	PSOut2b r; r.a = acc / w; r.b = acb / w; r.c = aco / w; return r; }
PSOut2b cascadah_ps(vec2 vpos) { return cascada(vpos, vec2(1, 0)); }
PSOut2b cascadav_ps(vec2 vpos) { return cascada(vpos, vec2(0, 1)); }

vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }




vec4 refl_at(float hx, float hy, float y0, int which) {
	float srcy = 2.0 * y0 - hy; if (srcy < 0.0) return vec4(0.0);
	float d = (hy - y0) * 1.25;
	float t = h_clamp((d - cB.z) / cB.w, 0.0, 3.0);
	vec4 uv0 = vec4((hx + 0.5) / 2048.0, (srcy + 0.5) / 1024.0, 0, 0);
	vec4 hu = vec4((hx + 0.5) * 0.5 / MV_SZ.x, (srcy + 0.5) * 0.5 / MV_SZ.y, 0, 0);
	vec4 hq = vec4(min((vec2(hx, srcy) + 0.5) * 0.25, vec2(383.5, 223.5)) / MV_SZ, 0, 0);
	vec4 s0, l1, l2, l3;
	if (which == 1) { l1 = textureLod(sBg1, (hu).xy, float((hu).w)); s0 = l1; l2 = textureLod(sBg2, (hq).xy, float((hq).w)); l3 = textureLod(sBg3, (hq).xy, float((hq).w)); }      
	else if (which == 2) { s0 = textureLod(sObj, (uv0).xy, float((uv0).w)); l1 = textureLod(sObj1, (hu).xy, float((hu).w)); l2 = textureLod(sObj2, (hq).xy, float((hq).w)); l3 = textureLod(sObj3, (hq).xy, float((hq).w)); }
	else { s0 = textureLod(sScene, (uv0).xy, float((uv0).w)); l1 = textureLod(sBl1, (hu).xy, float((hu).w)); l2 = textureLod(sBl2, (hq).xy, float((hq).w)); l3 = textureLod(sBl3, (hq).xy, float((hq).w)); }
	if (which == 0) s0.a = is_fighter(s0.a) ? 1.0 : 0.0;
	vec4 V = t < 1.0 ? h_mix(s0, l1, t) : (t < 2.0 ? h_mix(l1, l2, t - 1.0) : h_mix(l2, l3, t - 2.0));
	vec3 R = V.rgb; float A = which == 1 ? 1.0 : V.a;      
	return vec4(R * exp(-d / cC.x), A);
}


vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec4 sc = textureLod(sScene, vec2((hx + 0.5) / 2048.0, (hy + 0.5) / 1024.0), float(0));
	vec3 c = sc.rgb;
	vec2 rd = rowdata(hy);
	float refl = T(sRefl, vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x), S2_SZ).r;
	float fv = floor_vis(sc.a);                                        
	if (fv > 0.0) {
		float G = cC.w;
		 if (cB.y * refl > 0.0) {      
		float H = textureLod(sAxis, vec2((hx + 0.5) / 2048.0, 0.75), float(0)).r;
		
		vec3 R = vec3(0.0);
		if (hy > H) R = refl_at(hx, hy, H, 1).rgb;
		
		
		
		vec3 Po = vec3(0.0); float Ao = 0;
		 for (int q = -3; q <= 3; ++q) {
			float wq = exp(-q * q / 4.5) / 3.6942;
			vec4 bs = textureLod(sAxis, vec2((h_clamp(hx + q * 8.0, 0.0, 1535.0) + 0.5) / 2048.0, 0.25), float(0));
			float b = -1.0;
			if (bs.x >= 0 && bs.x < hy) b = max(b, bs.x);
			if (bs.y >= 0 && bs.y < hy) b = max(b, bs.y);
			if (bs.z >= 0 && bs.z < hy) b = max(b, bs.z);
			if (bs.w >= 0 && bs.w < hy) b = max(b, bs.w);
			if (b >= 0) { vec4 o = refl_at(hx, hy, b, 2); Po += o.rgb * wq; Ao += saturate(o.a) * exp(-(hy - b) * 1.25 / cC.x) * wq; }
		}
		R = R * (1.0 - saturate(Ao)) + Po;      
		
		
		
		float ax = G, best = 1e9;
		 for (int k = 0; k < 2; ++k) { vec4 bx = k == 0 ? cBox0 : cBox1;
			if (bx.z > bx.x && bx.w > 0 && hx >= bx.x - 96 && hx < bx.z + 96) { float dc = abs(hx - 0.5 * (bx.x + bx.z)); if (dc < best) { best = dc; ax = bx.w; } } }
		if (ax > 0 && hy > ax) { vec4 r = refl_at(hx, hy, ax, 0); R = h_mix(R, r.rgb, saturate(r.a)); }
		c += R * cB.y * refl * fv; }
		
		float ytop = 780.0, prof = saturate((Y - ytop) / 25.0) * exp(-max(Y - ytop, 0.0) / 210.0); float acc = 0;
		int nlp = int(cC.z);
		 for (int l = 0; l < 8; ++l) { float xl = uC[30 + int(l)].x - X;  if (l < nlp && abs(xl) < 30.0) acc += uC[30 + int(l)].z * exp(-sq(xl / 9.0)); }
		c += prof * acc * LAMP_COL * 0.35 * refl * fv;
		
		
		
		int nl = int(cA.z); vec3 st = vec3(0.0), dfl = vec3(0.0);
		float Gy = (G > 0 ? G : 820.0) * 1.25 - 20.0;
		 for (int i = 0; i < nl; ++i) { vec3 col; float R2, DM; light_par(i, LZ(i), col, R2, DM);
			float e = LZ(i).z / 13.0, ym = 2.0 * Gy - LZ(i).y, h = max(Gy - LZ(i).y, 0.0);
			st += col * e * exp(-sq((X - LZ(i).x) / 85.0) * 0.5 - sq((Y - ym) / 150.0) * 0.5);
			float sx = 150.0 + 0.35 * h, yc = Gy + 25.0, sy = Y < yc ? 90.0 + 0.4 * h : 80.0;      
			dfl += col * e * exp(-sq((X - LZ(i).x) / sx) * 0.5 - sq((Y - yc) / sy) * 0.5); }
		float fm = 1.0;
		c += fm * (st * 1.1 + dfl * 0.45) * refl * fv;      
	}
	
	int nlp2 = int(cC.z);
	 for (int l = 0; l < 8; ++l) {
		vec2 pl = vec2(X, Y) - uC[30 + int(l)].xy; float d2 = h_dot(pl, pl);  if (l < nlp2 && d2 < 25000.0)
		c += LAMP_COL * uC[30 + int(l)].z * (0.10 * exp(-d2 / (2.0 * 14.0 * 14.0)) + 0.04 * exp(-d2 / (2.0 * 45.0 * 45.0)));
	}
	
	int nl2 = int(cA.z); vec3 gl = vec3(0.0);
	 for (int i = 0; i < nl2; ++i) { vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y); float e = LZ(i).z / 13.0;
		 if (d2 < 150000.0) gl += col * e * (0.30 * exp(-d2 / (2.0 * 30.0 * 30.0)) + 0.16 * exp(-d2 / (2.0 * 80.0 * 80.0))); }
	vec4 fg = T(sFg, vec2(hx, hy), FG_SZ), ax = T(sAux, vec2(hx, hy), FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float selfk = (mat == 8.0 && ax.b >= 0.5 / 255.0) ? 1.0 - 0.85 * fg.a : 1.0;      
	c += gl * 0.6 * selfk;
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a); }
		}
	}
	if (mat == 1.0 && fg.a > 0.0) o = o * (1.0 - fg.a) + fg.rgb;      
	if (cC.y == 1.0) o = vec3(mat / 8.0, fv, refl);
	return vec4(o, 1.0);
}




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    PSOut2b _r = cascadav_ps(_vpos);
    FragColor0 = _r.a;
    FragColor1 = _r.b;
    FragColor2 = _r.c;
}

)SFGLSL";

static const char* const kSfGlsl_bison_main_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sS2;
uniform sampler2D sBg1;
uniform sampler2D sRefl;
uniform sampler2D sScene;
uniform sampler2D sAxis;
uniform sampler2D sBl1;
uniform sampler2D sBl2;
uniform sampler2D sBl3;
uniform sampler2D sObj;
uniform sampler2D sObj1;
uniform sampler2D sObj2;
uniform sampler2D sObj3;
uniform sampler2D sBlurIn3;
uniform sampler2D sBg2;
uniform sampler2D sBlurIn2;
uniform sampler2D sBg3;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cFxBox uC[2]
#define cB uC[3]
#define cC uC[4]
#define cBlur uC[5]
#define cBox0 uC[6]
#define cBox1 uC[7]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;








   
   
   
   
   
   
   
   



   


  




   
   
   

   
   

   
   
   
   
   
   
   
   
   
   

const vec2 S2_SZ = vec2(3412, 1152);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512);
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const float FEET_Y = 1005.0;
const float D0 = 900.0;
const float Z_S1 = -73.69;          
const float Z_S3 = -271.15;         
const vec3 VIOLET = vec3(0.62, 0.42, 1.0);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
const vec3 SUN_DIR = vec3(-0.6, 0.3, -0.7);
const vec3 SUN_COL = vec3(1.0, 0.55, 0.25);
const vec3 LAMP_COL = vec3(1.0, 0.62, 0.28);

vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }
vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec3 grade(vec3 c) {          
	float dip = cA.y; if (dip <= 0.0) return c;
	vec3 p = saturate(srgb(c)); vec3 s = p * p * (3.0 - 2.0 * p);
	p = p + dip * 0.65 * (s - p);
	return lin(p) * (1.0 - dip * 0.18);
}
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
void light_par(int i, vec4 L, out vec3 col, out float R, out float DM) {
	vec4 lc = LC(i); vec3 own = lc.w > 0.5 ? lc.rgb : HADO_BLUE;      
	col = L.w < 0 ? VIOLET : own; R = L.w < 0 ? 300.0 : 170.0; DM = L.w < 0 ? 1100.0 : 760.0;
}
float att_of(float d, float R, float DM) { return 1.0 / (1.0 + sq(d / R)) * sq(saturate(1.0 - sq(d / DM))); }
float metal_of(vec3 alb) { float mx = max(alb.r, max(alb.g, alb.b)); float gold = saturate((alb.r - alb.b) / 0.25) * saturate(mx / 0.25); return saturate(0.35 + 0.65 * gold); }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5);      
	bool own = abs(m - mat) < 0.5 || (cA.w >= 0.0 && ((mat == 8.0 && m == 2.0 + cA.w) || (m == 8.0 && mat == 2.0 + cA.w)));
	return own ? T(sFg, h, FG_SZ).a : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_interior(vec2 h, float mat, vec3 N, vec3 L, float width_hd, float a) {
	if (a < 0.97) return 0.0;                                    
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}



vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return cTopA.rgb * saturate(nu);      
}
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y;      
}
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, float a, bool emitter) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = cAmb.rgb + top_light(N, cAmb.rgb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	 if (cTopW.z > 0.0) {      
		float fx = mat == 2.0 ? 0.5 * (cBox0.x + cBox0.z) : (mat == 3.0 ? 0.5 * (cBox1.x + cBox1.z) : h.x), sx = h_clamp((cTopW.w - fx) / 260.0, -1.0, 1.0);
		L = normalize(vec3(sx, 0.32, -0.5)); vec2 d = normalize(vec2(sx, -0.32)); float s = 0;  for (int q = 1; q <= 8; ++q) s += own_pt(floor(h + 0.5 + d * (q * 2.0)), mat);
		float b = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); b = b * b * (3.0 - 2.0 * b) * (0.45 + 0.55 * t) * t; float g = rim_interior(h, mat, N, L, 3.0, a);
		E = (E + saturate((h_dot(N, L) + 0.25) / 1.25) * 0.45 * vec3(1.0, 0.68, 0.40)) * vec3(0.97, 0.92, 0.85) + (b * 1.5 + g * 2.2) * cTopW.z * vec3(1.0, 0.64, 0.26); spec += (b * 0.05 + g * 0.22) * cTopW.z * vec3(1.0, 0.62, 0.24);
	} else {
	float r = rim_interior(h, mat, N, L, 2.4, a) * 2.0;
	E += (saturate((h_dot(N, L) + 0.25) / 1.25) + r) * 0.5 * SUN_COL;
	spec += r * 0.5 * 0.25 * SUN_COL; }
	E = top_fill(E, N);      
	int nl = int(cA.z);
	 for (int i = 0; i < nl; ++i) {
		if (emitter && LZ(i).w < 0) continue;
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float k = att_of(d, R, DM) * LZ(i).z;
		float rr = rim_interior(h, mat, N, Lv, 2.4, a);
		E += (saturate((h_dot(N, Lv) + 0.25) / 1.25) + rr) * k * col;
		spec += rr * k * 0.12 * col;
	}
	return alb * E + spec;
}

vec3 light_stage(vec3 alb, vec3 n, float Z, float X, float Y, float kd, float ks, float rim) {
	vec3 acc = vec3(0.0); int nl = int(cA.z); float met = metal_of(alb); float mx = max(alb.r, max(alb.g, alb.b));
	 for (int i = 0; i < nl; ++i) {
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		 if (d < DM) { float k = att_of(d, R, DM) * LZ(i).z;
		acc += alb * saturate((h_dot(n, Lv) + 0.1) / 1.1) * k * kd * col;
		if (ks > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); float nh = saturate(h_dot(n, H));
			acc += (h_pow(nh, 24.0) * 0.35 + h_pow(nh, 140.0)) * ks * k * met * (0.6 + 0.4 * alb / max(mx, 1e-3)) * col; }
		if (rim > 0) { float dx = Lv.x, dy = -Lv.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; float n2 = (n.x * dx + (-n.y) * dy) / nrm;
			acc += alb * h_pow(saturate(n2), 3.0) * (1.0 - n.z) * k * rim * col; } }
	}
	return acc;
}






struct PSOut2 { vec4 scene; vec4 bg; vec4 obj; };
PSOut2 compose_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	vec2 us = vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x);
	vec4 s2 = T(sS2, us, S2_SZ);
	vec3 c = grade(lin(s2.rgb));
	bool floorRow = hy >= 640.0;
	int nl = int(cA.z);
	if (floorRow && nl > 0) {           
		float Zf = D0 * (1.0 - 1.0 / max(rd.y, 0.3)); vec3 acc = vec3(0.0);
		 for (int i = 0; i < nl; ++i) {
			vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
			vec3 v = vec3(LZ(i).x - X, FEET_Y - LZ(i).y + 8.0, 40.0 - Zf); float d = length(v) + 1e-4;
			 if (d < DM) acc += c * saturate(v.y / d) * att_of(d, R, DM) * LZ(i).z * 0.22 * col;
		}
		c += acc;
	}
	c *= h_pow(cB.x, 2.2);
	vec3 bgc = c; vec4 objp = vec4(0.0);
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5), a = fg.a;
	float occ = 0; bool own = false;
	if (a > 0.0 && mat != 1.0) {
		vec3 alb = lin(saturate(fg.rgb / max(a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		bool emis = ax.b < 0.5 / 255.0;
		if ((mat == 2.0 || mat == 3.0) && ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0) a = 1.0 - h_pow(saturate(1.0 - a), 2.2);      
		vec3 o;
		if (mat == 2.0 || mat == 3.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, (mat - 2.0) == cA.w);
		else if (mat == 8.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, true);
		else if (mat == 5.0) o = alb;
		else if (mat == 6.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S1, X, Y, 0.5, 3.2, 0.0); }
		else if (mat == 7.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.5, 3.2 * 0.55, 0.0); }
		else { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.55, 0.0, 0.7); }       
		if (mat >= 4.0 && mat != 5.0 && mat != 8.0) o *= h_pow(cB.x, 2.2);
		c = c * (1.0 - a) + o * a;
		occ = a;
		own = (mat == 2.0 || mat == 3.0 || mat == 5.0 || mat == 8.0) && a > 0.5;
		if (mat != 2.0 && mat != 3.0 && mat != 5.0 && mat != 8.0) objp = vec4(o * a, a);
	}
	PSOut2 r;
	r.scene = vec4(c, (floorRow ? 1.0 - occ : 0.0) + (own ? 2.0 : 0.0));
	r.bg = vec4(bgc, 1.0); r.obj = objp;
	return r;
}
bool is_fighter(float A) { return A >= 1.5; }
float floor_vis(float A) { return A >= 1.5 ? A - 2.0 : A; }



vec4 axis_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float x = vpos.x;
	if (vpos.y < 1.0) {
		vec4 b = vec4(-1.0); int n = 0; float prev = 0;
		 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i;      
			float cv = textureLod(sObj, vec2((x + 0.5) / 2048.0, (y + 0.5) / 1024.0), float(0)).a;
			if (prev > 0.5 && cv <= 0.5 && n < 4) { float e = y - 0.5; if (n == 0) b.x = e; else if (n == 1) b.y = e; else if (n == 2) b.z = e; else b.w = e; ++n; }      
			prev = cv;
		}
		return b;
	}
	float H = 896.0;
	 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i; if (H < 896.0) break;
		vec2 rd = rowdata(y);
		if (T(sRefl, vec2(x + 4.0 * rd.x, y + 4.0 * cA.x), S2_SZ).r > 0.05) H = y; }
	return vec4(H, 0, 0, 1);
}


struct PSOut2b { vec4 a; vec4 b; vec4 c; };


PSOut2b cascada(vec2 vpos, vec2 dir) {
	bool pri = cBlur.w > 0.5 && cBlur.w < 1.5; vec2 P = floor(vpos) + 0.5, sz = pri ? vec2(2048, 1024) : MV_SZ, lim = pri ? vec2(1535.5, 895.5) : cBlur.w > 2.5 ? vec2(383.5, 223.5) : vec2(767.5, 447.5); if (cBlur.w > 0.5 && cBlur.w < 2.5) P *= 2.0;
	int N = int(cBlur.z); vec4 acc = vec4(0.0), acb = vec4(0.0), aco = vec4(0.0); float w = 0;
	 for (int i = -N; i <= N; ++i) { float d = i * cBlur.y, k = exp(-d * d / (2.0 * cBlur.x * cBlur.x)); vec4 uv = vec4(h_clamp(P + dir * d, 0.5, lim) / sz, 0, 0);
		vec4 sv = textureLod(sBlurIn, (uv).xy, float((uv).w)); if (pri) sv.a = is_fighter(sv.a) ? 1.0 : 0.0; acc += sv * k; acb += textureLod(sBlurIn2, (uv).xy, float((uv).w)) * k; aco += textureLod(sBlurIn3, (uv).xy, float((uv).w)) * k; w += k; }
	PSOut2b r; r.a = acc / w; r.b = acb / w; r.c = aco / w; return r; }
PSOut2b cascadah_ps(vec2 vpos) { return cascada(vpos, vec2(1, 0)); }
PSOut2b cascadav_ps(vec2 vpos) { return cascada(vpos, vec2(0, 1)); }

vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }




vec4 refl_at(float hx, float hy, float y0, int which) {
	float srcy = 2.0 * y0 - hy; if (srcy < 0.0) return vec4(0.0);
	float d = (hy - y0) * 1.25;
	float t = h_clamp((d - cB.z) / cB.w, 0.0, 3.0);
	vec4 uv0 = vec4((hx + 0.5) / 2048.0, (srcy + 0.5) / 1024.0, 0, 0);
	vec4 hu = vec4((hx + 0.5) * 0.5 / MV_SZ.x, (srcy + 0.5) * 0.5 / MV_SZ.y, 0, 0);
	vec4 hq = vec4(min((vec2(hx, srcy) + 0.5) * 0.25, vec2(383.5, 223.5)) / MV_SZ, 0, 0);
	vec4 s0, l1, l2, l3;
	if (which == 1) { l1 = textureLod(sBg1, (hu).xy, float((hu).w)); s0 = l1; l2 = textureLod(sBg2, (hq).xy, float((hq).w)); l3 = textureLod(sBg3, (hq).xy, float((hq).w)); }      
	else if (which == 2) { s0 = textureLod(sObj, (uv0).xy, float((uv0).w)); l1 = textureLod(sObj1, (hu).xy, float((hu).w)); l2 = textureLod(sObj2, (hq).xy, float((hq).w)); l3 = textureLod(sObj3, (hq).xy, float((hq).w)); }
	else { s0 = textureLod(sScene, (uv0).xy, float((uv0).w)); l1 = textureLod(sBl1, (hu).xy, float((hu).w)); l2 = textureLod(sBl2, (hq).xy, float((hq).w)); l3 = textureLod(sBl3, (hq).xy, float((hq).w)); }
	if (which == 0) s0.a = is_fighter(s0.a) ? 1.0 : 0.0;
	vec4 V = t < 1.0 ? h_mix(s0, l1, t) : (t < 2.0 ? h_mix(l1, l2, t - 1.0) : h_mix(l2, l3, t - 2.0));
	vec3 R = V.rgb; float A = which == 1 ? 1.0 : V.a;      
	return vec4(R * exp(-d / cC.x), A);
}


vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec4 sc = textureLod(sScene, vec2((hx + 0.5) / 2048.0, (hy + 0.5) / 1024.0), float(0));
	vec3 c = sc.rgb;
	vec2 rd = rowdata(hy);
	float refl = T(sRefl, vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x), S2_SZ).r;
	float fv = floor_vis(sc.a);                                        
	if (fv > 0.0) {
		float G = cC.w;
		 if (cB.y * refl > 0.0) {      
		float H = textureLod(sAxis, vec2((hx + 0.5) / 2048.0, 0.75), float(0)).r;
		
		vec3 R = vec3(0.0);
		if (hy > H) R = refl_at(hx, hy, H, 1).rgb;
		
		
		
		vec3 Po = vec3(0.0); float Ao = 0;
		 for (int q = -3; q <= 3; ++q) {
			float wq = exp(-q * q / 4.5) / 3.6942;
			vec4 bs = textureLod(sAxis, vec2((h_clamp(hx + q * 8.0, 0.0, 1535.0) + 0.5) / 2048.0, 0.25), float(0));
			float b = -1.0;
			if (bs.x >= 0 && bs.x < hy) b = max(b, bs.x);
			if (bs.y >= 0 && bs.y < hy) b = max(b, bs.y);
			if (bs.z >= 0 && bs.z < hy) b = max(b, bs.z);
			if (bs.w >= 0 && bs.w < hy) b = max(b, bs.w);
			if (b >= 0) { vec4 o = refl_at(hx, hy, b, 2); Po += o.rgb * wq; Ao += saturate(o.a) * exp(-(hy - b) * 1.25 / cC.x) * wq; }
		}
		R = R * (1.0 - saturate(Ao)) + Po;      
		
		
		
		float ax = G, best = 1e9;
		 for (int k = 0; k < 2; ++k) { vec4 bx = k == 0 ? cBox0 : cBox1;
			if (bx.z > bx.x && bx.w > 0 && hx >= bx.x - 96 && hx < bx.z + 96) { float dc = abs(hx - 0.5 * (bx.x + bx.z)); if (dc < best) { best = dc; ax = bx.w; } } }
		if (ax > 0 && hy > ax) { vec4 r = refl_at(hx, hy, ax, 0); R = h_mix(R, r.rgb, saturate(r.a)); }
		c += R * cB.y * refl * fv; }
		
		float ytop = 780.0, prof = saturate((Y - ytop) / 25.0) * exp(-max(Y - ytop, 0.0) / 210.0); float acc = 0;
		int nlp = int(cC.z);
		 for (int l = 0; l < 8; ++l) { float xl = uC[30 + int(l)].x - X;  if (l < nlp && abs(xl) < 30.0) acc += uC[30 + int(l)].z * exp(-sq(xl / 9.0)); }
		c += prof * acc * LAMP_COL * 0.35 * refl * fv;
		
		
		
		int nl = int(cA.z); vec3 st = vec3(0.0), dfl = vec3(0.0);
		float Gy = (G > 0 ? G : 820.0) * 1.25 - 20.0;
		 for (int i = 0; i < nl; ++i) { vec3 col; float R2, DM; light_par(i, LZ(i), col, R2, DM);
			float e = LZ(i).z / 13.0, ym = 2.0 * Gy - LZ(i).y, h = max(Gy - LZ(i).y, 0.0);
			st += col * e * exp(-sq((X - LZ(i).x) / 85.0) * 0.5 - sq((Y - ym) / 150.0) * 0.5);
			float sx = 150.0 + 0.35 * h, yc = Gy + 25.0, sy = Y < yc ? 90.0 + 0.4 * h : 80.0;      
			dfl += col * e * exp(-sq((X - LZ(i).x) / sx) * 0.5 - sq((Y - yc) / sy) * 0.5); }
		float fm = 1.0;
		c += fm * (st * 1.1 + dfl * 0.45) * refl * fv;      
	}
	
	int nlp2 = int(cC.z);
	 for (int l = 0; l < 8; ++l) {
		vec2 pl = vec2(X, Y) - uC[30 + int(l)].xy; float d2 = h_dot(pl, pl);  if (l < nlp2 && d2 < 25000.0)
		c += LAMP_COL * uC[30 + int(l)].z * (0.10 * exp(-d2 / (2.0 * 14.0 * 14.0)) + 0.04 * exp(-d2 / (2.0 * 45.0 * 45.0)));
	}
	
	int nl2 = int(cA.z); vec3 gl = vec3(0.0);
	 for (int i = 0; i < nl2; ++i) { vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y); float e = LZ(i).z / 13.0;
		 if (d2 < 150000.0) gl += col * e * (0.30 * exp(-d2 / (2.0 * 30.0 * 30.0)) + 0.16 * exp(-d2 / (2.0 * 80.0 * 80.0))); }
	vec4 fg = T(sFg, vec2(hx, hy), FG_SZ), ax = T(sAux, vec2(hx, hy), FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float selfk = (mat == 8.0 && ax.b >= 0.5 / 255.0) ? 1.0 - 0.85 * fg.a : 1.0;      
	c += gl * 0.6 * selfk;
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a); }
		}
	}
	if (mat == 1.0 && fg.a > 0.0) o = o * (1.0 - fg.a) + fg.rgb;      
	if (cC.y == 1.0) o = vec3(mat / 8.0, fv, refl);
	return vec4(o, 1.0);
}




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_bison_fast_main_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sFg;
uniform sampler2D sAux;
uniform sampler2D sRows;
uniform sampler2D sS2;
uniform sampler2D sBg1;
uniform sampler2D sRefl;
uniform sampler2D sScene;
uniform sampler2D sAxis;
uniform sampler2D sBl1;
uniform sampler2D sBl2;
uniform sampler2D sBl3;
uniform sampler2D sObj;
uniform sampler2D sObj1;
uniform sampler2D sObj2;
uniform sampler2D sObj3;
uniform sampler2D sBlurIn3;
uniform sampler2D sBg2;
uniform sampler2D sBlurIn2;
uniform sampler2D sBg3;
uniform sampler2D sBlurIn;
uniform vec4 uC[96];
#define cA uC[0]
#define cAmb uC[1]
#define cFxBox uC[2]
#define cB uC[3]
#define cC uC[4]
#define cBlur uC[5]
#define cBox0 uC[6]
#define cBox1 uC[7]
#define cTopA uC[26]
#define cTopU uC[27]
#define cTopW uC[28]
layout(location = 0) out vec4 FragColor0;








   
   
   
   
   
   
   
   



   


  




   
   
   

   
   

   
   
   
   
   
   
   
   
   
   

const vec2 S2_SZ = vec2(3412, 1152);
const vec2 FG_SZ = vec2(2048, 1024);


const vec2 MH_SZ = vec2(1024, 1024), MV_SZ = vec2(1024, 512);
const vec3 LUM = vec3(0.2126, 0.7152, 0.0722);
const float FEET_Y = 1005.0;
const float D0 = 900.0;
const float Z_S1 = -73.69;          
const float Z_S3 = -271.15;         
const vec3 VIOLET = vec3(0.62, 0.42, 1.0);
const vec3 HADO_BLUE = vec3(0.16, 0.38, 1.0);
   
const vec3 SUN_DIR = vec3(-0.6, 0.3, -0.7);
const vec3 SUN_COL = vec3(1.0, 0.55, 0.25);
const vec3 LAMP_COL = vec3(1.0, 0.62, 0.28);

vec3 lin(vec3 c) { return c * c; }
vec3 srgb(vec3 c) { return sqrt(max(c, vec3(0.0))); }
vec4 T(sampler2D s, vec2 texel, vec2 size) { return textureLod(s, ((texel + 0.5) / size), float(0)); }
float sq(float x) { return x * x; }
vec2 rowdata(float hy) {
	float rowf = (hy + 0.5) / 4.0 - 0.5;
	float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
	vec4 a = textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)), b = textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0));
	return h_mix(a.xy, b.xy, t);
}
vec3 grade(vec3 c) {          
	float dip = cA.y; if (dip <= 0.0) return c;
	vec3 p = saturate(srgb(c)); vec3 s = p * p * (3.0 - 2.0 * p);
	p = p + dip * 0.65 * (s - p);
	return lin(p) * (1.0 - dip * 0.18);
}
vec4 LZ(int i) { return textureLod(sRows, vec2((224.5 + i) / 256.0, 0.5), float(0)); }
vec4 LC(int i) { return textureLod(sRows, vec2((240.5 + i) / 256.0, 0.5), float(0)); }
void light_par(int i, vec4 L, out vec3 col, out float R, out float DM) {
	vec4 lc = LC(i); vec3 own = lc.w > 0.5 ? lc.rgb : HADO_BLUE;      
	col = L.w < 0 ? VIOLET : own; R = L.w < 0 ? 300.0 : 170.0; DM = L.w < 0 ? 1100.0 : 760.0;
}
float att_of(float d, float R, float DM) { return 1.0 / (1.0 + sq(d / R)) * sq(saturate(1.0 - sq(d / DM))); }
float metal_of(vec3 alb) { float mx = max(alb.r, max(alb.g, alb.b)); float gold = saturate((alb.r - alb.b) / 0.25) * saturate(mx / 0.25); return saturate(0.35 + 0.65 * gold); }


float own_pt(vec2 h, float mat) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5);      
	bool own = abs(m - mat) < 0.5 || (cA.w >= 0.0 && ((mat == 8.0 && m == 2.0 + cA.w) || (m == 8.0 && mat == 2.0 + cA.w)));
	return own ? T(sFg, h, FG_SZ).a : 0.0; }
float own_alpha(vec2 p, float mat) { vec2 b = floor(p), t = p - b;
	return h_mix(h_mix(own_pt(b, mat), own_pt(b + vec2(1, 0), mat), t.x), h_mix(own_pt(b + vec2(0, 1), mat), own_pt(b + vec2(1, 1), mat), t.x), t.y); }
float fpt(vec2 h) { vec4 a = T(sAux, h, FG_SZ); float m = floor(a.a * 255.0 + 0.5); return (m == 2.0 || m == 3.0) ? 1.0 : 0.0; }
float fcov(vec2 p) { vec2 b = floor(p), t = p - b;      
	return h_mix(h_mix(fpt(b), fpt(b + vec2(1, 0)), t.x), h_mix(fpt(b + vec2(0, 1)), fpt(b + vec2(1, 1)), t.x), t.y); }

float fpx(vec2 h) { return h_step(abs(T(sAux, h, FG_SZ).a * 255.0 - 2.5), 0.75); }
vec2 gradf(vec2 h) { return vec2(fpx(h + vec2(2, 0)) - fpx(h - vec2(2, 0)), fpx(h + vec2(0, 2)) - fpx(h - vec2(0, 2))); }
 vec2 g_grad = vec2(0.0);      
 float g_soft = 1.0;      
float edge_soft(vec2 h, float mat) {
	return (own_alpha(h + vec2(2.5, 0), mat) + own_alpha(h - vec2(2.5, 0), mat) + own_alpha(h + vec2(0, 2.5), mat) + own_alpha(h - vec2(0, 2.5), mat)
		+ own_alpha(h + vec2(1.8, 1.8), mat) + own_alpha(h - vec2(1.8, 1.8), mat) + own_alpha(h + vec2(1.8, -1.8), mat) + own_alpha(h - vec2(1.8, -1.8), mat)) / 8.0; }
float rim_interior(vec2 h, float mat, vec3 N, vec3 L, float width_hd, float a) {
	if (a < 0.97) return 0.0;                                    
	float dx = L.x, dy = -L.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; dx /= nrm; dy /= nrm; vec2 d = vec2(dx, dy);
	float acc = 0.0;      
	float outside = saturate(1.0 - acc / 2.0); if (outside <= 0.0) return 0.0;
	float gx = g_grad.x, gy = g_grad.y;
	vec2 ns = -vec2(gx, gy); float gl = length(ns); ns = gl > 1e-3 ? ns / gl : d;
	float facing = saturate(0.6 * h_dot(ns, d) + 0.4 * (N.x * dx + (-N.y) * dy));
	
	float dd = (g_soft - 0.5) / 0.12, w0 = 1.35 * width_hd / 3.2;
	return h_pow(facing, 1.5) * saturate(nrm) * exp(-sq((dd - 1.4 * width_hd / 3.2) / w0)) * 1.15 * h_step(0.38, g_soft);
}



vec3 top_light(vec3 N, vec3 amb) {
	float nu = h_dot(N, cTopU.xyz);
	return cTopA.rgb * saturate(nu);      
}
vec3 top_fill(vec3 E, vec3 N) { float nu = h_dot(N, cTopU.xyz); float k = cTopA.w * smoothstep(cTopU.w, cTopW.x, nu);
	return E + max(1.0 - E, 0.0) * k + cTopA.rgb * saturate(nu) * cTopW.y;      
}
vec3 shade_fighter(vec3 alb, vec3 N, float Z, float X, float Y, vec2 h, float mat, float a, bool emitter) {
	vec4 cz = vec4(own_pt(h + vec2(3, 0), mat), own_pt(h - vec2(3, 0), mat), own_pt(h + vec2(0, 3), mat), own_pt(h - vec2(0, 3), mat));
	vec4 ce = vec4(own_pt(h + vec2(2, 2), mat), own_pt(h - vec2(2, 2), mat), own_pt(h + vec2(2, -2), mat), own_pt(h - vec2(2, -2), mat));
	g_grad = vec2(cz.x - cz.y, cz.z - cz.w); g_soft = 1.0;  if (h_dot(cz + ce, 1.0) < 7.99) g_soft = edge_soft(h, mat);      
	vec3 E = cAmb.rgb + top_light(N, cAmb.rgb), spec = vec3(0.0);
	vec3 L = normalize(SUN_DIR);
	 if (cTopW.z > 0.0) {      
		float fx = mat == 2.0 ? 0.5 * (cBox0.x + cBox0.z) : (mat == 3.0 ? 0.5 * (cBox1.x + cBox1.z) : h.x), sx = h_clamp((cTopW.w - fx) / 260.0, -1.0, 1.0);
		L = normalize(vec3(sx, 0.32, -0.5)); vec2 d = normalize(vec2(sx, -0.32)); float s = 0;  for (int q = 1; q <= 8; ++q) s += own_pt(floor(h + 0.5 + d * (q * 2.0)), mat);
		float b = 1.0 - s / 8.0, t = saturate(N.x * d.x - N.y * d.y + 0.3); b = b * b * (3.0 - 2.0 * b) * (0.45 + 0.55 * t) * t; float g = rim_interior(h, mat, N, L, 3.0, a);
		E = (E + saturate((h_dot(N, L) + 0.25) / 1.25) * 0.45 * vec3(1.0, 0.68, 0.40)) * vec3(0.97, 0.92, 0.85) + (b * 1.5 + g * 2.2) * cTopW.z * vec3(1.0, 0.64, 0.26); spec += (b * 0.05 + g * 0.22) * cTopW.z * vec3(1.0, 0.62, 0.24);
	} else {
	float r = rim_interior(h, mat, N, L, 2.4, a) * 2.0;
	E += (saturate((h_dot(N, L) + 0.25) / 1.25) + r) * 0.5 * SUN_COL;
	spec += r * 0.5 * 0.25 * SUN_COL; }
	E = top_fill(E, N);      
	int nl = int(cA.z);
	 for (int i = 0; i < nl; ++i) {
		if (emitter && LZ(i).w < 0) continue;
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		float k = att_of(d, R, DM) * LZ(i).z;
		float rr = rim_interior(h, mat, N, Lv, 2.4, a);
		E += (saturate((h_dot(N, Lv) + 0.25) / 1.25) + rr) * k * col;
		spec += rr * k * 0.12 * col;
	}
	return alb * E + spec;
}

vec3 light_stage(vec3 alb, vec3 n, float Z, float X, float Y, float kd, float ks, float rim) {
	vec3 acc = vec3(0.0); int nl = int(cA.z); float met = metal_of(alb); float mx = max(alb.r, max(alb.g, alb.b));
	 for (int i = 0; i < nl; ++i) {
		vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		vec3 v = vec3(LZ(i).x - X, -(LZ(i).y - Y), 40.0 - Z); float d = length(v) + 1e-4; vec3 Lv = v / d;
		 if (d < DM) { float k = att_of(d, R, DM) * LZ(i).z;
		acc += alb * saturate((h_dot(n, Lv) + 0.1) / 1.1) * k * kd * col;
		if (ks > 0) { vec3 H = normalize(Lv + vec3(0, 0, 1)); float nh = saturate(h_dot(n, H));
			acc += (h_pow(nh, 24.0) * 0.35 + h_pow(nh, 140.0)) * ks * k * met * (0.6 + 0.4 * alb / max(mx, 1e-3)) * col; }
		if (rim > 0) { float dx = Lv.x, dy = -Lv.y, nrm = sqrt(dx * dx + dy * dy) + 1e-4; float n2 = (n.x * dx + (-n.y) * dy) / nrm;
			acc += alb * h_pow(saturate(n2), 3.0) * (1.0 - n.z) * k * rim * col; } }
	}
	return acc;
}






struct PSOut2 { vec4 scene; vec4 bg; vec4 obj; };
PSOut2 compose_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec2 rd = rowdata(hy);
	vec2 us = vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x);
	vec4 s2 = T(sS2, us, S2_SZ);
	vec3 c = grade(lin(s2.rgb));
	bool floorRow = hy >= 640.0;
	int nl = int(cA.z);
	if (floorRow && nl > 0) {           
		float Zf = D0 * (1.0 - 1.0 / max(rd.y, 0.3)); vec3 acc = vec3(0.0);
		 for (int i = 0; i < nl; ++i) {
			vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
			vec3 v = vec3(LZ(i).x - X, FEET_Y - LZ(i).y + 8.0, 40.0 - Zf); float d = length(v) + 1e-4;
			 if (d < DM) acc += c * saturate(v.y / d) * att_of(d, R, DM) * LZ(i).z * 0.22 * col;
		}
		c += acc;
	}
	c *= h_pow(cB.x, 2.2);
	vec3 bgc = c; vec4 objp = vec4(0.0);
	vec2 h = vec2(hx, hy);
	vec4 fg = T(sFg, h, FG_SZ), ax = T(sAux, h, FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5), a = fg.a;
	float occ = 0; bool own = false;
	if (a > 0.0 && mat != 1.0) {
		vec3 alb = lin(saturate(fg.rgb / max(a, 1e-3)));
		vec3 N = vec3(ax.r * 2.0 - 1.0, ax.g * 2.0 - 1.0, 0); N.z = sqrt(saturate(1.0 - N.x * N.x - N.y * N.y));
		bool emis = ax.b < 0.5 / 255.0;
		if ((mat == 2.0 || mat == 3.0) && ax.b < 0.5 / 255.0 && ax.g < 0.5 / 255.0) a = 1.0 - h_pow(saturate(1.0 - a), 2.2);      
		vec3 o;
		if (mat == 2.0 || mat == 3.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, (mat - 2.0) == cA.w);
		else if (mat == 8.0) o = emis ? alb * 1.25 : shade_fighter(alb, N, (ax.b - 0.5) * 70.0, X, Y, h, mat, a, true);
		else if (mat == 5.0) o = alb;
		else if (mat == 6.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S1, X, Y, 0.5, 3.2, 0.0); }
		else if (mat == 7.0) { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.5, 3.2 * 0.55, 0.0); }
		else { vec3 g = grade(alb); o = g + light_stage(g, N, Z_S3, X, Y, 0.55, 0.0, 0.7); }       
		if (mat >= 4.0 && mat != 5.0 && mat != 8.0) o *= h_pow(cB.x, 2.2);
		c = c * (1.0 - a) + o * a;
		occ = a;
		own = (mat == 2.0 || mat == 3.0 || mat == 5.0 || mat == 8.0) && a > 0.5;
		if (mat != 2.0 && mat != 3.0 && mat != 5.0 && mat != 8.0) objp = vec4(o * a, a);
	}
	PSOut2 r;
	r.scene = vec4(c, (floorRow ? 1.0 - occ : 0.0) + (own ? 2.0 : 0.0));
	r.bg = vec4(bgc, 1.0); r.obj = objp;
	return r;
}
bool is_fighter(float A) { return A >= 1.5; }
float floor_vis(float A) { return A >= 1.5 ? A - 2.0 : A; }



vec4 axis_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float x = vpos.x;
	if (vpos.y < 1.0) {
		vec4 b = vec4(-1.0); int n = 0; float prev = 0;
		 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i;      
			float cv = textureLod(sObj, vec2((x + 0.5) / 2048.0, (y + 0.5) / 1024.0), float(0)).a;
			if (prev > 0.5 && cv <= 0.5 && n < 4) { float e = y - 0.5; if (n == 0) b.x = e; else if (n == 1) b.y = e; else if (n == 2) b.z = e; else b.w = e; ++n; }      
			prev = cv;
		}
		return b;
	}
	float H = 896.0;
	 for (int j = 0; j < 2; ++j)  for (int i = 0; i < 168; ++i) { float y = 560 + j * 168 + i; if (H < 896.0) break;
		vec2 rd = rowdata(y);
		if (T(sRefl, vec2(x + 4.0 * rd.x, y + 4.0 * cA.x), S2_SZ).r > 0.05) H = y; }
	return vec4(H, 0, 0, 1);
}


struct PSOut2b { vec4 a; vec4 b; vec4 c; };


PSOut2b cascada(vec2 vpos, vec2 dir) {
	bool pri = cBlur.w > 0.5 && cBlur.w < 1.5; vec2 P = floor(vpos) + 0.5, sz = pri ? vec2(2048, 1024) : MV_SZ, lim = pri ? vec2(1535.5, 895.5) : cBlur.w > 2.5 ? vec2(383.5, 223.5) : vec2(767.5, 447.5); if (cBlur.w > 0.5 && cBlur.w < 2.5) P *= 2.0;
	int N = int(cBlur.z); vec4 acc = vec4(0.0), acb = vec4(0.0), aco = vec4(0.0); float w = 0;
	 for (int i = -N; i <= N; ++i) { float d = i * cBlur.y, k = exp(-d * d / (2.0 * cBlur.x * cBlur.x)); vec4 uv = vec4(h_clamp(P + dir * d, 0.5, lim) / sz, 0, 0);
		vec4 sv = textureLod(sBlurIn, (uv).xy, float((uv).w)); if (pri) sv.a = is_fighter(sv.a) ? 1.0 : 0.0; acc += sv * k; acb += textureLod(sBlurIn2, (uv).xy, float((uv).w)) * k; aco += textureLod(sBlurIn3, (uv).xy, float((uv).w)) * k; w += k; }
	PSOut2b r; r.a = acc / w; r.b = acb / w; r.c = aco / w; return r; }
PSOut2b cascadah_ps(vec2 vpos) { return cascada(vpos, vec2(1, 0)); }
PSOut2b cascadav_ps(vec2 vpos) { return cascada(vpos, vec2(0, 1)); }

vec3 tonemap_hue(vec3 c) { float m = max(c.r, max(c.g, c.b)); float knee = 0.85, over = max(m - knee, 0.0);
	float m2 = m > knee ? knee + over / (1.0 + over / (1.0 - knee)) : m; return c * (m2 / max(m, 1e-6)); }




vec4 refl_at(float hx, float hy, float y0, int which) {
	float srcy = 2.0 * y0 - hy; if (srcy < 0.0) return vec4(0.0);
	float d = (hy - y0) * 1.25;
	float t = h_clamp((d - cB.z) / cB.w, 0.0, 3.0);
	vec4 uv0 = vec4((hx + 0.5) / 2048.0, (srcy + 0.5) / 1024.0, 0, 0);
	vec4 hu = vec4((hx + 0.5) * 0.5 / MV_SZ.x, (srcy + 0.5) * 0.5 / MV_SZ.y, 0, 0);
	vec4 hq = vec4(min((vec2(hx, srcy) + 0.5) * 0.25, vec2(383.5, 223.5)) / MV_SZ, 0, 0);
	vec4 s0, l1, l2, l3;
	if (which == 1) { l1 = textureLod(sBg1, (hu).xy, float((hu).w)); s0 = l1; l2 = textureLod(sBg2, (hq).xy, float((hq).w)); l3 = textureLod(sBg3, (hq).xy, float((hq).w)); }      
	else if (which == 2) { s0 = textureLod(sObj, (uv0).xy, float((uv0).w)); l1 = textureLod(sObj1, (hu).xy, float((hu).w)); l2 = textureLod(sObj2, (hq).xy, float((hq).w)); l3 = textureLod(sObj3, (hq).xy, float((hq).w)); }
	else { s0 = textureLod(sScene, (uv0).xy, float((uv0).w)); l1 = textureLod(sBl1, (hu).xy, float((hu).w)); l2 = textureLod(sBl2, (hq).xy, float((hq).w)); l3 = textureLod(sBl3, (hq).xy, float((hq).w)); }
	if (which == 0) s0.a = is_fighter(s0.a) ? 1.0 : 0.0;
	vec4 V = t < 1.0 ? h_mix(s0, l1, t) : (t < 2.0 ? h_mix(l1, l2, t - 1.0) : h_mix(l2, l3, t - 2.0));
	vec3 R = V.rgb; float A = which == 1 ? 1.0 : V.a;      
	return vec4(R * exp(-d / cC.x), A);
}


vec4 main_ps(vec2 vpos) {
	vpos = floor(vpos);      
	float hx = vpos.x, hy = vpos.y, X = hx * 1.25, Y = hy * 1.25 - 20.0;
	vec4 sc = textureLod(sScene, vec2((hx + 0.5) / 2048.0, (hy + 0.5) / 1024.0), float(0));
	vec3 c = sc.rgb;
	vec2 rd = rowdata(hy);
	float refl = T(sRefl, vec2(hx + 4.0 * rd.x, hy + 4.0 * cA.x), S2_SZ).r;
	float fv = floor_vis(sc.a);                                        
	if (fv > 0.0) {
		float G = cC.w;
		 if (cB.y * refl > 0.0) {      
		float H = textureLod(sAxis, vec2((hx + 0.5) / 2048.0, 0.75), float(0)).r;
		
		vec3 R = vec3(0.0);
		if (hy > H) R = refl_at(hx, hy, H, 1).rgb;
		
		
		
		vec3 Po = vec3(0.0); float Ao = 0;
		 for (int q = -3; q <= 3; ++q) {
			float wq = exp(-q * q / 4.5) / 3.6942;
			vec4 bs = textureLod(sAxis, vec2((h_clamp(hx + q * 8.0, 0.0, 1535.0) + 0.5) / 2048.0, 0.25), float(0));
			float b = -1.0;
			if (bs.x >= 0 && bs.x < hy) b = max(b, bs.x);
			if (bs.y >= 0 && bs.y < hy) b = max(b, bs.y);
			if (bs.z >= 0 && bs.z < hy) b = max(b, bs.z);
			if (bs.w >= 0 && bs.w < hy) b = max(b, bs.w);
			if (b >= 0) { vec4 o = refl_at(hx, hy, b, 2); Po += o.rgb * wq; Ao += saturate(o.a) * exp(-(hy - b) * 1.25 / cC.x) * wq; }
		}
		R = R * (1.0 - saturate(Ao)) + Po;      
		
		
		
		float ax = G, best = 1e9;
		 for (int k = 0; k < 2; ++k) { vec4 bx = k == 0 ? cBox0 : cBox1;
			if (bx.z > bx.x && bx.w > 0 && hx >= bx.x - 96 && hx < bx.z + 96) { float dc = abs(hx - 0.5 * (bx.x + bx.z)); if (dc < best) { best = dc; ax = bx.w; } } }
		if (ax > 0 && hy > ax) { vec4 r = refl_at(hx, hy, ax, 0); R = h_mix(R, r.rgb, saturate(r.a)); }
		c += R * cB.y * refl * fv; }
		
		float ytop = 780.0, prof = saturate((Y - ytop) / 25.0) * exp(-max(Y - ytop, 0.0) / 210.0); float acc = 0;
		int nlp = int(cC.z);
		 for (int l = 0; l < 8; ++l) { float xl = uC[30 + int(l)].x - X;  if (l < nlp && abs(xl) < 30.0) acc += uC[30 + int(l)].z * exp(-sq(xl / 9.0)); }
		c += prof * acc * LAMP_COL * 0.35 * refl * fv;
		
		
		
		int nl = int(cA.z); vec3 st = vec3(0.0), dfl = vec3(0.0);
		float Gy = (G > 0 ? G : 820.0) * 1.25 - 20.0;
		 for (int i = 0; i < nl; ++i) { vec3 col; float R2, DM; light_par(i, LZ(i), col, R2, DM);
			float e = LZ(i).z / 13.0, ym = 2.0 * Gy - LZ(i).y, h = max(Gy - LZ(i).y, 0.0);
			st += col * e * exp(-sq((X - LZ(i).x) / 85.0) * 0.5 - sq((Y - ym) / 150.0) * 0.5);
			float sx = 150.0 + 0.35 * h, yc = Gy + 25.0, sy = Y < yc ? 90.0 + 0.4 * h : 80.0;      
			dfl += col * e * exp(-sq((X - LZ(i).x) / sx) * 0.5 - sq((Y - yc) / sy) * 0.5); }
		float fm = 1.0;
		c += fm * (st * 1.1 + dfl * 0.45) * refl * fv;      
	}
	
	int nlp2 = int(cC.z);
	 for (int l = 0; l < 8; ++l) {
		vec2 pl = vec2(X, Y) - uC[30 + int(l)].xy; float d2 = h_dot(pl, pl);  if (l < nlp2 && d2 < 25000.0)
		c += LAMP_COL * uC[30 + int(l)].z * (0.10 * exp(-d2 / (2.0 * 14.0 * 14.0)) + 0.04 * exp(-d2 / (2.0 * 45.0 * 45.0)));
	}
	
	int nl2 = int(cA.z); vec3 gl = vec3(0.0);
	 for (int i = 0; i < nl2; ++i) { vec3 col; float R, DM; light_par(i, LZ(i), col, R, DM);
		float d2 = sq(X - LZ(i).x) + sq(Y - LZ(i).y); float e = LZ(i).z / 13.0;
		 if (d2 < 150000.0) gl += col * e * (0.30 * exp(-d2 / (2.0 * 30.0 * 30.0)) + 0.16 * exp(-d2 / (2.0 * 80.0 * 80.0))); }
	vec4 fg = T(sFg, vec2(hx, hy), FG_SZ), ax = T(sAux, vec2(hx, hy), FG_SZ);
	float mat = floor(ax.a * 255.0 + 0.5);
	float selfk = (mat == 8.0 && ax.b >= 0.5 / 255.0) ? 1.0 - 0.85 * fg.a : 1.0;      
	c += gl * 0.6 * selfk;
	vec3 o = srgb(tonemap_hue(c));
	{      
		vec2 hh = floor(vpos);
		vec2 g = vec2(0.0);  if (!((mat == 2.0 || mat == 3.0) && fg.a > 0.0) && mat != 5.0) g = gradf(hh);  if (h_dot(g, g) > 1e-4) {      
			float S = (fcov(hh + vec2(2.5, 0)) + fcov(hh - vec2(2.5, 0)) + fcov(hh + vec2(0, 2.5)) + fcov(hh - vec2(0, 2.5))
				+ fcov(hh + vec2(1.8, 1.8)) + fcov(hh - vec2(1.8, 1.8)) + fcov(hh + vec2(1.8, -1.8)) + fcov(hh - vec2(1.8, -1.8))) / 8.0;
			if (S > 0.5 && h_dot(g, g) > 1e-4) { vec2 n = -normalize(g); float a2 = saturate(0.5 + (S - 0.5) / 0.12 / 0.9);
				vec4 f2 = T(sFg, hh - n * 3.0, FG_SZ); o = h_mix(o, f2.rgb / max(f2.a, 1e-3), a2 * f2.a); }
		}
	}
	if (mat == 1.0 && fg.a > 0.0) o = o * (1.0 - fg.a) + fg.rgb;      
	if (cC.y == 1.0) o = vec3(mat / 8.0, fv, refl);
	return vec4(o, 1.0);
}




void main() {
    vec2 _vpos = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));
    FragColor0 = main_ps(_vpos);
}

)SFGLSL";

static const char* const kSfGlsl_fx_fx_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sLit;
uniform sampler2D sAcc0;
uniform sampler2D sAcc1;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform vec4 uC[96];
#define cPar uC[0]
#define cMap uC[1]
in vec4 vA;
in vec4 vB;
in vec4 vC;
layout(location = 0) out vec4 FragColor0;










   
   
   
   
   
      
      
    

const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel) { return textureLod(s, ((texel + 0.5) / FG_SZ), float(0)); }

vec3 satura(vec3 e) { float m = max(e.r, max(e.g, e.b)); return e * ((1.0 - exp(-m)) / max(m, 1e-6)); }




vec4 fx_ps(vec2 vpos, vec4 a, vec4 b, vec4 c) {
	vec2 p = floor(vpos) + 0.5, p1 = a.xy, p0 = a.zw, d = p1 - p0; float r = max(b.x, 0.6), L2 = h_dot(d, d);
	float t = L2 > 1e-6 ? saturate(h_dot(p - p0, d) / L2) : 1.0; vec2 q = p - (p0 + t * d); float d2 = h_dot(q, q), core, halo;
	if (b.z > 0.5) { core = exp(-d2 / (r * r)); halo = exp(-d2 / (r * r * 13.0)); }      
	else { float rr = r * (0.45 + 0.55 * t); core = exp(-d2 / (rr * rr)) * (0.22 + 0.78 * t); vec2 qh = p - p1; halo = exp(-h_dot(qh, qh) / (r * r * 11.0)); }      
	return vec4(b.y * (core + halo * b.w) * c.rgb, min(b.y * max(c.r, max(c.g, c.b)), 2.5) * (1.1 * core + 0.65 * b.w * halo));
}
vec4 fxb_ps(vec2 vpos, vec4 a, vec4 b, vec4 c) {
	vec2 p = floor(vpos) + 0.5, p1 = a.xy, p0 = a.zw, d = p1 - p0; float r = max(b.x, 0.6), L2 = h_dot(d, d);
	float t = L2 > 1e-6 ? saturate(h_dot(p - p0, d) / L2) : 1.0; vec2 q = p - (p0 + t * d); float d2 = h_dot(q, q), cen;
	if (b.z > 0.5) cen = exp(-d2 / (r * r * 0.22)); else { float rr = r * (0.45 + 0.55 * t); cen = exp(-d2 / (rr * rr * 0.16)) * (0.15 + 0.85 * t); }
	return vec4(0, 0, 0, b.y * 0.55 * c.w * cen);
}


vec2 piso(vec2 h) {
	if (cPar.y > 1.5) {      
		float rowf = (h.y + 0.5) / 4.0 - 0.5; float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
		float x = h_mix(textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)).x, textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0)).x, t);
		vec2 uv = vec2(h.x + 4.0 * x, h.y + 4.0 * cMap.z);
		if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cMap.x || uv.y >= cMap.y) return vec2(0.0);
		return vec2(textureLod(sMap, ((uv + 0.5) / cMap.xy), float(0)).r, 0.0); }
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec2(0.0);
	float u = h.x + 4.0 * ri.x; if (cMap.z > 0.0 && u >= cMap.z) u -= cMap.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cMap.x || v < 0.0 || v >= cMap.y) return vec2(0.0);
	vec3 mk = textureLod(sMap, vec2((u + 0.5) / cMap.x, (v + 0.5) / cMap.y), float(0)).rgb;
	return vec2(mk.r * mk.b, mk.g);
}

vec4 comp_ps(vec2 vpos) {
	vec2 h = floor(vpos);
	vec3 o = lin(T(sLit, h).rgb);
	int nd = int(cPar.w);      
	 for (int k = 0; k < 4; ++k) { vec4 dp = uC[2 + int(k)]; vec2 q = h + 0.5 - dp.xy; if (k < nd) o *= 1.0 - dp.z * exp(-h_dot(q, q) * dp.w); }
	vec4 a0 = T(sAcc0, h), a1 = T(sAcc1, h);
	if (cPar.y > 0.5 && h.y >= cPar.x) {      
		vec2 mk = piso(h);
		if (mk.x > 0.0005) {
			const float W[5] = float[5]( 0.1592, 0.1470, 0.1156, 0.0775, 0.0443 );      
			vec3 rf = a1.rgb * W[0];
			 for (int j = 1; j < 5; ++j) rf += (T(sAcc1, h + vec2(0, 2.0 * j)).rgb + T(sAcc1, h - vec2(0, 2.0 * j)).rgb) * W[j];
			rf *= 1.0 / 0.928;
			o += (1.0 - saturate(o)) * satura(rf * (cPar.z * mk.x * (0.6 + 0.4 * mk.y))); } }
	o = saturate(o) * exp(-a0.a);      
	o += (1.0 - o) * satura(a0.rgb);
	o += (1.0 - o) * (1.0 - exp(-a1.a));
	return vec4(srgb(o), 1.0);
}


void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = fx_ps(_vpos, vA, vB, vC);
}

)SFGLSL";

static const char* const kSfGlsl_fx_fxb_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sLit;
uniform sampler2D sAcc0;
uniform sampler2D sAcc1;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform vec4 uC[96];
#define cPar uC[0]
#define cMap uC[1]
in vec4 vA;
in vec4 vB;
in vec4 vC;
layout(location = 0) out vec4 FragColor0;










   
   
   
   
   
      
      
    

const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel) { return textureLod(s, ((texel + 0.5) / FG_SZ), float(0)); }

vec3 satura(vec3 e) { float m = max(e.r, max(e.g, e.b)); return e * ((1.0 - exp(-m)) / max(m, 1e-6)); }




vec4 fx_ps(vec2 vpos, vec4 a, vec4 b, vec4 c) {
	vec2 p = floor(vpos) + 0.5, p1 = a.xy, p0 = a.zw, d = p1 - p0; float r = max(b.x, 0.6), L2 = h_dot(d, d);
	float t = L2 > 1e-6 ? saturate(h_dot(p - p0, d) / L2) : 1.0; vec2 q = p - (p0 + t * d); float d2 = h_dot(q, q), core, halo;
	if (b.z > 0.5) { core = exp(-d2 / (r * r)); halo = exp(-d2 / (r * r * 13.0)); }      
	else { float rr = r * (0.45 + 0.55 * t); core = exp(-d2 / (rr * rr)) * (0.22 + 0.78 * t); vec2 qh = p - p1; halo = exp(-h_dot(qh, qh) / (r * r * 11.0)); }      
	return vec4(b.y * (core + halo * b.w) * c.rgb, min(b.y * max(c.r, max(c.g, c.b)), 2.5) * (1.1 * core + 0.65 * b.w * halo));
}
vec4 fxb_ps(vec2 vpos, vec4 a, vec4 b, vec4 c) {
	vec2 p = floor(vpos) + 0.5, p1 = a.xy, p0 = a.zw, d = p1 - p0; float r = max(b.x, 0.6), L2 = h_dot(d, d);
	float t = L2 > 1e-6 ? saturate(h_dot(p - p0, d) / L2) : 1.0; vec2 q = p - (p0 + t * d); float d2 = h_dot(q, q), cen;
	if (b.z > 0.5) cen = exp(-d2 / (r * r * 0.22)); else { float rr = r * (0.45 + 0.55 * t); cen = exp(-d2 / (rr * rr * 0.16)) * (0.15 + 0.85 * t); }
	return vec4(0, 0, 0, b.y * 0.55 * c.w * cen);
}


vec2 piso(vec2 h) {
	if (cPar.y > 1.5) {      
		float rowf = (h.y + 0.5) / 4.0 - 0.5; float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
		float x = h_mix(textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)).x, textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0)).x, t);
		vec2 uv = vec2(h.x + 4.0 * x, h.y + 4.0 * cMap.z);
		if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cMap.x || uv.y >= cMap.y) return vec2(0.0);
		return vec2(textureLod(sMap, ((uv + 0.5) / cMap.xy), float(0)).r, 0.0); }
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec2(0.0);
	float u = h.x + 4.0 * ri.x; if (cMap.z > 0.0 && u >= cMap.z) u -= cMap.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cMap.x || v < 0.0 || v >= cMap.y) return vec2(0.0);
	vec3 mk = textureLod(sMap, vec2((u + 0.5) / cMap.x, (v + 0.5) / cMap.y), float(0)).rgb;
	return vec2(mk.r * mk.b, mk.g);
}

vec4 comp_ps(vec2 vpos) {
	vec2 h = floor(vpos);
	vec3 o = lin(T(sLit, h).rgb);
	int nd = int(cPar.w);      
	 for (int k = 0; k < 4; ++k) { vec4 dp = uC[2 + int(k)]; vec2 q = h + 0.5 - dp.xy; if (k < nd) o *= 1.0 - dp.z * exp(-h_dot(q, q) * dp.w); }
	vec4 a0 = T(sAcc0, h), a1 = T(sAcc1, h);
	if (cPar.y > 0.5 && h.y >= cPar.x) {      
		vec2 mk = piso(h);
		if (mk.x > 0.0005) {
			const float W[5] = float[5]( 0.1592, 0.1470, 0.1156, 0.0775, 0.0443 );      
			vec3 rf = a1.rgb * W[0];
			 for (int j = 1; j < 5; ++j) rf += (T(sAcc1, h + vec2(0, 2.0 * j)).rgb + T(sAcc1, h - vec2(0, 2.0 * j)).rgb) * W[j];
			rf *= 1.0 / 0.928;
			o += (1.0 - saturate(o)) * satura(rf * (cPar.z * mk.x * (0.6 + 0.4 * mk.y))); } }
	o = saturate(o) * exp(-a0.a);      
	o += (1.0 - o) * satura(a0.rgb);
	o += (1.0 - o) * (1.0 - exp(-a1.a));
	return vec4(srgb(o), 1.0);
}


void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = fxb_ps(_vpos, vA, vB, vC);
}

)SFGLSL";

static const char* const kSfGlsl_fx_comp_ps = R"SFGLSL(
#version 330 core

float saturate(float x) { return clamp(x, 0.0, 1.0); }
vec2  saturate(vec2  x) { return clamp(x, 0.0, 1.0); }
vec3  saturate(vec3  x) { return clamp(x, 0.0, 1.0); }
vec4  saturate(vec4  x) { return clamp(x, 0.0, 1.0); }
float fmod(float x, float y) { return x - y * trunc(x / y); }
vec2  fmod(vec2  x, vec2  y) { return x - y * trunc(x / y); }
float h_dot(vec2 a, vec2 b) { return dot(a, b); }
float h_dot(vec3 a, vec3 b) { return dot(a, b); }
float h_dot(vec4 a, vec4 b) { return dot(a, b); }
float h_dot(vec2 a, float b) { return dot(a, vec2(b)); }
float h_dot(vec3 a, float b) { return dot(a, vec3(b)); }
float h_dot(vec4 a, float b) { return dot(a, vec4(b)); }
float h_step(float e, float x) { return step(e, x); }
vec2  h_step(vec2  e, vec2  x) { return step(e, x); }
vec3  h_step(vec3  e, vec3  x) { return step(e, x); }
vec4  h_step(vec4  e, vec4  x) { return step(e, x); }
vec4  h_step(vec4  e, float x) { return step(e, vec4(x)); }
vec3  h_step(vec3  e, float x) { return step(e, vec3(x)); }
vec2  h_step(vec2  e, float x) { return step(e, vec2(x)); }
float h_clamp(float x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, float b) { return clamp(x, a, b); }
vec3  h_clamp(vec3  x, float a, float b) { return clamp(x, a, b); }
vec4  h_clamp(vec4  x, float a, float b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, vec2  a, vec2  b) { return clamp(x, a, b); }
vec2  h_clamp(vec2  x, float a, vec2  b) { return clamp(x, vec2(a), b); }
vec2  h_clamp(vec2  x, vec2  a, float b) { return clamp(x, a, vec2(b)); }
vec3  h_clamp(vec3  x, float a, vec3  b) { return clamp(x, vec3(a), b); }
float h_mix(float a, float b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, float t) { return mix(a, b, t); }
vec2  h_mix(vec2  a, vec2  b, vec2  t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, float t) { return mix(a, b, t); }
vec3  h_mix(vec3  a, vec3  b, vec3  t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, float t) { return mix(a, b, t); }
vec4  h_mix(vec4  a, vec4  b, vec4  t) { return mix(a, b, t); }
vec3  h_mix(float a, vec3  b, float t) { return mix(vec3(a), b, t); }
vec3  h_mix(vec3  a, float b, float t) { return mix(a, vec3(b), t); }
vec2  h_mix(float a, vec2  b, float t) { return mix(vec2(a), b, t); }
vec2  h_mix(vec2  a, float b, float t) { return mix(a, vec2(b), t); }
float h_pow(float a, float b) { return pow(a, b); }
vec2  h_pow(vec2  a, vec2  b) { return pow(a, b); }
vec3  h_pow(vec3  a, vec3  b) { return pow(a, b); }
vec3  h_pow(vec3  a, float b) { return pow(a, vec3(b)); }
vec4  h_pow(vec4  a, float b) { return pow(a, vec4(b)); }

uniform sampler2D sLit;
uniform sampler2D sAcc0;
uniform sampler2D sAcc1;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform vec4 uC[96];
#define cPar uC[0]
#define cMap uC[1]
layout(location = 0) out vec4 FragColor0;










   
   
   
   
   
      
      
    

const vec2 FG_SZ = vec2(2048, 1024);
vec3 lin(vec3 c) { return mix(h_pow(abs((c + 0.055) / 1.055), vec3(2.4)), c / 12.92, lessThanEqual(c, vec3(0.04045))); }
vec3 srgb(vec3 c) { c = max(c, vec3(0.0)); return mix(1.055 * h_pow(c, vec3(1.0 / 2.4)) - 0.055, c * 12.92, lessThanEqual(c, vec3(0.0031308))); }
vec4 T(sampler2D s, vec2 texel) { return textureLod(s, ((texel + 0.5) / FG_SZ), float(0)); }

vec3 satura(vec3 e) { float m = max(e.r, max(e.g, e.b)); return e * ((1.0 - exp(-m)) / max(m, 1e-6)); }




vec4 fx_ps(vec2 vpos, vec4 a, vec4 b, vec4 c) {
	vec2 p = floor(vpos) + 0.5, p1 = a.xy, p0 = a.zw, d = p1 - p0; float r = max(b.x, 0.6), L2 = h_dot(d, d);
	float t = L2 > 1e-6 ? saturate(h_dot(p - p0, d) / L2) : 1.0; vec2 q = p - (p0 + t * d); float d2 = h_dot(q, q), core, halo;
	if (b.z > 0.5) { core = exp(-d2 / (r * r)); halo = exp(-d2 / (r * r * 13.0)); }      
	else { float rr = r * (0.45 + 0.55 * t); core = exp(-d2 / (rr * rr)) * (0.22 + 0.78 * t); vec2 qh = p - p1; halo = exp(-h_dot(qh, qh) / (r * r * 11.0)); }      
	return vec4(b.y * (core + halo * b.w) * c.rgb, min(b.y * max(c.r, max(c.g, c.b)), 2.5) * (1.1 * core + 0.65 * b.w * halo));
}
vec4 fxb_ps(vec2 vpos, vec4 a, vec4 b, vec4 c) {
	vec2 p = floor(vpos) + 0.5, p1 = a.xy, p0 = a.zw, d = p1 - p0; float r = max(b.x, 0.6), L2 = h_dot(d, d);
	float t = L2 > 1e-6 ? saturate(h_dot(p - p0, d) / L2) : 1.0; vec2 q = p - (p0 + t * d); float d2 = h_dot(q, q), cen;
	if (b.z > 0.5) cen = exp(-d2 / (r * r * 0.22)); else { float rr = r * (0.45 + 0.55 * t); cen = exp(-d2 / (rr * rr * 0.16)) * (0.15 + 0.85 * t); }
	return vec4(0, 0, 0, b.y * 0.55 * c.w * cen);
}


vec2 piso(vec2 h) {
	if (cPar.y > 1.5) {      
		float rowf = (h.y + 0.5) / 4.0 - 0.5; float r0 = h_clamp(floor(rowf), 0, 223), r1 = min(r0 + 1, 223), t = saturate(rowf - r0);
		float x = h_mix(textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), float(0)).x, textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), float(0)).x, t);
		vec2 uv = vec2(h.x + 4.0 * x, h.y + 4.0 * cMap.z);
		if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cMap.x || uv.y >= cMap.y) return vec2(0.0);
		return vec2(textureLod(sMap, ((uv + 0.5) / cMap.xy), float(0)).r, 0.0); }
	float r = floor(h.y / 4.0); vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), float(0));
	if (ri.z < 0.5) return vec2(0.0);
	float u = h.x + 4.0 * ri.x; if (cMap.z > 0.0 && u >= cMap.z) u -= cMap.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cMap.x || v < 0.0 || v >= cMap.y) return vec2(0.0);
	vec3 mk = textureLod(sMap, vec2((u + 0.5) / cMap.x, (v + 0.5) / cMap.y), float(0)).rgb;
	return vec2(mk.r * mk.b, mk.g);
}

vec4 comp_ps(vec2 vpos) {
	vec2 h = floor(vpos);
	vec3 o = lin(T(sLit, h).rgb);
	int nd = int(cPar.w);      
	 for (int k = 0; k < 4; ++k) { vec4 dp = uC[2 + int(k)]; vec2 q = h + 0.5 - dp.xy; if (k < nd) o *= 1.0 - dp.z * exp(-h_dot(q, q) * dp.w); }
	vec4 a0 = T(sAcc0, h), a1 = T(sAcc1, h);
	if (cPar.y > 0.5 && h.y >= cPar.x) {      
		vec2 mk = piso(h);
		if (mk.x > 0.0005) {
			const float W[5] = float[5]( 0.1592, 0.1470, 0.1156, 0.0775, 0.0443 );      
			vec3 rf = a1.rgb * W[0];
			 for (int j = 1; j < 5; ++j) rf += (T(sAcc1, h + vec2(0, 2.0 * j)).rgb + T(sAcc1, h - vec2(0, 2.0 * j)).rgb) * W[j];
			rf *= 1.0 / 0.928;
			o += (1.0 - saturate(o)) * satura(rf * (cPar.z * mk.x * (0.6 + 0.4 * mk.y))); } }
	o = saturate(o) * exp(-a0.a);      
	o += (1.0 - o) * satura(a0.rgb);
	o += (1.0 - o) * (1.0 - exp(-a1.a));
	return vec4(srgb(o), 1.0);
}


void main() {
    vec2 _vpos = floor(gl_FragCoord.xy);
    FragColor0 = comp_ps(_vpos);
}

)SFGLSL";

