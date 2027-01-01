// SF2HD v31 STAGE 3D: agua viva y salpicaduras ("mar" en escena.json, sf2hd_stage3d_mar.h). Lo incluye sf2hd_stage3d_gpu.h.
// Grupo con "mar": 1, la superficie: una rejilla sobre el nivel del agua; el vertice sube y baja con las olas y el pixel pinta el mar del escenario 2D (dos copias del dibujo que
// avanzan y se relevan), con las filas sacadas del plano del agua, y le suma la luz de los poderes. Color del vertice x2 = sombra o rebote de lo que tiene cerca; su alfa = espuma junto a los cascos (0,5 = nada).
// Grupo con "mar": 2, la espuma pegada a los cascos y las salpicaduras que revientan contra ellos. Los dos usan la textura del grupo. Sin memoria de un cuadro a otro.
#pragma once
static const char* const sfMarHlsl =
// el tiempo sale del reloj del round: hora.y y re.y = vueltas de 256 cuadros. registros c0 a c3 iguales que los del resto de la malla
"float4 cam : register(c0); float4 prj : register(c1); float4 hora : register(c2); float4 med : register(c3); float4 ola[6] : register(c10); float4 lej : register(c16);\n"      // ola = kx, ky, fase ya avanzada, alto; lej = distancia de apagado, gravedad de las gotas
"struct I { float3 p : POSITION; float4 n : NORMAL; float2 t : TEXCOORD0; float2 m : TEXCOORD1; float4 c : COLOR0; };\n"
"struct O { float4 p : POSITION; float4 t : TEXCOORD0; float3 w : TEXCOORD1; float4 c : TEXCOORD2; };\n"
"float4 pon(float3 p) { float w = cam.y + p.y; return float4((p.x - cam.x) * prj.x + med.x * w, (w * (1 - cam.w / 112) - (cam.z - p.z) * cam.y / 112) * (1 + med.z) + med.y * w, w * prj.y + prj.z, w); }\n"
"float apaga(float2 k, float y) { float a = length(k) * max(y, 0) / lej.x; return rsqrt(1 + a * a); }\n"
"float alza(float2 p) { float z = 0; for (int k = 0; k < 6; ++k) z += ola[k].w * sin(dot(ola[k].xy, p) + ola[k].z) * apaga(ola[k].xy, p.y); return z; }\n"
"O mar_vs(I i) { O o; float z = alza(i.p.xy); o.t = float4(i.p.z, z, 0, 0); i.p.z += z; o.p = pon(i.p); o.w = i.p; o.c = i.c; return o; }\n"
// GOTAS: cada lamina lleva su salida en p, la velocidad de su esquina en m, y en la normal: momento del ciclo, parte del ciclo que dura, golpes por ciclo. Se acercan al ojo por su propio rayo: el casco, que se abre hacia arriba, no las tapa y en pantalla no cambian de sitio
// ESPUMA DEL CASCO: normal.y = 0; una cinta sobre la linea de agua que sube y baja con las olas; normal.x = cuanto se acerca al ojo
"O gota_vs(I i) { O o; float3 p = i.p, ojo = float3(cam.x, -cam.y, cam.z); float ac = i.n.x; if (i.n.y < 0.02) { p.z += alza(p.xy); o.t = float4(i.t, i.m.x, 2); }\n"
"  else { float e = frac(hora.y * floor(i.n.z * 255 / 16 + 0.5) + i.n.x) / i.n.y, a = saturate(e); p.x += i.m.x * (1 - (1 - a) * (1 - a) * (1 - a)); p.z += i.m.y * a - lej.y * a * a; o.t = float4(i.t, a, e < 1); ac = 0.06; }\n"
"  o.p = pon(lerp(p, ojo, ac)); if (o.t.w < 0.5) o.p = float4(2, 2, 0, 1) * 4; o.w = p; o.c = i.c; return o; }\n"
"sampler2D tex : register(s0);\n"
"float4 par : register(c0); float4 ojo : register(c1); float4 re : register(c2); float4 le : register(c3); float4 lp[8] : register(c4); float4 lc[8] : register(c12);\n"
"float4 di : register(c20); float4 pa : register(c21); float4 ho : register(c22); float4 ti : register(c23); float4 tr : register(c24); float4 op[6] : register(c32);\n"
"float3 lin(float3 c) { return c * (c * (c * 0.305306011 + 0.682171111) + 0.012522878); } float3 srgb(float3 c) { return max(1.055 * pow(max(c, 1e-6), 0.416666667) - 0.055, 0); }\n"
// EL MAR ES EL DEL ESCENARIO 2D (mar() de luz.hlsl, v26c): el mismo dibujo y la misma cuenta. tex (1024 x 1024): filas 0-511, el mar pintado sin barcos en dos tiras (repite en 2048), A = brillos; 512-575, espuma fina; 576-767, ocho salpicaduras; 768-831, la espuma pintada al pie del CAPCOM.
// Alli las filas eran de la pantalla; aqui salen del plano del agua: d = pixeles HD por debajo del horizonte, u = pixeles HD a lo ancho. Dos copias avanzan hacia el muelle y se relevan, y dos olas las suben, las bajan y las sombrean.
// t.y = lo que sube la malla: el dibujo va casi quieto en pantalla y no se estira en la cara de la ola
// FRANJAS: con la camara a un lado, un dibujo pegado al suelo se inclinaria. Se reparte en franjas de distancia que se mueven enteras, cada una con el paralaje de su sitio, y se funden de una a otra
"float3 trozo(float u, float y, float f, float2 sg) { float x = frac((u - pa.x * f * sg.x) * tr.x + sg.y) * 2, k = floor(x); return tex2Dlod(tex, float4(x, (clamp(y * (ho.w - pa.y * f), 0.5, 255.5) + k * 256) / 1024, 0, 0)).rgb; }\n"
"float4 mar_ps(float4 t : TEXCOORD0, float3 w : TEXCOORD1, float4 c : TEXCOORD2) : COLOR {\n"
"  float D = -ojo.y, s = D / (w.y + D), d = 4 * (ojo.z - t.x - 0.65 * t.y) * s, T = re.y, sx = (w.x - ojo.x) * s * 5.142857, cx = ojo.x * 5.142857, ut = sx + cx * s;\n"
// el horizonte lo recortan las olas: ho.x = borde mas alto, ho.y = cuanto se mueve
"  float2 H = float2(tex2Dlod(tex, float4(ut / 1024 + 0.05 * T, 0.10 + 0.05 * T, 0, 0)).a, tex2Dlod(tex, float4(ut / 1700 - 0.04 * T, 0.33 - 0.04 * T, 0, 0)).a); clip(d - ho.x - ho.y * dot(H, float2(0.6, 0.4)));\n"
"  float per = d / 268 + 0.2, q = log2(per); float4 a = ut * float4(1 / 900.0, -1 / 520.0, 1 / 1070.0, 1 / 1460.0) + q * float4(2.59, 3.07, 0.10, -0.16) - T * float4(2, 3, 0, 0); a = frac(a) * 2 - 1; a = 4 * a * (1 - abs(a));\n"
"  float2 g = 0; float h = 0, y0 = max(w.y, 0) / le.x; for (int k = 0; k < 6; ++k) { float f = dot(op[k].xy, w.xy) + op[k].z, z = length(op[k].xy) * y0, b = op[k].w * rsqrt(1 + z * z); h += b * sin(f); g += b * cos(f) * op[k].xy; }\n"
"  float o = dot(a.xy, float2(0.65, 0.35)) * saturate(d / 3), z = dot(a.zw, float2(0.25, 0.20)) + 2 * T; float2 f = frac(float2(z, z + 0.5)), W = 1 - abs(2 * f - 1); float ux = per * pa.z * a.y + 768, y = d + 12 * (1 - exp(-d / 40)) + pa.z * per * o;\n"      // hacia el horizonte el dibujo se encoge a lo alto (12 filas mas) y a lo ancho (hasta 1.5 veces): olas cada vez mas finas
"  float b = sqrt(s) * ho.z, n1 = floor(b), n2 = floor(b + 0.5), v = saturate((1 - abs(2 * (b - n1) - 1) - 0.5) * 4 + 0.5), r1 = (n1 + 0.5) / ho.z, r2 = n2 / ho.z, u1 = (sx + cx * r1 * r1) * (1 + tr.w * saturate(1 - 3 * r1 * r1)) + ux, u2 = (sx + cx * r2 * r2) * (1 + tr.w * saturate(1 - 3 * r2 * r2)) + ux; float2 A = float2(1, tr.y), B = float2(-0.5, tr.z);\n"
"  float3 c1 = trozo(u1, y, f.x, A), c2 = trozo(u1, y, f.y, B), c3 = trozo(u2, y, f.x, A), c4 = trozo(u2, y, f.y, B); float4 m = float4(c1.g, c2.g, c3.g, c4.g); m = (m * m + 0.05) * float4(W, W) * float4(v, v, 1 - v, 1 - v);\n"
"  float3 col = (c1 * m.x + c2 * m.y + c3 * m.z + c4 * m.w) / dot(m, 1); col *= di.x + di.y * o + 0.035 * h;\n"
"  float br = tex2Dlod(tex, float4(ut / 1024, frac(q * 0.25) * 0.5, 0, 0)).a; float ca = saturate(c.a * 2 - 1);\n"      // destellos: cada punto se enciende en su momento, solo en las crestas; junto a los cascos hay mas (alfa del vertice)
"  col += di.z * (0.25 + saturate(1 - 8 * abs(frac(br + pa.w * T) - 0.5))) * saturate(col.r * 4 + 0.5 * o - di.w + ca * ti.w * (0.35 + br)); col *= ti.rgb * c.rgb * 2;\n"
"#if LUCES > 0\n"
"  float3 N = normalize(float3(-g + (br - 0.5) * 0.35, 1)), V = normalize(ojo.xyz - w), dif = 0, spe = 0; for (int j = 0; j < LUCES; ++j) { float3 e = lp[j].xyz - w; e.y *= ojo.w; float r2 = dot(e, e) + 1.0; float3 L = e / sqrt(r2); float x = saturate(1 - r2 * lp[j].w); x *= x;\n"
"    dif += lc[j].rgb * (x * (0.55 / (1 + r2 * CERCA) + 0.95 / (1 + r2 * LEJOS)) * saturate((dot(N, L) + 0.3) / 1.3)); spe += lc[j].rgb * (x / (1 + r2 * LEJOS) * pow(saturate(dot(N, normalize(L + V))), 60)); }\n"
"  float3 ll = lin(saturate(col)); col = srgb(ll + (1 - ll) * (1 - exp(-((ll + 0.03) * dif + spe * 0.5) * par.z)));\n"
"#endif\n"
"  return float4(saturate(col) * par.x, 1); }\n"
// salpicaduras: el umbral crece con el tiempo y las rompe en gotas (como en el 2D). cinta (t.w = 2): dos copias de la espuma se relevan y se deshacen a trozos
"float4 gota_ps(float4 t : TEXCOORD0, float3 w : TEXCOORD1, float4 c : TEXCOORD2) : COLOR {\n"
"  float4 m = tex2D(tex, t.xy); float a = t.z * t.z; a = saturate((m.a - a) * 3 + 0.5 * m.a * (1 - a)) * saturate(t.z * 12) * saturate((w.z - le.y) * 0.1 + 0.15);\n"
"  float2 f = frac(re.y * 1.5 + t.z + float2(0, 0.5)), p = t.xy; p.y += 0.0035 * sin(p.x * 19 - re.y * 12.566) + 0.002 * sin(p.x * 47 + re.y * 18.85); float4 e1 = tex2D(tex, p + float2(0.03 * f.x, 0)), e2 = tex2D(tex, p + float2(0.37 - 0.02 * f.y, 0)); f = saturate((1 - abs(2 * f - 1)) * 2.6 - 1.2 + tex2D(tex, float2(p.x * 0.9, p.y * 3 - 0.2)).a); e1.a *= f.x; e2.a *= f.y; e1 = float4(lerp(e1.rgb, e2.rgb, saturate(e2.a - e1.a + 0.5)), max(e1.a, e2.a));\n"
"  if (t.w > 1.5) { m = e1; a = m.a; } return float4(saturate(m.rgb * c.rgb) * par.x, saturate(a * c.a)); }\n";
static struct { IDirect3DVertexShader9* vs[2]; IDirect3DPixelShader9 *ps[SF3D_LUCES + 1], *drop; } sfMar;
static void SfMarRelease() { for (auto& p : sfMar.vs) RELEASE(p) for (auto& p : sfMar.ps) RELEASE(p) RELEASE(sfMar.drop) }
static bool SfMarCompile(const Sf2hdStage3d& d, SfMarCode& c, int near_, int far_, std::string& error)
{
	if (!d.mar.on) return true; std::string err; const std::string src(sfMarHlsl), none("#define LUCES 0\n"); auto one = [&](const std::string& s, const char* e, const char* p, std::string& o) { if (error.empty() && !SfCompile(s, e, p, o, err)) error = std::string("no compila ") + e + ": " + err; };
	one(none + src, "mar_vs", "vs_3_0", c.vs[0]); one(none + src, "gota_vs", "vs_3_0", c.vs[1]); one(none + src, "gota_ps", "ps_3_0", c.drop);
	for (int n = 0; n <= SF3D_LUCES; ++n) if (SfStage3dStep(n) == n) { char h[160]; sprintf(h, "#define LUCES %d\n#define CERCA (%d * 1e-9)\n#define LEJOS (%d * 1e-9)\n", n, near_, far_); one(h + src, "mar_ps", "ps_3_0", c.ps[n]); } return error.empty();
}
static bool SfMarInit(const SfMarCode& c)
{
	SfMarRelease(); for (int i = 0; i < 2; ++i) if (!c.vs[i].empty() && FAILED(pD3DDevice->CreateVertexShader((const DWORD*)c.vs[i].data(), &sfMar.vs[i]))) return false; if (!c.drop.empty() && FAILED(pD3DDevice->CreatePixelShader((const DWORD*)c.drop.data(), &sfMar.drop))) return false;
	for (int n = 0; n <= SF3D_LUCES; ++n) if (!c.ps[n].empty() && FAILED(pD3DDevice->CreatePixelShader((const DWORD*)c.ps[n].data(), &sfMar.ps[n]))) return false; return true;
}
// Pone los sombreadores del grupo. time: segundos del reloj del round. lights: luces de este cuadro, ya en sus registros.
static void SfMarSet(const Sf2hdStage3dMar& m, int kind, float time, int lights)
{
	const float at = time * 59.6374f / 256; float o[6][4] = {}; for (int k = 0; k < m.nwaves; ++k) { o[k][0] = m.wave[k][0]; o[k][1] = m.wave[k][1]; o[k][2] = m.wave[k][4] - 6.2831853f * fmodf(m.wave[k][2] * at, 1); o[k][3] = m.wave[k][3]; }
	const float hour[4] = { 0, at, time, 0 }, far_[4] = { m.fade, kind == 2 ? m.drop[0] : m.level, 0, 0 }, pfar[4] = { m.fade, m.level, 0, 0 }; pD3DDevice->SetVertexShaderConstantF(2, hour, 1); pD3DDevice->SetVertexShaderConstantF(10, &o[0][0], 6); pD3DDevice->SetVertexShaderConstantF(16, far_, 1); pD3DDevice->SetPixelShaderConstantF(2, hour, 1); pD3DDevice->SetPixelShaderConstantF(3, pfar, 1); pD3DDevice->SetVertexShader(sfMar.vs[kind == 2]);
	if (kind == 2) { pD3DDevice->SetPixelShader(sfMar.drop); return; }
	pD3DDevice->SetPixelShaderConstantF(20, m.drawn, 1); pD3DDevice->SetPixelShaderConstantF(21, m.pace, 1); pD3DDevice->SetPixelShaderConstantF(22, m.edge, 1); pD3DDevice->SetPixelShaderConstantF(23, m.tint, 1); const float strip[4] = { 1 / m.strip[0], m.strip[1], m.strip[2], m.strip[3] }; pD3DDevice->SetPixelShaderConstantF(24, strip, 1); pD3DDevice->SetPixelShaderConstantF(32, &o[0][0], 6); pD3DDevice->SetPixelShader(sfMar.ps[SfStage3dStep(lights)]);
}
