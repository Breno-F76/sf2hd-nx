// SF2HD v31 STAGE 3D: el sol de un escenario en 3D (bloque "sol" de escena.json). Lo incluye sf2hd_stage3d_gpu.h. Generico y SIN ESTADO: todo sale del
// cuadro (camara, brillo de la escena) y de la malla. Solo con la luz encendida (alta o media); sin ella queda el disco pintado del cielo.
//  1) SfSunGlints: destellos en el metal, sumados sobre los opacos (los grupos con "sol"), con la normal y el brillo que ya trae cada vertice.
//  2) SfSunScene:  la escena a 1/4 (512x224: 64 columnas de mas a cada lado): rgb = destellos, alfa = cuanto cielo se ve. De ahi salen, sin memoria de otros
//     cuadros, cuanto sol asoma (1x1), los rayos que rozan lo que lo tapa y el resplandor de los destellos.
//  3) SfStage3dSunOver: resplandor, rayos, estria y destellos de lente encima del cuadro ya iluminado (mezcla de pantalla: no quema) y debajo del marcador.
#pragma once
static const char* const sfSunHlsl =
"float4 par : register(c0); float4 ojo : register(c1); float4 luz : register(c20); float4 tono : register(c21); sampler2D tex : register(s0); sampler2D mapa : register(s1);\n"      // par = brillo de la escena, fuerza en el grupo; luz = donde esta el sol
"void placa(float4 t, float4 n, float4 c, out float3 N, out float lum) { N = n.xyz * 2.0 - 1.0039216; float len = dot(N, N); clip(len - 0.1); N /= sqrt(len); lum = dot(tex2D(tex, t.xy).rgb * c.rgb, float3(0.30, 0.59, 0.11)); }\n"
// El metal. El sol esta detras y bajo: solo rebota hacia la camara donde la chapa se pone de canto y mira hacia arriba, o sea en el borde de arriba de cada pieza.
// A lo largo (X) el brillo es ancho y su centro es el punto donde un tubo tendido reflejaria el sol: queda del lado del sol y resbala con la camara. La curva del casco
// en X no cuenta: con ella salian manchas sueltas en los costados. Lo mas oscuro que su alrededor (ranuras, remaches, juntas, letras) no brilla.
"float4 brillo_ps(float4 t : TEXCOORD0, float4 n : TEXCOORD1, float3 w : TEXCOORD2, float4 c : TEXCOORD3) : COLOR {\n"
"  float3 N; float lum; placa(t, n, c, N, lum); float cerca = dot(tex2Dbias(tex, float4(t.xy, 0, 4)).rgb * c.rgb, float3(0.30, 0.59, 0.11)); float nv = saturate(dot(N, normalize(ojo.xyz - w)));\n"
"  float de = length(ojo.yz - w.yz), ds = length(luz.yz - w.yz), q = (w.x - lerp(ojo.x, luz.x, de / (de + ds))) / 170.0, k = (nv - 0.10) / 0.20;\n"
"  float s = (exp(-k * k) + 0.10 * exp(-nv * nv * 3.3)) * saturate(N.z * 1.6 - 0.1) * saturate(1.2 - 2.0 * N.x * N.x) / (1.0 + q * q) * smoothstep(0.55, 0.95, lum / max(cerca, 0.02)) * n.w * n.w * (0.25 + 1.5 * lum);\n"
"  return float4(tono.rgb * (1.0 - exp(-s * par.y)) * par.x, 0); }\n"
// El suelo ("sol_espejo"): el reflejo del sol, redondo.
"float4 espejo_ps(float4 t : TEXCOORD0, float4 n : TEXCOORD1, float3 w : TEXCOORD2, float4 c : TEXCOORD3) : COLOR {\n"
"  float3 N; float lum; placa(t, n, c, N, lum); float g = n.w; float3 L = normalize(luz.xyz - w); float s = pow(saturate(dot(N, normalize(normalize(ojo.xyz - w) + L))), lerp(16.0, 200.0, g * g) * tono.w) * g * g * (0.25 + 1.5 * lum) * saturate(dot(N, L) * 4.0 + 0.4);\n"
"  return float4(tono.rgb * (1.0 - exp(-s * par.y)) * par.x, 0); }\n"
"float4 tapa_ps(float4 t : TEXCOORD0, float4 n : TEXCOORD1, float3 w : TEXCOORD2, float4 c : TEXCOORD3) : COLOR { return float4(0, 0, 0, tex2D(tex, t.xy).a * c.a * par.z + par.w); }\n"
"float4 sol : register(c2); float4 tam : register(c3);\n"      // sol = columna, fila, radio (filas); tam = de columna y fila a la textura a 1/4
"float2 uvq(float2 cr) { return float2(cr.x + 64.0, cr.y) * tam.xy; }\n"
"float4 asoma_ps(float2 v : VPOS) : COLOR { float a = 0, s = 0; [loop] for (int j = 0; j < 9; ++j) [loop] for (int i = 0; i < 9; ++i) { float2 q = (float2(i, j) - 4.0) / 4.0 * 1.7; float k = exp(-dot(q, q) * 1.1);\n"
"  float2 cr = sol.xy + q * sol.z * float2(9.0 / 7.0, 1); a += k * tex2Dlod(tex, float4(uvq(clamp(cr, float2(-63, 1), float2(447, 223))), 0, 0)).a; s += k; } return a / s; }\n"
"float4 rayos_ps(float2 v : VPOS) : COLOR { float2 cr = (v + 0.5) * tam.zw - float2(64, 0), d = (sol.xy - cr); float4 a = 0; float s = 0; [loop] for (int i = 0; i < 24; ++i) { float f = i / 24.0, k = 1.0 - 0.75 * f; float2 p = cr + d * f;\n"
"  a += k * tex2Dlod(tex, float4(uvq(clamp(p, float2(-63, 1), float2(447, 223))), 0, 0)).a; s += k; } return a / s; }\n"
"float4 borra_ps(float2 v : VPOS) : COLOR { float2 p = (v + 0.5) * tam.xy; float4 a = 0; float s = 0; [loop] for (int i = -6; i <= 6; ++i) { float k = exp(-i * i / 13.0); a += k * tex2Dlod(tex, float4(clamp(p + i * sol.xy, 0.0, tam.zw), 0, 0)); s += k; } return a / s; }\n"
// ---- encima del cuadro iluminado ----
"sampler2D aux : register(s0); sampler2D luces : register(s1); sampler2D haces : register(s2); sampler2D ver : register(s3); sampler2D silueta : register(s4); float4 si : register(c9);\n"
"float4 f1 : register(c4); float4 f2 : register(c5); float4 f3 : register(c6); float4 cs : register(c7);\n"      // f1 = halo, ambiente, rayos, estria; f2 = estrella, lente, resplandor de los destellos, sobre los luchadores; f3 = brillo, lo que queda con el sol tapado
"float hexa(float2 q) { q = abs(q); return max(q.x * 0.8660254 + q.y * 0.5, q.y); }\n"
"float3 disco(float2 p, float2 s, float2 c, float t, float r, float forma, float f, float3 col) { float2 q = p - (s + (c - s) * t); float d = forma > 0.5 && forma < 1.5 ? hexa(q) : length(q);\n"
"  return (forma > 1.5 ? exp(-(d - r) * (d - r) / (r * r * 0.006)) : saturate((r - d) / (r * 0.16)) * (0.55 + 0.45 * saturate(d / r))) * f * col; }\n"
"float4 sobre_ps(float2 v : VPOS) : COLOR {\n"
"  float4 q = tex2Dlod(aux, float4((v + 0.5) / float2(2048, 1024), 0, 0)); float m = floor(q.a * 255.0 + 0.5); clip(abs(m - 1.0) > 0.5 || q.r < 0.25 ? 1 : -1); float luch = m > 1.5 ? 1.0 : si.x * tex2Dlod(silueta, float4((v + 0.5) / float2(2048, 1024), 0, 0)).a;\n"
"  float2 cr = (v + 0.5) * 0.25, asp = float2(7.0 / 9.0, 1), p = cr * asp, s = sol.xy * asp, d = p - s; float r = length(d), R = sol.z, vis = tex2Dlod(ver, float4(0.5, 0.5, 0, 0)).r;\n"
"  float2 fuera = max(max(float2(0, 34) - sol.xy, sol.xy - float2(384, 224)), 0) * asp; float lejos = length(fuera), viv = lerp(max(vis, f3.y), 0.75, saturate(lejos / 24.0)) * exp(-lejos / 90.0);\n"
"  float haz = tex2Dlod(haces, float4((cr + float2(64, 0)) * tam.xy, 0, 0)).r;\n"
"  float3 o = cs.rgb * (exp(-r * r / (R * R * 5.0)) * 0.95 + 0.42 / (1.0 + r * r / (R * R * 14.0))) * f1.x * viv;\n"      // resplandor: nucleo que se come los bordes y corona
"  o += float3(1.0, 0.86, 0.62) * exp(-r * r / (R * R * 1.9)) * f1.x * vis * 0.9;\n"
"  o += cs.rgb * float3(1.0, 0.9, 0.75) * exp(-r / 95.0) * f1.y * viv;\n"      // aire tibio
"  o += cs.rgb * haz * haz * exp(-r / 62.0) * f1.z * viv * saturate(r / (R * 2.0));\n"      // rayos: lo que no tapa la escena entre el punto y el sol
"  o += float3(1.0, 0.62, 0.36) * (exp(-d.y * d.y / 3.4) + 0.35 * exp(-d.y * d.y / 30.0)) * exp(-abs(d.x) / 85.0) * f1.w * viv;\n"
"  float st = 0; [unroll] for (int k = 0; k < 3; ++k) { float a = k * 1.0471976 + 0.12; float2 e = float2(cos(a), sin(a)); float t = dot(d, e), w = dot(d, float2(-e.y, e.x)); st += exp(-abs(t) / (R * 3.2)) * exp(-w * w / (0.35 + 0.0012 * t * t)); }\n"
"  o += float3(1.0, 0.82, 0.58) * st * f2.x * vis;\n"
"  float2 c = float2(192, 126) * asp; float3 g = 0;\n"
"  g += disco(p, s, c, 0.42, 6.0, 1, 0.55, float3(1.00, 0.62, 0.30)) + disco(p, s, c, 0.62, 13.0, 0, 0.26, float3(0.95, 0.45, 0.25)) + disco(p, s, c, 0.86, 4.0, 1, 0.65, float3(1.00, 0.78, 0.45)) + disco(p, s, c, 1.18, 9.5, 1, 0.36, float3(0.75, 0.50, 0.70));\n"
"  g += disco(p, s, c, 1.36, 21.0, 2, 0.26, float3(1.00, 0.60, 0.35)) + disco(p, s, c, 1.55, 3.0, 0, 0.75, float3(1.00, 0.85, 0.55)) + disco(p, s, c, 1.78, 16.0, 1, 0.22, float3(0.60, 0.45, 0.75)) + disco(p, s, c, 2.05, 7.0, 0, 0.38, float3(1.00, 0.55, 0.30));\n"
"  o += g * f2.y * viv * saturate(1.0 - lejos / 24.0) * (1.0 - 0.45 * luch);\n"      // los reflejos de lente se van con el sol: fuera de cuadro solo manchaban lo oscuro
"  o = o * lerp(1.0, f2.w, luch) + tex2Dlod(luces, float4((cr + float2(64, 0)) * tam.xy, 0, 0)).rgb * f2.z * (1.0 - luch);\n"
"  return float4((1.0 - exp(-o)) * f3.x, 1); }\n"
// ---- estilo "alba": sol bajo detras de hojas y ramas, con haces anchos que bajan hasta el piso. Las cuentas y los colores son los del amanecer de Blanka en 2D (luz.hlsl, amanecer());
// alli lo que tapa salia de una tabla horneada y aqui de la escena de este cuadro. luces = la escena a 1/4 (alfa = lo lejano, donde se ven los haces); haces = abanico: x = angulo; r = cielo libre, g = lo mismo cerca del sol
"float4 abanico_ps(float2 v : VPOS) : COLOR { float a = 0, b = 0, sa = 0, sb = 0; [loop] for (int j = -2; j <= 2; ++j) { float an = ((v.x + 0.5 + j * 1.1) / 256.0 - 0.5) * 6.2831853; float2 u = float2(sin(an) / 4.0, cos(an) / 5.142857); float w = exp(-j * j * 0.3);\n"
"  [loop] for (int i = 0; i < 16; ++i) { float r = 14.0 + i * 12.0, k = tex2Dlod(tex, float4(uvq(clamp(sol.xy + u * r, float2(-63, 1), float2(447, 223))), 0, 0)).a * w; if (i < 5) { b += k; sb += w; } if (i > 1) { a += k; sa += w; } } } return float4(a / sa, b / sb, 0, 1); }\n"
"float4 alba_ps(float2 v : VPOS) : COLOR {\n"
"  float4 q = tex2Dlod(aux, float4((v + 0.5) / float2(2048, 1024), 0, 0)); float m = floor(q.a * 255.0 + 0.5); clip(abs(m - 1.0) > 0.5 || q.r < 0.25 ? 1 : -1); float luch = m > 1.5 ? 1.0 : 0.0;\n"
"  float2 cr = (v + 0.5) * 0.25, D = (cr - sol.xy) * float2(4.0, 5.142857); float r = length(D) + 0.001; float2 u = D / r; float fuera = 4.0 * length(max(max(-sol.xy, sol.xy - float2(384, 224)), 0)), an = atan2(u.x, u.y);\n"
"  float vis = tex2Dlod(ver, float4(0.5, 0.5, 0, 0)).r * exp(-fuera / 300.0), aire = tex2Dlod(luces, float4((cr + float2(64, 0)) * tam.xy, 0, 0)).a, piso = saturate((cr.y - f3.y - sol.w) * 0.5), ph = f3.z; float2 tb = tex2Dlod(haces, float4(an / 6.2831853 + 0.5, 0.00390625, 0, 0)).rg;\n"
"  float ta = 1.5707963 - an + 0.012 * sin(ph), pa = 0.5 + 0.25 * sin(ta * 13.0 + 0.6) + 0.15 * sin(ta * 27.0 + 2.1 + ph) + 0.10 * sin(ta * 49.0 + 4.0 - ph);\n"
"  float hueco = lerp(tb.g, tb.r, smoothstep(40.0, 190.0, r)) * smoothstep(-0.12, 0.30, u.y) * smoothstep(20.0, 120.0, r) * exp(-max(r - 80.0, 0.0) / 640.0) * exp(-fuera / 420.0), ray = hueco * (0.22 + 0.78 * smoothstep(0.30, 0.72, pa));\n"
"  if (f1.y > 0.5) { float ag = aire * step(121.5 + sol.w, cr.y) * step(cr.y, f3.y + sol.w) * exp(-D.x * D.x / pow(60.0 + 1.4 * max(cr.y - 121.5 - sol.w, 0.0), 2.0)) * (0.25 + 0.75 * vis); return float4(saturate((1.0 - luch) * (ray * lerp(lerp(0.12, 1.25, aire), 2.4, piso) * f1.z + ag * 1.5 * f1.w) * float3(1.0, 0.86, 0.60)), 1); }\n"      // primera pasada: lo que se multiplica (haces sobre las tablas, reflejo del sol en el rio, entre la orilla y el piso)
"  float3 l = ray * lerp(lerp(0.02, 0.62, aire), 0.24, piso) * lerp(1.0, 0.08, luch) * f1.z * float3(1.0, 0.73, 0.35);\n"
"  float kb = 1.0 - 0.60 * luch, fo = lerp(0.04, 0.20, aire) + 0.80 * vis; l += kb * fo * f1.x * (2.0 * exp(-r * r / 1296.0) * float3(1.0, 0.86, 0.56) + 1.25 * exp(-r * r / 7396.0) * float3(1.0, 0.60, 0.22) + 0.5 * exp(-r / 150.0) * (0.40 + 0.60 * aire) * float3(1.0, 0.58, 0.22));\n"
"  float f = 2.1 * vis * (1.0 - 0.55 * luch) * f2.y; float2 Cc = (float2(192, 112) - sol.xy) * float2(4.0, 5.142857); float3 fl = exp(-(r - 235.0) * (r - 235.0) / 49.0) * 0.055 * float3(1.0, 0.72, 0.42);\n"
"  [unroll] for (int e = 0; e < 5; ++e) { float4 k = e == 0 ? float4(0.40, 30, 1, 0.12) : e == 1 ? float4(0.70, 13, 0, 0.17) : e == 2 ? float4(1.12, 44, 1, 0.065) : e == 3 ? float4(1.46, 20, 0, 0.12) : float4(1.90, 70, 1, 0.045);\n"
"    float3 c = e == 0 ? float3(1.0, 0.62, 0.24) : e == 1 ? float3(1.0, 0.88, 0.58) : e == 2 ? float3(1.0, 0.66, 0.26) : e == 3 ? float3(1.0, 0.60, 0.30) : float3(1.0, 0.74, 0.44); float2 p = D - Cc * k.x; float hd = k.z > 0.5 ? hexa(p) : length(p), z = saturate(hd / k.y);\n"
"    fl += saturate((k.y - hd) / (k.y * (k.z > 0.5 ? 0.14 : 0.40))) * (0.35 + 0.65 * z * z) * k.w * 1.35 * c; }\n"
"  return float4((1.0 - exp(-(l + fl * f))) * f3.x, 1); }\n"
// ---- estilo normal con "abanico" y "cadena" ----
// Sol bajo de atardecer: haces de anchos distintos que salen del disco, y la cadena de destellos de la lente sobre la recta del sol al centro de la pantalla.
// tabla: x = angulo (0 = hacia abajo); r = cielo libre alrededor del sol, g = lo mismo pegado al disco. asoma2: r = cuanto disco se ve (como asoma_ps), g = lo mismo, mas ancho: entra y sale mas despacio
"float libre(float2 cr) { return tex2Dlod(tex, float4(uvq(clamp(cr, float2(-63, 1), float2(447, 223))), 0, 0)).a; }\n"
"float4 asoma2_ps(float2 v : VPOS) : COLOR { float2 a = 0; float s = 0; [loop] for (int j = 0; j < 9; ++j) [loop] for (int i = 0; i < 9; ++i) { float2 q = (float2(i, j) - 4.0) / 4.0 * 1.7, e = sol.z * float2(9.0 / 7.0, 1); float k = exp(-dot(q, q) * 1.1);\n"
"  a += k * float2(libre(sol.xy + q * e), libre(sol.xy + 1.8 * q * e)); s += k; } return float4(a / s, 0, 1); }\n"
"float4 tabla_ps(float2 v : VPOS) : COLOR { float4 a = 0; [loop] for (int j = -2; j <= 2; ++j) { float an = ((v.x + 0.5 + j * 1.3) / 256.0 - 0.5) * 6.2831853, w = exp(-j * j * 0.35); float2 u = float2(sin(an) * 9.0 / 7.0, cos(an)) * sol.z;\n"
"  [loop] for (int i = 0; i < 16; ++i) { float k = libre(sol.xy + u * (0.6 + i * 0.36)); if (i < 5) a.yw += float2(k, 1) * w; if (i > 1) a.xz += float2(k, 1) * w * exp(-i * 0.09); } } return float4(a.x / a.z, a.y / a.w, 0, 1); }\n"
"float4 oc : register(c8);\n"      // vaiven (0..2 pi, 24 s), rayos, cadena, 1 = la pasada que multiplica
"static const float4 HZ[18] = { float4(-1.27, 0.080, 0.80, 1), float4(-0.83, 0.095, 1.00, 2), float4(-0.31, 0.080, 0.90, 1), float4(0.19, 0.090, 0.90, 2), float4(0.80, 0.090, 0.80, 1), float4(1.34, 0.100, 0.60, 2),\n"      // angulo, ancho, fuerza, vueltas del vaiven: seis anchos y suaves...
"  float4(-1.50, 0.026, 0.50, 3), float4(-1.06, 0.032, 0.70, 2), float4(-0.58, 0.026, 0.80, 3), float4(-0.46, 0.018, 0.45, 2), float4(-0.07, 0.028, 0.75, 3), float4(0.45, 0.026, 0.70, 2), float4(0.58, 0.018, 0.45, 3), float4(1.08, 0.030, 0.55, 2),\n"      // ...ocho finos...
"  float4(-2.05, 0.085, 0.90, 1), float4(2.62, 0.080, 0.90, 2), float4(2.02, 0.090, 0.80, 1), float4(-2.72, 0.060, 0.60, 3) };\n"      // ...y cuatro hacia arriba, que solo se notan cuando algo tapa el disco
"float3 hexagono(float2 p, float R, float3 c) { float d = hexa(p) / R; return c * saturate((1.0 - d) * R / 5.0) * (0.42 + 0.58 * d * d * d * d); }\n"
"float3 punto(float2 p, float R, float3 c) { float d = dot(p, p) / (R * R); return c * (exp(-d) + 0.22 * exp(-sqrt(d) * 0.55)); }\n"
"float4 ocaso_ps(float2 v : VPOS) : COLOR {\n"
"  float4 q = tex2Dlod(aux, float4((v + 0.5) / float2(2048, 1024), 0, 0)); float m = floor(q.a * 255.0 + 0.5); clip(abs(m - 1.0) > 0.5 || q.r < 0.25 ? 1 : -1); float macizo = m > 1.5 ? 0.0 : si.x * tex2Dlod(silueta, float4((v + 0.5) / float2(2048, 1024), 0, 0)).a, luch = m > 1.5 ? f2.w : lerp(1.0, f2.w, macizo);\n"
"  float2 cr = (v + 0.5) * 0.25, D = (cr - sol.xy) * float2(4.0, 5.142857); float r = length(D) + 0.001, R = sol.z * 5.142857, an = atan2(D.x, D.y); float2 ve = tex2Dlod(ver, float4(0.5, 0.5, 0, 0)).rg, tb = tex2Dlod(haces, float4(an / 6.2831853 + 0.5, 0.00390625, 0, 0)).rg;\n"
"  float lejos = length(max(max(-sol.xy, sol.xy - float2(384, 224)), 0)), sale = exp(-lejos / 60.0), ve2 = smoothstep(0.0, 0.8, ve.g);\n"
"  float ray = 0.04; [unroll] for (int i = 0; i < 18; ++i) { float4 h = HZ[i]; float e = (an - h.x - (i < 6 ? 0.030 : 0.018) * sin(oc.x * h.w + i * 2.4)) / h.y; ray += h.z * (0.80 + 0.20 * sin(oc.x * (h.w + 1.0) + i * 1.7)) * exp(-e * e); }\n"
"  ray *= pow(saturate(max(tb.g, 0.8 * tb.r) * 0.85 + 0.15 * ve.r), 0.6) * lerp(0.35, 1.0, ve2) * lerp(1.0 - 0.9 * ve2, 1.0, smoothstep(-0.55, 0.10, D.y / r)) * smoothstep(R * 1.05, R * 2.6, r) * exp(-r / 560.0) * sale * oc.y * (1.0 - macizo);\n"
"  float2 C = (float2(192, 126) - sol.xy) * float2(4.0, 5.142857); float3 g = 0;\n"
"  g += hexagono(D - C * 0.34, 32.0, float3(1.00, 0.62, 0.24)) + punto(D - C * 0.55, 12.0, float3(1.30, 1.00, 0.60)) + hexagono(D - C * 0.79, 70.0, float3(0.34, 0.40, 0.12)) + hexagono(D - C * 1.05, 42.0, float3(1.00, 0.56, 0.22));\n"
"  { float3 e = (length(D - C * 1.36) - float3(157.0, 147.0, 137.0)) / 12.0; g += exp(-e * e) * float3(0.405, 0.28, 0.295); }\n"      // anillo grande: el rojo por fuera y el violeta por dentro
"  g += punto(D - C * 1.54, 10.0, float3(1.20, 0.80, 0.50)) + hexagono(D - C * 1.72, 90.0, float3(0.38, 0.17, 0.42)) + hexagono(D - C * 2.02, 50.0, float3(0.28, 0.46, 0.20));\n"
"  g += (exp(-D.y * D.y / 14.0) + 0.30 * exp(-D.y * D.y / 110.0)) * exp(-abs(D.x) / 130.0) * smoothstep(R * 0.8, R * 1.6, r) * float3(0.90, 0.52, 0.22);\n"      // brillo horizontal corto
"  g *= oc.z * ve2 * sale;\n"
"  if (oc.w > 0.5) return float4((1.0 - exp(-luch * (ray * 0.46 * float3(1.0, 0.76, 0.40) + g * 0.45))) * 0.95, 1);\n"
"  float3 o = ray * 0.27 * float3(1.0, 0.58, 0.17) + g * 0.55;\n"
"  return float4((1.0 - exp(-o * luch)) * f3.x, 1); }\n"
;
// ---- fin de "abanico" ----

