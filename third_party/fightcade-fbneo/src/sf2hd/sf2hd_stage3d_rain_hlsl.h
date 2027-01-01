// SF2HD v31 STAGE 3D: lo que la lluvia anade al sombreador de la malla (sf2hd_stage3d_gpu.h). Con LLUVIA sin definir o a 0 no queda nada.
#pragma once
// ---- trozo que se anade a main_ps (LLUVIA 1 = cualquier superficie, 2 = ademas piso con los reflejos rotos de las lamparas) ----
#define SF_LLUVIA_ANTES R"(
#if LLUVIA
sampler2D agu : register(s3); float4 ll[14] : register(c28);
float4 llueve(inout float4 a, inout float4 n, float3 w, float3 ojo) {      // devuelve lo que se suma al final (rgb)
  float s = ll[3].w / (ll[3].w + w.y); float2 sc = float2(192 + (w.x - ojo.x) * s * 1.2857143, ll[3].y + (ll[3].z - w.z) * s); float3 mas = 0;
  a.rgb *= ll[0].rgb; a.a = saturate(a.a * ll[0].a);
  float3 N = n.xyz * 2.0 - 1.0039216; float len = dot(N, N), liso = step(0.1, len), T = ll[1].z; N /= sqrt(max(len, 0.01)); float arr = saturate(N.z), moja = ll[1].x * liso;
  float3 V = normalize(ojo - w);
#if LLUVIA == 2
  float S = ll[3].x; float4 r1 = tex2D(agu, float2(w.x * 0.019 + S, w.y * 0.011 - S)), r2 = tex2D(agu, float2(w.x * 0.043 - S * 2, w.y * 0.026 + S)); float capa = tex2D(agu, w.xy * float2(0.0043, 0.0071)).b;      // capa = donde se junta mas agua
  float3 r3 = tex2D(agu, float2(w.x * 0.012 + S, w.y * 0.038 + S)).rgb;
  float3 M = normalize(float3((r1.g - 0.5) * 0.13 + (r2.g - 0.5) * 0.09, (r1.b - 0.5) * 0.20 + (r2.g - 0.5) * 0.26, 1)); float charco = smoothstep(0.20, 0.90, capa);
  a.rgb = lerp(a.rgb, pow(max(a.rgb, 1e-4), 1.22) * lerp(0.80, 0.70, charco), moja); moja *= smoothstep(0.3, 0.7, arr);      // el canto del piso (de pie) solo se oscurece: no refleja
  n.w = lerp(n.w, 0.80, moja * (0.5 + 0.5 * charco));
#if LUCES > 0
  n.w = saturate(n.w * lerp(1, 0.50 + 0.80 * smoothstep(0.30, 0.78, r3.r), moja)); n.xyz = lerp(n.xyz, normalize(M * float3(1.7, 1.7, 1)) * 0.5 + 0.50196, moja);      // la luz de un poder se refleja partida por el agua, como la luna
#endif
  float nh = saturate(dot(M, normalize(ll[5].xyz + V))), fres = pow(1 - saturate(dot(M, V)), 3), roto = smoothstep(0.34, 0.80, r3.r) * (0.30 + 1.0 * r2.g); mas += ll[6].rgb * (moja * ll[5].w * (0.30 + 0.70 * charco) * (0.20 * fres + pow(nh, 28) * (0.04 + 0.70 * smoothstep(0.62, 0.96, r3.r) * (0.35 + 0.65 * r1.g))));
  float3 R = reflect(w - ojo, M); { float3 q = normalize(R); float x = q.x - ll[5].x * q.y / ll[5].y, z = max(0, q.z - ll[5].z); mas += ll[6].rgb * (moja * ll[5].w * exp(-x * x / 0.0050 - z * z / 0.055) * (0.06 + 0.62 * roto)); }      // la luna, en una franja partida por el agua
  [branch] if (ll[11].w > 0) for (int k = 0; k < 3; ++k) { float t = (ll[8 + k].y - w.y) / max(R.y, 1); float2 d = (w + R * t).xz - ll[8 + k].xz; d.y = max(d.y, -d.y * 0.45);
    mas += ll[11].rgb * (saturate(t * 40) * moja * (0.16 + 1.25 * roto) * exp(-d.x * d.x / 80 - d.y * d.y / 1250)); }
#if LUCES > 0
  for (int p = 0; p < LUCES; ++p) { float3 co = lc[p].rgb; float mx = max(co.r, max(co.g, co.b)), q = (w.x - ojo.x) * s - lp[p].x + ojo.x + M.x * 110; co -= min(co.r, min(co.g, co.b)) * 0.7;      // un poder: columna rota de su color en el agua, debajo de el
    mas += co * (moja * (0.06 + 0.95 * roto) * exp(-q * q / 620) * saturate(1.4 - lp[p].z / 150) * 0.62 / (1.2 + mx)); }
#endif
#else
  float ha = w.x * 0.064 + w.y * 0.041; float4 r1 = tex2D(agu, float2(ha, w.z * 0.020 + T)), r2 = tex2D(agu, float2(ha * 2.3 + 0.31, w.z * 0.047 + T * 2 + 0.37));      // el agua baja: el dibujo, estirado cuesta abajo, corre hacia donde z es menor
  a.rgb = lerp(a.rgb, pow(max(a.rgb, 1e-4), 1.16) * (0.80 - 0.14 * arr), moja); n.w = lerp(n.w, 0.78, moja * (0.35 + 0.65 * arr));
  float3 M = normalize(N + float3((r1.g - 0.5) * 0.30 + (r2.g - 0.5) * 0.22, 0, (r2.r - 0.5) * 0.10)); float nh = saturate(dot(M, normalize(ll[5].xyz + V))), borde = pow(1 - saturate(dot(M, V)), 3) * saturate(N.z * 1.3 + 0.1);      // borde: el cielo se refleja de refilon en el lomo
  mas += ll[6].rgb * (moja * ll[5].w * (pow(nh, 48) * (0.10 + 1.9 * smoothstep(0.45, 0.95, r1.r) * (0.3 + r2.g)) + pow(nh, 8) * (0.05 + 0.55 * smoothstep(0.80, 1.0, r2.r)) + borde * (0.14 + 1.25 * smoothstep(0.55, 0.95, r2.g))));
  float2 g = sc - ll[4].yz; float lejos = exp(-dot(g, g * float2(0.605, 1.4)) * ll[4].w) * ll[4].x, vel = tex2D(agu, float2(sc.x * 0.0031 + ll[2].w, sc.y * 0.0085)).b;      // resplandor del rayo dentro de las nubes
  float2 q = sc - ll[7].xy; mas += ll[13].rgb * (ll[7].w * exp(-dot(q, q * float2(0.605, 1)) * ll[7].z) * ll[6].w) + ll[12].rgb * (lejos * ll[6].w * (0.45 + 2.1 * vel)); a.rgb *= 1 + ll[4].x * (1 - ll[6].w) * (0.45 + 0.75 * arr) * float3(0.55, 0.78, 1.25);
  float nie = ll[1].w * smoothstep(ll[2].x, ll[2].y, sc.y) * (0.45 + 1.0 * vel) * saturate((w.y - ll[2].z) / 90), calor = saturate((a.r - a.b) * 3 - 0.1);      // niebla al pie de lo lejano; lo encendido (ventanas) se tapa menos
  a.rgb = lerp(a.rgb, ll[13].rgb * 0.62, saturate(nie) * (1 - 0.65 * calor));
#endif
  return float4(mas, 0); }
#endif
)"
#define SF_LLUVIA_USO "#if LLUVIA\n  float3 llsuma = llueve(a, n, w, ojo.xyz).rgb;\n#endif\n"
#define SF_LLUVIA_FIN "#if LLUVIA\n  a.rgb = 1 - (1 - a.rgb) * (1 - saturate(llsuma));\n#endif\n"

