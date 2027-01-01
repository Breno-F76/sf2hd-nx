// SF2HD v31 STAGE 3D: algo largo y blando que se desliza por un camino cerrado (la serpiente de un arbol). Lo incluye sf2hd_stage3d_gpu.h.
//  - La malla guarda el cuerpo ESTIRADO: x = a lo largo (0 = cuello, + = cabeza, - = cola), y = costado, z = lomo. Sus grupos llevan "sigue": cuerpo, lengua o sombra.
//  - El archivo del bloque "sigue" trae el camino (punto de apoyo, normal y lomo de cada muestra) y la luz que hay en cada sitio (muestras del camino x angulos).
//  - Donde va la cabeza sale SOLO del tiempo del cuadro (stage3d_frame::time): aqui no se recuerda nada. Si falta algo, estos grupos no se dibujan y lo demas sigue igual.
#pragma once
#include <cmath>
#include <cstring>

struct SfFollowV { float x, y, z; }; static inline SfFollowV operator+(SfFollowV a, SfFollowV b) { SfFollowV c = { a.x + b.x, a.y + b.y, a.z + b.z }; return c; } static inline SfFollowV operator-(SfFollowV a, SfFollowV b) { SfFollowV c = { a.x - b.x, a.y - b.y, a.z - b.z }; return c; } static inline SfFollowV operator*(SfFollowV a, float k) { SfFollowV c = { a.x * k, a.y * k, a.z * k }; return c; }
static inline float SfFollowDot(SfFollowV a, SfFollowV b) { return a.x * b.x + a.y * b.y + a.z * b.z; } static inline SfFollowV SfFollowCross(SfFollowV a, SfFollowV b) { SfFollowV c = { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; return c; } static inline SfFollowV SfFollowUnit(SfFollowV a) { return a * (1 / sqrtf(max(1e-12f, SfFollowDot(a, a)))); }
struct SfFollowKnot { SfFollowV c, t, d, s, n, p, b; float r, k; };      // eje del cuerpo, avance, lomo, costado; normal, apoyo y costado de la corteza; radio y cuanto crece al respirar
struct SfFollowRest { float p[3]; unsigned char n[4]; float uv[4]; unsigned char c[4]; int part; };      // 40 bytes de la malla + de que parte es
enum { SFFO_KNOTS = 160 };
struct SfFollow { std::vector<SfFollowRest> rest; std::vector<SfFollowV> p, n, d; std::vector<float> light; int nlight = 0, nang = 0; float length = 0, time = -1e9f; std::vector<int> first; IDirect3DVertexBuffer9* vb = NULL; IDirect3DIndexBuffer9* ib = NULL; SfFollowKnot k[SFFO_KNOTS]; };
static SfFollow sfFollow;

static float SfFollowRamp(float x, const float* xs, const float* ys, int n) { if (x <= xs[0]) return ys[0]; for (int i = 1; i < n; ++i) if (x < xs[i]) return ys[i - 1] + (ys[i] - ys[i - 1]) * (x - xs[i - 1]) / (xs[i] - xs[i - 1]); return ys[n - 1]; }
static float SfFollowEase(float x) { x = min(1.0f, max(0.0f, x)); return x * x * (3 - 2 * x); }
static void SfFollowFree() { SfFollow& o = sfFollow; RELEASE(o.vb) RELEASE(o.ib) o.rest.clear(); o.p.clear(); o.n.clear(); o.d.clear(); o.light.clear(); o.first.clear(); o.time = -1e9f; }

// Lee el camino y aparta del archivo de la malla los vertices de sus grupos. false = no se dibujan.
static bool SfFollowInit(const Sf2hdStage3d& def, const std::vector<unsigned char>& mesh, const std::vector<unsigned char>& path)
{
	SfFollow& o = sfFollow; SfFollowFree(); if (!def.body.on) return false; unsigned hd[4]; if (path.size() < 20) return false; memcpy(hd, path.data(), 16); memcpy(&o.length, &path[16], 4); const size_t np = hd[1], nl = hd[2], na = hd[3];
	if (hd[0] != 0x47495353 || np < 16 || np > 4096 || nl < 2 || nl > 1024 || na < 4 || na > 64 || !(o.length > def.body.length) || path.size() < 20 + np * 36 + nl * na * 12) return false;      // "SSIG"
	const float* f = (const float*)&path[20]; for (size_t i = 0; i < np; ++i) { const SfFollowV* v = (const SfFollowV*)(f + i * 9); o.p.push_back(v[0]); o.n.push_back(v[1]); o.d.push_back(v[2]); } o.light.assign(f + np * 9, f + np * 9 + nl * na * 3); o.nlight = int(nl); o.nang = int(na);
	unsigned mh[8]; memcpy(mh, mesh.data(), 32); const unsigned char* v0 = &mesh[32]; const unsigned short* i0 = (const unsigned short*)&mesh[32 + size_t(mh[2]) * 40]; std::vector<int> to(mh[2], -1); std::vector<unsigned short> idx;
	for (auto const& q : def.groups) { o.first.push_back(int(idx.size())); if (q.part) for (unsigned k = 0; k < q.count; ++k) { const unsigned v = i0[q.first + k]; if (to[v] < 0) { SfFollowRest r; memcpy(&r, v0 + size_t(v) * 40, 40); r.part = q.part; to[v] = int(o.rest.size()); o.rest.push_back(r); } idx.push_back((unsigned short)to[v]); } }
	void* p = NULL; if (o.rest.empty() || FAILED(pD3DDevice->CreateVertexBuffer(UINT(o.rest.size() * 40), D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, 0, D3DPOOL_DEFAULT, &o.vb, NULL)) || FAILED(pD3DDevice->CreateIndexBuffer(UINT(idx.size() * 2), D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT, &o.ib, NULL)) || FAILED(o.ib->Lock(0, 0, &p, 0))) { SfFollowFree(); return false; }
	memcpy(p, idx.data(), idx.size() * 2); o.ib->Unlock(); return true;
}
static SfFollowV SfFollowAt(const std::vector<SfFollowV>& a, float s, float whole) { const int n = int(a.size()); float x = s / whole; x = (x - floorf(x)) * n; int i = int(x); const float f = x - i; i %= n; return a[i] * (1 - f) + a[(i + 1) % n] * f; }
static float SfFollowRadius(const Sf2hdStage3dBody& b, float back) { return b.radius * SfFollowRamp(back / b.length, b.thick_at, b.thick, b.nthick); }

// Segundos -> donde va la cabeza y que gesto hace. Los tramos que avanzan arrancan y frenan en 1,6 s; en las pausas la cabeza se separa, mira y saca la lengua.
static void SfFollowState(const Sf2hdStage3dBody& b, float t, float whole, float* head, float* lift, float* sway, float* tongue)
{
	float total = 0, go = 0; for (auto const& l : b.legs) { total += l.secs; go += l.go; } t = fmodf(t + b.offset, total); if (t < 0) t += total; float s = b.start * whole; *lift = *sway = *tongue = 0;
	for (auto const& l : b.legs) { const float step = go > 0 ? l.go * whole / go : 0; if (t >= l.secs && &l != &b.legs.back()) { t -= l.secs; s += step; continue; }
		if (l.go > 0) { const float a = min(1.6f, l.secs / 2) / l.secs, v = 1 / (1 - a), u = min(1.0f, t / l.secs); auto edge = [&](float q) { q = min(1.0f, q / a); return v * a * q * q * q * (1 - q / 2); }; s += step * (u < a ? edge(u) : u > 1 - a ? 1 - edge(1 - u) : v * (u - a / 2)); }
		else { const float h = SfFollowEase(t / 1.3f) * SfFollowEase((l.secs - t) / 1.3f); *lift = l.lift * h; *sway = l.sway * h * sinf((t - 0.6f) * 6.2831853f / 3.4f); for (float x : l.tongue) *tongue = max(*tongue, SfFollowEase((t - x) / 0.09f) * SfFollowEase((x + 0.46f - t) / 0.09f)); }
		break; }
	*head = s;
}
// Cuanto mira a la pantalla en el segundo t (0..1): solo en las pausas con "mira".
static float SfFollowLook(const Sf2hdStage3dBody& b, float t)
{
	float total = 0; for (auto const& l : b.legs) total += l.secs; t = fmodf(t + b.offset, total); if (t < 0) t += total;
	for (auto const& l : b.legs) { if (t < l.secs) return l.look[1] > 0 ? SfFollowEase((t - l.look[0]) / b.look_turn) * SfFollowEase((l.look[0] + 2 * b.look_turn + l.look[1] - t) / b.look_turn) : 0; t -= l.secs; }
	return 0;
}
// Dobla el final del cuello para que el morro apunte a b.look_to: cada nudo gira un poco mas que el anterior alrededor del mismo eje, y el largo no cambia. El cuello va un poco por detras de la cabeza.
static void SfFollowTurn(const Sf2hdStage3dBody& b, float time, float step)
{
	const float now = SfFollowLook(b, time), late = SfFollowLook(b, time - 0.22f); if (now <= 0 && late <= 0) return;
	SfFollowKnot* k = sfFollow.k; const int K = SFFO_KNOTS; auto rot = [](SfFollowV v, SfFollowV a, float q) { const float c = cosf(q), s = sinf(q); return v * c + SfFollowCross(a, v) * s + a * (SfFollowDot(a, v) * (1 - c)); };
	const SfFollowV front = SfFollowUnit(k[K - 1].c - k[K - 5].c); SfFollowV to = { b.look_to[0], b.look_to[1], b.look_to[2] }; to = SfFollowUnit(to); SfFollowV axis = SfFollowCross(front, to); const float sn = sqrtf(SfFollowDot(axis, axis)); if (sn < 0.02f) return; axis = axis * (1 / sn); const float turn = atan2f(sn, SfFollowDot(front, to));
	const SfFollowV top = rot(SfFollowUnit(k[K - 1].d - front * SfFollowDot(k[K - 1].d, front)), axis, turn), z = { 0, 0, 1 }, up = SfFollowUnit(z - to * to.z); const float roll = b.look_level * atan2f(SfFollowDot(SfFollowCross(top, up), to), SfFollowDot(top, up));      // lo que falta para que el lomo quede arriba
	SfFollowV old = k[0].c, at = old;
	for (int i = 1; i < K; ++i) { const float x = -b.length + i * step; const SfFollowV seg = k[i].c - old; old = k[i].c; auto much = [&](float q) { const float w = SfFollowEase(1 + q / b.look_neck); return w * (late + (now - late) * w); }; const float g = much(x), h = much(x - step / 2);
		at = g > 0 ? at + rot(seg, axis, turn * h) : old; k[i].c = at; if (g > 0) { const SfFollowV t = SfFollowUnit(seg); k[i].d = rot(rot(SfFollowUnit(k[i].d - t * SfFollowDot(k[i].d, t)), axis, turn * g), rot(t, axis, turn * g), roll * g); } }
}
static void SfFollowBend(const Sf2hdStage3d& def, float time)
{
	SfFollow& o = sfFollow; const Sf2hdStage3dBody& b = def.body; float head, lift, sway, tongue; SfFollowState(b, time, o.length, &head, &lift, &sway, &tongue); const float puff = 0.022f * sinf(time * 6.2831853f / 4.4f), flat = b.flat, step = (b.length + b.stiff) / (SFFO_KNOTS - 1); const int K = SFFO_KNOTS;
	static const float px[5] = { 0, 0.15f, 0.4f, 0.7f, 1 }, py[5] = { 0, 0.6f, 1, 0.5f, 0 }, ux[3] = { 0, 14, 45 }, uy[3] = { 2.6f, 1.6f, 0 };
	for (int i = 0; i < K; ++i) { SfFollowKnot& k = o.k[i]; const float x = -b.length + i * step, back = max(0.0f, -x); k.p = SfFollowAt(o.p, head + x, o.length); k.n = SfFollowUnit(SfFollowAt(o.n, head + x, o.length)); k.d = SfFollowAt(o.d, head + x, o.length); k.k = 1 + puff * SfFollowRamp(-x / b.length, px, py, 5); k.r = SfFollowRadius(b, back) * k.k; }
	auto along = [&](auto get, int i) { const int a = max(0, i - 1), z = min(K - 1, i + 1); return SfFollowUnit(get(o.k[z]) - get(o.k[a])); };
	for (int i = 0; i < K; ++i) { SfFollowKnot& k = o.k[i]; k.b = SfFollowCross(along([](const SfFollowKnot& q) { return q.p; }, i), k.n); }
	for (int i = 0; i < K; ++i) { SfFollowKnot& k = o.k[i]; const float x = -b.length + i * step, up = SfFollowRamp(-x, ux, uy, 3), u = max(0.0f, 1 + x / b.neck), g = u * u * (1.6f - 0.6f * min(u, 1.4f)), rise = SfFollowEase((x + b.neck) / (b.neck * 0.72f)) * (1 - 0.55f * SfFollowEase((x + b.neck * 0.30f) / (b.neck * 0.45f)));
		k.p = k.p + k.b * (b.wave[0] * sinf(6.2831853f * (x / b.wave[1] + fmodf(time / b.wave[2], 1.0f))) * SfFollowEase((-x - 10) / 80) * (1 - 0.5f * SfFollowEase((-x / b.length - 0.7f) / 0.3f)));      // una onda lenta que va de la cabeza a la cola, tambien en las pausas
		k.c = k.p + k.n * (k.r * flat * 0.90f + up + lift * g) + k.b * (sway * g); k.c.z += lift * b.arch * rise; }      // el cuello se despega un poco de la corteza; en las pausas se levanta en curva
	SfFollowTurn(b, time, step);
	for (int i = 0; i < K; ++i) { SfFollowKnot& k = o.k[i]; k.t = along([](const SfFollowKnot& q) { return q.c; }, i); k.d = SfFollowUnit(k.d - k.t * SfFollowDot(k.d, k.t)); k.s = SfFollowCross(k.t, k.d); }
	void* out = NULL; if (FAILED(o.vb->Lock(0, 0, &out, D3DLOCK_DISCARD))) return; unsigned char* w = (unsigned char*)out; const float whole = o.length; const int L = o.nlight, A = o.nang; SfFollowV wet = { b.wet[0], b.wet[1], b.wet[2] }; wet = SfFollowUnit(wet);
	for (auto const& r : o.rest) { float x = r.p[0], y = r.p[1], z = r.p[2]; if (r.part == 2) { x -= 11 * (1 - tongue); { const float d = max(0.0f, x - b.head); z -= SfFollowLook(b, time) * 0.045f * d * d; } if (tongue > 0.5f) z += sinf(time * 21) * 0.10f * max(0.0f, x - b.head); }
		const float xx = min(x, b.stiff), u = max(0.0f, min(float(K) - 1.001f, (xx + b.length) / step)); const int i = int(u); const float f = u - i; const SfFollowKnot &a = o.k[i], &c = o.k[i + 1]; auto mix = [&](const SfFollowV& p, const SfFollowV& q) { return p * (1 - f) + q * f; }; const SfFollowV n = SfFollowUnit(mix(a.n, c.n)); SfFollowV pos, nn; float col[3] = { 1, 1, 1 };
		float shine[2] = { r.uv[2], r.uv[3] }, seen = 1;
		if (r.part == 3) { const SfFollowV bb = mix(a.b, c.b); pos = mix(a.p, c.p) + bb * ((y * b.shade[0] - bb.z * b.shade[1]) * SfFollowRadius(b, max(0.0f, -xx))) + n * (1.2f + 0.8f * (1 - fabsf(y))); memcpy(w, &pos, 12); memcpy(w + 12, r.n, 4); }
		else { const SfFollowV t = SfFollowUnit(mix(a.t, c.t)), d = SfFollowUnit(mix(a.d, c.d)), s = SfFollowUnit(mix(a.s, c.s)); SfFollowV q = (d * z + s * y) * (a.k * (1 - f) + c.k * f); const float fl = x <= 0 ? flat : x >= 8 ? 1 : flat + (1 - flat) * x / 8; q = q - n * (SfFollowDot(q, n) * (1 - fl)); pos = mix(a.c, c.c) + t * (x - xx) + q;
			nn = SfFollowUnit(t * (r.n[2] / 127.5f - 1) + s * (r.n[1] / 127.5f - 1) + d * (r.n[0] / 127.5f - 1)); const SfFollowV bb = mix(a.b, c.b);      // D3DCOLOR: b, g, r, a
			float la = atan2f(SfFollowDot(nn, bb), SfFollowDot(nn, n)) / 6.2831853f, lp = (head + xx) / whole; la = (la - floorf(la)) * A; lp = (lp - floorf(lp)) * L; const int j = int(la) % A, m = int(lp) % L; const float fa = la - int(la), fp = lp - int(lp); const float *q0 = &o.light[(size_t(m) * A + j) * 3], *q1 = &o.light[(size_t(m) * A + (j + 1) % A) * 3], *q2 = &o.light[(size_t((m + 1) % L) * A + j) * 3], *q3 = &o.light[(size_t((m + 1) % L) * A + (j + 1) % A) * 3];
			float light = 0; for (int e = 0; e < 3; ++e) { const float v = (q0[e] * (1 - fa) + q1[e] * fa) * (1 - fp) + (q2[e] * (1 - fa) + q3[e] * fa) * fp; light = max(light, v); col[e] = min(1.0f, max(0.0f, v * (0.86f + 0.14f * nn.z))); } seen = min(1.0f, max(0.0f, (max(col[0], max(col[1], col[2])) - 0.15f) / 0.6f));
			if (b.shiny) { SfFollowV h = wet - t * SfFollowDot(t, wet); const float l = sqrtf(SfFollowDot(h, h)), w3 = l * l * SfFollowEase((light - 0.36f) / 0.42f) * (r.c[3] / 255.0f); h = h * (1 / max(1e-6f, l)); SfFollowV side = SfFollowCross(t, h); if (side.y < 0) side = side * -1; shine[0] = SfFollowDot(nn, side) * w3; shine[1] = SfFollowDot(nn, h) * w3; }      // raya de reflejo: angulo entre la piel y la direccion que refleja el cielo, alrededor del cuerpo (seno y coseno), por su fuerza
			const unsigned char en[4] = { (unsigned char)((nn.z + 1) * 127.5f + 0.5f), (unsigned char)((nn.y + 1) * 127.5f + 0.5f), (unsigned char)((nn.x + 1) * 127.5f + 0.5f), r.n[3] }; memcpy(w, &pos, 12); memcpy(w + 12, en, 4); }
		memcpy(w + 16, r.uv, 8); memcpy(w + 24, shine, 8); const unsigned char ec[4] = { (unsigned char)(col[2] * 255 + 0.5f), (unsigned char)(col[1] * 255 + 0.5f), (unsigned char)(col[0] * 255 + 0.5f), (unsigned char)(r.c[3] * seen + 0.5f) }; memcpy(w + 32, ec, 4); memset(w + 36, 0, 4); w += 40; }
	o.vb->Unlock(); o.time = time;
}
// Pinta uno de sus grupos (el resto del estado ya esta puesto) y deja la malla normal como estaba.
static bool SfFollowDraw(const Sf2hdStage3d& def, size_t group, float time, IDirect3DVertexBuffer9* vb, IDirect3DIndexBuffer9* ib)
{
	SfFollow& o = sfFollow; if (!o.vb || !o.ib) return true; if (time != o.time) SfFollowBend(def, time); const bool shade = def.groups[group].part == 3; const float bias = -0.0013f; DWORD dw; memcpy(&dw, &bias, 4); if (shade) pD3DDevice->SetRenderState(D3DRS_DEPTHBIAS, dw); pD3DDevice->SetStreamSource(0, o.vb, 0, 40); pD3DDevice->SetIndices(o.ib);
	const bool ok = SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, UINT(o.rest.size()), o.first[group], def.groups[group].count / 3)); if (shade) pD3DDevice->SetRenderState(D3DRS_DEPTHBIAS, 0); pD3DDevice->SetStreamSource(0, vb, 0, 40); pD3DDevice->SetIndices(ib); return ok;
}