enum { SFSUN_W = 512, SFSUN_H = 256, SFSUN_VH = 224 };      // 1/4: una columna y una fila por pixel
enum { SFSUN_BRILLO, SFSUN_ESPEJO, SFSUN_TAPA, SFSUN_ASOMA, SFSUN_RAYOS, SFSUN_BORRA, SFSUN_SOBRE, SFSUN_ABANICO, SFSUN_ALBA, SFSUN_ASOMA2, SFSUN_TABLA, SFSUN_OCASO, SFSUN_N };      // ABANICO y ALBA, solo con el estilo "alba"; los tres ultimos, solo con "abanico" o "cadena" (Sf2hdStage3dSun::rich)
static const char* const sfSunEntry[SFSUN_N] = { "brillo_ps", "espejo_ps", "tapa_ps", "asoma_ps", "rayos_ps", "borra_ps", "sobre_ps", "abanico_ps", "alba_ps", "asoma2_ps", "tabla_ps", "ocaso_ps" };
struct SfSunGpu { IDirect3DPixelShader9* ps[SFSUN_N]; IDirect3DTexture9 *scene, *half[2], *beams, *seen; IDirect3DSurface9 *depth; bool fresh; float at[4]; };      // fresh: este cuadro ya tiene su sol calculado
static SfSunGpu sfSun = {};

