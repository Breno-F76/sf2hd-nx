// SF2HD v31 STAGE 3D: trozos de sombreador para los animales con huesos (sf2hd_stage3d_manada.h). Van dentro de sfStage3dHlsl y solo se compilan con PIEL = 1.
#pragma once
#define SF3D_PIEL "#if PIEL\nfloat4 pl[11] : register(c20);\n" \
"float3 piel(float4 t, inout float4 n, float3 w, float4 c) {\n" \
"  float3 a = tex2D(tex, t.xy).rgb, N = normalize(n.xyz * 2.0 - 1.0039216), V = normalize(ojo.xyz - w), K = pl[0].xyz; float f0 = 1 - saturate(dot(N, V));\n" \
"  float g = n.w, te = step(0.45, g); { float3 lu = float3(0.30, 0.59, 0.11), px = ddx(w), py = ddy(w), r1 = cross(py, N), r2 = cross(N, px); float h = dot(a, lu), hx = dot(tex2D(tex, t.xy + ddx(t.xy)).rgb, lu) - h, hy = dot(tex2D(tex, t.xy + ddy(t.xy)).rgb, lu) - h, de = dot(px, r1);\n" \
"    N = normalize(abs(de) * N - sign(de) * (hx * r1 + hy * r2) * pl[1].w * lerp(1, 0.6, te) * lerp(1, 0.12, step(abs(g - 0.44), 0.015))); n.xyz = (N + 1.0039216) * 0.5; }\n"      /* relieve: las arrugas pintadas, claro = saliente, reciben la luz (tambien la de los poderes) */ \
"  float or = step(g, 0.12); a = max(a + (a - tex2Dbias(tex, float4(t.xy, 0, 3)).rgb) * lerp(pl[6].z, pl[7].x, te), 0); a = pow(max(a, 1e-4), pl[6].y);\n"      /* detalle y contraste de la pintura: piel y tela */ \
"  a = lerp(a, lerp(dot(a, float3(0.30, 0.59, 0.11)), a, pl[7].y) * pl[7].z, te); float k = saturate((dot(N, K) + pl[0].w) / (1 + pl[0].w)) * t.z, ao = lerp(1, t.w, pl[3].w), f = 1 - saturate(dot(N, V)), s = saturate(dot(N, pl[4].xyz) + 0.2) * c.x;\n" \
"  float3 L = lerp(pl[3].rgb, pl[2].rgb, N.z * 0.5 + 0.5) * ao + pl[1].rgb * k + pl[5].rgb * (s * (pl[4].w + pl[5].w * f * f) + pl[2].w * f * f * f * saturate(N.z * 0.8 + 0.1) * t.w + or * pl[7].w * saturate(0.3 - dot(N, pl[4].xyz)) * float3(1, 0.78, 0.8));\n"      /* claridad de la sala + principal + filo del sol + la oreja, que se trasluce un poco */ \
"  float sp = pow(saturate(dot(N, normalize(K + V))), 6 + 50 * g) * g * g * t.z * pl[6].x; float3 r = a * L + a * pl[1].rgb * sp;\n" \
"  float y = dot(r, float3(0.30, 0.59, 0.11)); r = lerp(y, r, pl[6].w);\n" \
"  float lz = dot(a, float3(0.30, 0.59, 0.11)), su = dot(pow(max(tex2Dbias(tex, float4(t.xy, 0, 3.5)).rgb, 1e-4), pl[6].y), float3(0.30, 0.59, 0.11)), ar = saturate(lz / max(su, 0.02) * 0.9 - 0.25);\n" \
"  float e = smoothstep(pl[10].w, 0.86, f0 * 0.65 + f * 0.35); e = saturate(e * 1.35 * saturate(0.74 + 0.40 * dot(N, pl[4].xyz)) * lerp(0.55, 1, t.w) * lerp(ar, 1, e * e) * lerp(1, 0.7, te)) * step(0.001, pl[10].r); r = lerp(r, pl[10].rgb * (0.70 + 0.45 * ar) + float3(0.12, 0.20, 0.22) * e * e * e * e, e); return lerp(r * pl[8].rgb, pl[9].rgb, pl[8].w); }\n#endif\n"      /* saturacion, tono y aire de cada animal */
#define SF3D_PIEL_USA "#if PIEL\n  a = float4(piel(t, n, w, c), 1);\n#endif\n"
#define SF3D_PIEL_VS "#if PIEL\nfloat4 hue[90] : register(c10); float4 gesto : register(c100);\n"      /* gesto: cuanto abre la oreja de este lado, la otra, y cuanto levanta la trompa */ \
"struct M { float3 p : POSITION; float4 n : NORMAL; float2 t : TEXCOORD0; float4 j : BLENDINDICES; float4 w : BLENDWEIGHT; float4 k : COLOR0; float4 a : COLOR1; };\n" \
"O manada_vs(M i) { O o; float4 q = float4(i.p, 1); int4 b = int4(i.j * 255 + 0.5) * 3; float3 p = 0, n = 0, m = i.n.xyz - 0.50196;\n" \
"  for (int h = 0; h < 4; ++h) { int e = b[h]; p += i.w[h] * float3(dot(hue[e], q), dot(hue[e + 1], q), dot(hue[e + 2], q)); n += i.w[h] * float3(dot(hue[e].xyz, m), dot(hue[e + 1].xyz, m), dot(hue[e + 2].xyz, m)); }\n" \
"  float w = cam.y + p.y, o1 = i.p.y < 0 ? gesto.x : gesto.y, o2 = gesto.z; o.p = float4((p.x - cam.x) * prj.x + med.x * w, (w * (1 - cam.w / 112) - (cam.z - p.z * (1 - 2 * giro.z)) * cam.y / 112) * (1 + med.z) + med.y * w, w * prj.y + prj.z, w);\n" \
"  o.t = float4(i.t, saturate(i.k.x + (i.k.y - i.k.x) * o1 + (i.k.z - i.k.x) * o2), saturate(i.a.x + (i.a.y - i.a.x) * o1 + (i.a.z - i.a.x) * o2)); o.n = float4(normalize(n) * 0.5 + 0.50196, i.n.w); o.w = p; o.c = float4(lerp(i.k.w, i.a.w, o2), 0, 0, 1); return o; }\n#endif\n" \
"float4 mancha_ps(float4 t : TEXCOORD0, float4 c : TEXCOORD3) : COLOR { float d = saturate(1 - length(t.xy)); return float4(0.10, 0.07, 0.06, c.a * d * d * (3 - 2 * d)); }\n"