#include "sf2hd_stage3d_ocaso.h"
static void SfSunRelease() { SfOcasoRelease(); for (auto& p : sfSun.ps) RELEASE(p) RELEASE(sfSun.scene) RELEASE(sfSun.half[0]) RELEASE(sfSun.half[1]) RELEASE(sfSun.beams) RELEASE(sfSun.seen) RELEASE(sfSun.depth) sfSun.fresh = false; }
static void SfSunCompile(std::string (&code)[SFSUN_N], std::string& error, bool dawn, bool rich) { std::string err; for (int k = 0; k < SFSUN_N; ++k) if ((k < SFSUN_ABANICO || (k < SFSUN_ASOMA2 ? dawn : rich)) && error.empty() && !SfCompile(sfSunHlsl, sfSunEntry[k], "ps_3_0", code[k], err)) error = std::string("no compila ") + sfSunEntry[k] + ": " + err; }
static bool SfSunInit(const std::string (&code)[SFSUN_N])
{
	SfSunGpu& g = sfSun; auto tex = [](UINT w, UINT h, IDirect3DTexture9** o) { return SUCCEEDED(pD3DDevice->CreateTexture(w, h, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, o, NULL)); };
	for (int k = 0; k < SFSUN_N; ++k) if (k >= SFSUN_ABANICO && code[k].empty()) continue; else if (code[k].empty() || FAILED(pD3DDevice->CreatePixelShader((const DWORD*)code[k].data(), &g.ps[k]))) return false;
	return tex(SFSUN_W, SFSUN_H, &g.scene) && tex(SFSUN_W / 2, SFSUN_H / 2, &g.half[0]) && tex(SFSUN_W / 2, SFSUN_H / 2, &g.half[1]) && tex(SFSUN_W / 2, SFSUN_H / 2, &g.beams) && tex(1, 1, &g.seen)
		&& SUCCEEDED(pD3DDevice->CreateDepthStencilSurface(SFSUN_W, SFSUN_H, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, TRUE, &g.depth, NULL));
}
// Los grupos con "sol", otra vez, sumando su destello. Los opacos y su profundidad ya estan puestos.
static bool SfSunGroup(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, float bright, const std::vector<IDirect3DTexture9*>& tex, int nvert)
{
	const Sf2hdStage3dSun& s = d.sun; const float par[4] = { bright, s.glints * s.force * q.sun, 0, 0 }, at[4] = { s.pos[0], s.pos[1], s.pos[2], 1.0f }, *c = q.mirror ? s.color : s.glint, tone[4] = { c[0], c[1], c[2], q.mirror ? s.mirror : 1.0f };
	pD3DDevice->SetPixelShader(sfSun.ps[q.mirror ? SFSUN_ESPEJO : SFSUN_BRILLO]); pD3DDevice->SetPixelShaderConstantF(0, par, 1); pD3DDevice->SetPixelShaderConstantF(20, at, 1); pD3DDevice->SetPixelShaderConstantF(21, tone, 1); pD3DDevice->SetTexture(0, tex[q.tex]);
	return SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, nvert, q.first, q.count / 3));
}
// Un rectangulo de w x h pixeles al destino indicado (posiciones; el sombreador se guia por VPOS).
static void SfSunQuad(IDirect3DTexture9* to, DWORD w, DWORD h, int entry)
{
	IDirect3DSurface9* s = NULL; if (FAILED(to->GetSurfaceLevel(0, &s))) return; const D3DVIEWPORT9 vp = { 0, 0, w, h, 0.0f, 1.0f }; pD3DDevice->SetRenderTarget(0, s); pD3DDevice->SetViewport(&vp); s->Release();
	static const float q[16] = { -1, 1, 0, 0, 1, 1, 0, 0, -1, -1, 0, 0, 1, -1, 0, 0 }; pD3DDevice->SetPixelShader(sfSun.ps[entry]); pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, q, 16);
}
static void SfSunSampler(int i, IDirect3DTexture9* t, bool linear)
{
	pD3DDevice->SetTexture(i, t); pD3DDevice->SetSamplerState(i, D3DSAMP_MINFILTER, linear ? D3DTEXF_LINEAR : D3DTEXF_POINT); pD3DDevice->SetSamplerState(i, D3DSAMP_MAGFILTER, linear ? D3DTEXF_LINEAR : D3DTEXF_POINT); pD3DDevice->SetSamplerState(i, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
	pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(i, D3DSAMP_SRGBTEXTURE, FALSE);
}
static bool SfSunFollow(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, float time);      // lo que se desliza (sf2hd_stage3d_follow.h) tambien tapa
// La escena a 1/4 y lo que sale de ella. Se llama al final de SfStage3dDraw, con la malla y el sombreador de vertices puestos; vc = sus constantes c0..c2.
static bool SfSunScene(const Sf2hdStage3d& d, const sf2hd::stage3d_frame& f, float bright, const float* vc, const std::vector<IDirect3DTexture9*>& tex, int nvert, IDirect3DVertexDeclaration9* quadDecl, IDirect3DVertexShader9* quadVs)
{
	SfSunGpu& g = sfSun; const Sf2hdStage3dSun& s = d.sun; IDirect3DSurface9 *rt = NULL, *half = NULL; if (FAILED(g.scene->GetSurfaceLevel(0, &rt))) return false;
	pD3DDevice->SetDepthStencilSurface(NULL); bool ok = SUCCEEDED(pD3DDevice->SetRenderTarget(0, rt)) && SUCCEEDED(pD3DDevice->SetDepthStencilSurface(g.depth)); const D3DVIEWPORT9 vp = { 0, 0, SFSUN_W, SFSUN_VH, 0.0f, 1.0f }; pD3DDevice->SetViewport(&vp); pD3DDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
	ok = ok && SUCCEEDED(pD3DDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0, 1.0f, 0)); float wide[12]; memcpy(wide, vc, sizeof(wide)); wide[4] *= 384.0f / SFSUN_W; const float half1[4] = { -1.0f / SFSUN_W, 1.0f / SFSUN_VH, 0, 0 };
	pD3DDevice->SetVertexShaderConstantF(0, wide, 2); pD3DDevice->SetVertexShaderConstantF(3, half1, 1); pD3DDevice->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	for (auto const& q : d.groups) { if (!ok || q.front || q.sun_cover == 0 || (q.part && q.mode) || q.water || (q.conds && !(q.conds & f.conds)) || !SfStage3dPlace(q, f)) continue; const float du = q.counter >= 0 ? f.counter[q.counter] * q.spin : 0, spin[4] = { q.spin_v ? 0 : du, q.spin_v ? du : 0, 0, 0 }; pD3DDevice->SetVertexShaderConstantF(2, spin, 1);
		pD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, q.mode == 0); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, q.mode == 2); if (q.mode == 0 && q.sun > 0 && !q.mirror) { ok = SfSunGroup(d, q, bright, tex, nvert); if (ok) continue; }
		const float par[4] = { 0, 0, q.mode == 2 ? 1.0f : 0.0f, q.mode == 1 ? 1.0f : 0.0f }; pD3DDevice->SetPixelShaderConstantF(0, par, 1); pD3DDevice->SetPixelShader(g.ps[SFSUN_TAPA]); pD3DDevice->SetTexture(0, tex[q.tex]);
		ok = q.part ? SfSunFollow(d, q, f.time) : SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, nvert, q.first, q.count / 3)); }
	pD3DDevice->SetDepthStencilSurface(NULL); pD3DDevice->SetRenderState(D3DRS_ZENABLE, FALSE); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE); pD3DDevice->SetVertexDeclaration(quadDecl); pD3DDevice->SetVertexShader(quadVs);
	const float k = d.D / (d.D + s.pos[1]); g.at[0] = 192 + (s.pos[0] - vc[0]) * k * 9 / 7; g.at[1] = vc[3] + (d.HC - s.pos[2]) * k; g.at[2] = s.radius; g.at[3] = vc[3] - d.H;      // filas que ha subido la camara
	 const float size[4] = { 1.0f / SFSUN_W, 1.0f / SFSUN_H, 2, 2 };
	pD3DDevice->SetPixelShaderConstantF(2, g.at, 1); pD3DDevice->SetPixelShaderConstantF(3, size, 1); SfSunSampler(0, g.scene, true); if (ok) { SfSunQuad(g.seen, 1, 1, s.rich() ? SFSUN_ASOMA2 : SFSUN_ASOMA); if (s.dawn || s.rich()) SfSunQuad(g.beams, SFSUN_W / 2, 1, s.dawn ? SFSUN_ABANICO : SFSUN_TABLA); else SfSunQuad(g.beams, SFSUN_W / 2, SFSUN_VH / 2, SFSUN_RAYOS); } if (s.dawn) { pD3DDevice->SetTexture(0, NULL); RELEASE(rt) return ok; }      // sin destellos en metal no hace falta la copia borrosa
	const RECT all = { 0, 0, SFSUN_W, SFSUN_VH }, to = { 0, 0, SFSUN_W / 2, SFSUN_VH / 2 }; ok = ok && SUCCEEDED(g.half[0]->GetSurfaceLevel(0, &half)) && SUCCEEDED(pD3DDevice->StretchRect(rt, &all, half, &to, D3DTEXF_LINEAR)); RELEASE(half)
	const float step[2][4] = { { 2.0f / SFSUN_W, 0, 0, 0 }, { 0, 2.0f / SFSUN_H, 0, 0 } }, size2[4] = { 2.0f / SFSUN_W, 2.0f / SFSUN_H, 1.0f, (SFSUN_VH - 1.0f) / SFSUN_H }; pD3DDevice->SetPixelShaderConstantF(3, size2, 1);
	for (int i = 0; i < 2 && ok; ++i) { SfSunSampler(0, g.half[i], true); pD3DDevice->SetPixelShaderConstantF(2, step[i], 1); SfSunQuad(g.half[1 - i], SFSUN_W / 2, SFSUN_VH / 2, SFSUN_BORRA); }
	pD3DDevice->SetTexture(0, NULL); RELEASE(rt) return ok;
}
