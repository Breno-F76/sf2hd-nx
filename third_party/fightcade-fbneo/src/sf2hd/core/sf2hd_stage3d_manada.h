// SF2HD v31 STAGE 3D: animales con huesos (los elefantes de Dhalsim). Solo cuentas: ni tarjeta ni juego. Lo usan el adaptador (sf2hd_stage3d_load.h) y la prueba.
//  - El archivo (elefantes.bin, lo escribe exp2.py) trae esqueleto, postura base de cada animal, gestos muestreados a 30 por segundo, agenda de cada uno y mallas.
//  - La postura es funcion del segundo de round, del numero de animal y de cuando levanto la trompa el juego. Sin rand() ni reloj del PC: con el mismo
//    cuadro sale siempre la misma, tambien al rebobinar en linea o repetir una partida.
//  - Canales de un hueso: rx, ry (+ = arriba), rz en grados; tx, ty, tz; sy, sz (escala propia, no se hereda). La postura es una SUMA de capas.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace sf2hd {

struct manada {
	enum { MAXB = 32, MAXA = 8, CH = 8, TROMPA = 8 };
	struct v3 { double x, y, z; };
	struct m3 { double a[3][3]; };
	struct clip { int nch = 0, rows = 0; double dur = 0; std::vector<int> ch; std::vector<float> tab; };
	struct turn { float t; int clip; float amp, speed; };
	struct animal { float base[MAXB][CH], up[TROMPA][CH]; float ear_near = 1, ear_far = 1, ear_far_up = 1, react = 0.4f, breath = 5, breath_at = 0, p1[8], p2[8]; float w0 = 0; std::vector<float> weight; std::vector<turn> turns; int v0 = 0, nv = 0, i0 = 0, ni = 0; };
	struct change { double t; bool up; };      // el juego levanta (o baja) la trompa de este animal en el segundo t
	int nb = 0, na = 0, nverts = 0, nidx = 0, react = -1; double hz = 30, cycle = 400;
	int parent[MAXB]; v3 pos[MAXB], tip, back_to[2]; double rad[TROMPA]; enum { CADERA, PECHO, CABEZA, MANDIBULA, TROMPA1, OREJA_D, OREJA_I, BORLA_D, BORLA_I, SUP_D, SUP_I, TRAS_D, TRAS_I, NIX }; int ix[NIX];
	float shout[MAXB][CH]; std::vector<clip> clips; std::vector<animal> who; std::vector<unsigned char> verts; std::vector<std::uint16_t> idx;

	static v3 add(v3 a, v3 b) { v3 c = { a.x + b.x, a.y + b.y, a.z + b.z }; return c; }
	static v3 sub(v3 a, v3 b) { v3 c = { a.x - b.x, a.y - b.y, a.z - b.z }; return c; }
	static v3 mul(v3 a, double k) { v3 c = { a.x * k, a.y * k, a.z * k }; return c; }
	static double len(v3 a) { return std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }
	static v3 rot(const m3 &m, v3 v) { v3 c = { m.a[0][0] * v.x + m.a[0][1] * v.y + m.a[0][2] * v.z, m.a[1][0] * v.x + m.a[1][1] * v.y + m.a[1][2] * v.z, m.a[2][0] * v.x + m.a[2][1] * v.y + m.a[2][2] * v.z }; return c; }
	static m3 mm(const m3 &p, const m3 &q) { m3 r; for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) r.a[i][j] = p.a[i][0] * q.a[0][j] + p.a[i][1] * q.a[1][j] + p.a[i][2] * q.a[2][j]; return r; }
	static m3 euler(double rx, double ry, double rz)
	{
		const double D = 3.14159265358979323846 / 180, a = rx * D, b = -ry * D, c = rz * D, ca = std::cos(a), sa = std::sin(a), cb = std::cos(b), sb = std::sin(b), cc = std::cos(c), sc = std::sin(c);
		m3 r = { { { cc * cb, cc * sb * sa - sc * ca, cc * sb * ca + sc * sa }, { sc * cb, sc * sb * sa + cc * ca, sc * sb * ca - cc * sa }, { -sb, cb * sa, cb * ca } } }; return r;
	}
	static m3 toward(v3 a, v3 b)      // giro minimo que lleva a en b
	{
		a = mul(a, 1 / len(a)); b = mul(b, 1 / len(b)); const v3 v = { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; const double c = a.x * b.x + a.y * b.y + a.z * b.z, k = 1 / (1 + c);
		const m3 K = { { { 0, -v.z, v.y }, { v.z, 0, -v.x }, { -v.y, v.x, 0 } } }, KK = mm(K, K); m3 r; for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) r.a[i][j] = (i == j) + K.a[i][j] + KK.a[i][j] * k; return r;
	}
	static double sm(double t) { t = t < 0 ? 0 : t > 1 ? 1 : t; return t * t * t * (t * (6 * t - 15) + 10); }

	bool load(const std::vector<unsigned char> &f)
	{
		size_t at = 0; bool ok = true; auto take = [&](void *to, size_t n) { if (!ok || n > f.size() - at) { ok = false; std::memset(to, 0, n); return; } std::memcpy(to, f.data() + at, n); at += n; };
		auto i32 = [&]() { std::int32_t v; take(&v, 4); return int(v); }; auto f32 = [&]() { float v; take(&v, 4); return double(v); }; auto vec = [&]() { v3 v; v.x = f32(); v.y = f32(); v.z = f32(); return v; };
		if (i32() != 0x41444e4d || i32() != 1) return false; nb = i32(); na = i32(); const int nc = i32(); nverts = i32(); nidx = i32(); hz = f32(); cycle = f32(); f32();      // "MNDA"
		if (!ok || nb < 1 || nb > MAXB - 2 || na < 1 || na > MAXA || nc < 1 || nc > 256 || nverts < 1 || nverts > 65535 || nidx < 3 || nidx % 3 || nidx > 400000 || !(hz > 0) || !(cycle > 20)) return false;
		for (int i = 0; i < nb; ++i) { parent[i] = i32(); if (parent[i] >= i || (parent[i] < 0 && i)) return false; } for (int i = 0; i < nb; ++i) pos[i] = vec(); tip = vec(); for (double &r : rad) r = f32(); for (int &k : ix) { k = i32(); if (k < 0 || k >= nb) return false; } back_to[0] = vec(); back_to[1] = vec();
		if (ix[TROMPA1] + TROMPA > nb || ix[OREJA_D] + 1 >= nb || ix[OREJA_I] + 1 >= nb || ix[SUP_D] + 2 >= nb || ix[SUP_I] + 2 >= nb) return false; std::memset(shout, 0, sizeof shout); take(shout, size_t(nb) * CH * 4); react = i32(); clips.assign(nc, clip());
		for (clip &c : clips) { c.nch = i32(); c.rows = i32(); c.dur = f32(); if (!ok || c.nch < 1 || c.nch > 256 || c.rows < 2 || c.rows > 100000) return false; for (int i = 0; i < c.nch; ++i) { const int h = i32(), q = i32(); if (h < 0 || h >= nb || q < 0 || q >= CH) return false; c.ch.push_back(h * CH + q); } c.tab.resize(size_t(c.nch) * c.rows); take(c.tab.data(), c.tab.size() * 4); }
		who.assign(na, animal());
		for (animal &a : who) { std::memset(a.base, 0, sizeof a.base); take(a.base, size_t(nb) * CH * 4); take(a.up, sizeof a.up); a.ear_near = float(f32()); a.ear_far = float(f32()); a.ear_far_up = float(f32()); a.react = float(f32()); a.breath = float(f32()); a.breath_at = float(f32()); take(a.p1, 32); take(a.p2, 32);
			int n = i32(); if (!ok || n < 1 || n > 10000 || !(a.breath > 0)) return false; a.w0 = float(f32()); a.weight.resize(size_t(n) * 2); take(a.weight.data(), a.weight.size() * 4);
			n = i32(); if (!ok || n < 0 || n > 100000) return false; for (int i = 0; i < n; ++i) { turn t; t.t = float(f32()); t.clip = int(f32()); t.amp = float(f32()); t.speed = float(f32()); if (t.clip < 0 || t.clip >= nc || !(t.speed > 0)) return false; a.turns.push_back(t); }
			a.v0 = i32(); a.nv = i32(); a.i0 = i32(); a.ni = i32(); if (a.v0 < 0 || a.nv < 1 || a.v0 + a.nv > nverts || a.i0 < 0 || a.ni < 3 || a.ni % 3 || a.i0 + a.ni > nidx) return false; }
		verts.resize(size_t(nverts) * 40); take(verts.data(), verts.size()); idx.resize(nidx); take(idx.data(), idx.size() * 2); if (!ok || react < 0 || react >= nc) return false;
		for (animal const &a : who) for (int i = 0; i < a.ni; ++i) if (idx[a.i0 + i] < a.v0 || idx[a.i0 + i] >= a.v0 + a.nv) return false;
		return true;
	}

	void play(const clip &c, double t, double amp, double speed, double C[][CH]) const { const double u = t * speed * hz; if (u <= 0 || u >= c.rows - 1) return; const int i = int(u); const double f = u - i; const float *p = &c.tab[size_t(i) * c.nch], *q = p + c.nch; for (int j = 0; j < c.nch; ++j) (&C[0][0])[c.ch[j]] += (p[j] * (1 - f) + q[j] * f) * amp; }
	// Cuanto esta arriba (0..1). limit: segundos como mucho desde que sube (la boca, lo que dura el sonido).
	static double raised(const std::vector<change> &s, double t, double down, double rise, double limit = 1e9)
	{
		double w = 0; for (size_t i = 0; i < s.size() && s[i].t <= t; ++i) { if (!s[i].up) continue; const double end = (std::min)(i + 1 < s.size() ? s[i + 1].t : 1e9, s[i].t + limit), c = sm((t - s[i].t) / rise) * (1 - sm((t - end) / down)); w = 1 - (1 - w) * (1 - c); } return w;
	}
	static double drift(const animal &a, int k, double t, double p) { const double T = 6.28318530717958647692; return std::sin(T * (t / p + a.p1[k])) * 0.6 + std::sin(T * (t / (p * 1.618) + a.p2[k])) * 0.4; }

	// Canales de un animal. t: segundo de su agenda; game: segundos que faltan de t para el tiempo de las senales. head: solo hace falta pecho y cabeza (para la borla).
	void channels(int e, double t, double game, const std::vector<change> *sig, bool head, double C[MAXB][CH]) const
	{
		const animal &a = who[e]; const std::vector<change> &s = sig[e]; const double g = t + game; double X[MAXB][CH] = {}, Gt[TROMPA] = {}, G = 0, Go = 0; const int tr = ix[TROMPA1], od = ix[OREJA_D], oi = ix[OREJA_I], hd = ix[CABEZA], pe = ix[PECHO], ca = ix[CADERA], md = ix[MANDIBULA];
		for (int i = 0; i < nb; ++i) for (int c = 0; c < CH; ++c) C[i][c] = a.base[i][c];
		const bool any = !s.empty(); if (any) { G = raised(s, g, 1.5, 0.62); if (!head) { for (int i = 0; i < TROMPA; ++i) Gt[i] = raised(s, g - 0.04 * i, 1.5, 0.62); Go = raised(s, g - 0.06, 1.5, 0.62); } }
		size_t lo = 0, hi = a.turns.size(); while (lo < hi) { const size_t m = (lo + hi) / 2; if (a.turns[m].t < t - 14) lo = m + 1; else hi = m; }
		for (; lo < a.turns.size() && a.turns[lo].t <= t; ++lo) { turn const &q = a.turns[lo]; if ((t - q.t) * q.speed < clips[q.clip].dur) play(clips[q.clip], t - q.t, q.amp, q.speed, X); }
		for (int c = 0; c < CH; ++c) { for (int i = 0; i < TROMPA; ++i) X[tr + i][c] *= 1 - Gt[i]; X[hd][c] *= 1 - 0.8 * G; for (int i = 0; i < 2; ++i) { X[od + i][c] *= 1 - Go; X[oi + i][c] *= 1 - Go; } X[md][c] *= 1 - G; }
		if (!any || G <= 0) for (int k = 0; k < na; ++k) if (k != e) for (change const &q : sig[k]) if (q.up && g - q.t < 8) play(clips[react], g - q.t - a.react, 1, 1, X);      // los demas se dan cuenta
		for (int c = 0; c < CH; ++c) for (int i = 0; i < 2; ++i) { X[od + i][c] *= a.ear_near; X[oi + i][c] *= a.ear_far; }
		for (int i = 0; i < nb; ++i) for (int c = 0; c < CH; ++c) C[i][c] += X[i][c];
		double w = a.w0; for (size_t i = 0; i < a.weight.size() && a.weight[i] < t; i += 2) w += (a.weight[i + 1] - w) * sm((t - a.weight[i]) / 2.6);      // reparto del peso
		C[ca][4] += 1.5 * w; C[ca][0] += 0.9 * w; C[pe][4] += 0.5 * w; C[pe][0] += 0.35 * w; C[hd][0] -= 0.9 * w;
		double u = t / a.breath + a.breath_at; u -= std::floor(u); const double b = (u < 0.42 ? sm(u / 0.42) : 1 - sm((u - 0.42) / 0.5)) - 0.5; C[pe][6] += 0.024 * b; C[ca][6] += 0.020 * b; C[pe][7] += 0.007 * b; C[pe][5] += 0.35 * b; C[hd][1] += 0.5 * b;
		C[hd][1] += 0.9 * drift(a, 3, t, 7.1); C[hd][2] += 1.4 * drift(a, 4, t, 9.3);
		if (!head) { for (int i = 0; i < TROMPA; ++i) { C[tr + i][1] += (1.5 + 0.45 * i) * drift(a, 1, t - 0.16 * i, 5.3) * (1 - 0.7 * Gt[i]); C[tr + i][0] += (0.7 + 0.12 * i) * drift(a, 2, t - 0.18 * i, 6.7) * (1 - 0.6 * Gt[i]); }
			for (int k = 0; k < 2; ++k) { const int h = k ? oi : od; const double q = k ? 1 : -1; C[h][2] += q * 2.2 * drift(a, 5 + k, t, 5.9 + k); C[h + 1][2] += q * 2.0 * drift(a, 5 + k, t - 0.35, 5.9 + k); } }
		if (G > 0 || Gt[7] > 0) { const double B = head ? 0 : raised(s, g, 0.45, 0.30, 1.0), jaw = G > 0 ? 0.3 + 0.7 * B / (std::max)(G, 1e-6) : 0, T = 6.28318530717958647692;      // la boca va con el sonido; la trompa sigue arriba mientras el original la tiene arriba
			for (int c = 0; c < CH; ++c) { for (int i = 0; i < TROMPA; ++i) C[tr + i][c] += Gt[i] * a.up[i][c]; for (int h = 0; h < nb; ++h) if (h < tr || h >= tr + TROMPA) C[h][c] += (h == od || h == od + 1 ? Go : h == oi || h == oi + 1 ? Go * a.ear_far_up : h == md ? G * jaw : G) * shout[h][c]; }
			static const double shake[TROMPA] = { 0.2, 0.3, 0.5, 0.7, 0.9, 1.2, 1.6, 2 }; for (int i = 0; i < TROMPA; ++i) C[tr + i][1] += Gt[i] * Gt[i] * shake[i] * std::sin(T * (6.4 * t - i * 0.09)); C[hd][1] += G * G * 0.35 * std::sin(T * 6.4 * t); C[md][1] += G * G * 1.4 * std::sin(T * (6.4 * t + 0.2)); }
		for (int k = 0; k < 2; ++k) { double &z = C[k ? oi : od][2]; const double q = k ? -1 : 1, o = q * z; if (o > 38) z = q * (38 + 8 * std::tanh((o - 38) / 8)); }      // dos gestos sumados no cruzan la oreja con la borla
	}
	// Lo mismo con la borla, que cuelga: respuesta amortiguada al giro de la cabeza en el ultimo segundo y medio.
	void complete(int e, double t, double game, const std::vector<change> *sig, double C[MAXB][CH]) const
	{
		channels(e, t, game, sig, false, C); const double w = 6.28318530717958647692 * 1.15, z = 0.17, wd = w * std::sqrt(1 - z * z); double sum = 0, g[3] = {}, H[MAXB][CH];
		for (int i = 0; i < 32; ++i) { const double T = i * 0.05, h = std::exp(-z * w * T) * std::sin(wd * T); sum += h; if (h == 0) continue; channels(e, t - T, game, sig, true, H); g[0] -= h * H[ix[CABEZA]][0]; g[1] -= h * H[ix[CABEZA]][1]; g[2] -= h * H[ix[PECHO]][0]; }
		for (double &x : g) x /= sum; for (int k = 0; k < 2; ++k) { const double o = (k ? -1 : 1) * C[ix[k ? OREJA_I : OREJA_D]][2]; double *b = C[ix[k ? BORLA_I : BORLA_D]]; b[1] += g[1] + 14 * sm((o - 8) / 30); b[0] += g[0] + g[2]; }
	}
	// Canales -> matrices de piel (3 filas de 4 por hueso: de la malla en reposo a su sitio). Las patas se resuelven para que el pie no patine.
	void matrices(const double C[MAXB][CH], double out[MAXB][3][4], v3 *joints = nullptr) const
	{
		m3 R[MAXB]; v3 P[MAXB]; double sy[MAXB], sz[MAXB]; bool ik[MAXB] = {}; for (int k = 0; k < 2; ++k) { const int s = ix[k ? SUP_I : SUP_D]; ik[s] = ik[s + 1] = ik[s + 2] = ik[ix[k ? TRAS_I : TRAS_D]] = true; }
		for (int h = 0; h < nb; ++h) { sy[h] = 1 + C[h][6]; sz[h] = 1 + C[h][7]; if (ik[h]) continue; const int q = parent[h]; const m3 r = euler(C[h][0], C[h][1], C[h][2]); const v3 t = { C[h][3], C[h][4], C[h][5] }; if (q < 0) { R[h] = r; P[h] = add(pos[h], t); } else { R[h] = mm(R[q], r); P[h] = add(P[q], rot(R[q], add(sub(pos[h], pos[q]), t))); } }
		{ const int a = ix[TROMPA1]; double sum = 0; for (int i = 0; i < TROMPA; ++i) { const double z = (i < TROMPA - 1 ? P[a + i + 1].z : add(P[a + i], rot(R[a + i], sub(tip, pos[a + i]))).z) - rad[i]; sum += std::exp(-z / 1.2); }
			const double zl = -1.2 * std::log(sum), e = 1.2 * std::log1p(std::exp((0.6 - zl) / 1.2)), f = (std::max)(1 - e / (P[a].z - zl), 0.75); const v3 b = P[a]; for (int i = 0; i < TROMPA; ++i) { P[a + i] = add(b, mul(sub(P[a + i], b), f)); sz[a + i] *= f; } }      // no atraviesa el suelo: se encoge lo justo
		for (int k = 0; k < 2; ++k) { const int a = ix[k ? SUP_I : SUP_D], b = a + 1, p = a + 2, q = parent[a]; const v3 ta = { C[a][3], C[a][4], C[a][5] }, tp = { C[p][3], C[p][4], C[p][5] }, H = add(P[q], rot(R[q], add(sub(pos[a], pos[q]), ta))), K = add(pos[p], tp); R[p] = euler(C[p][0], C[p][1], C[p][2]); P[p] = K;
			double l1 = len(sub(pos[b], pos[a])), l2 = len(sub(pos[p], pos[b])); const v3 d = sub(K, H); const double L = len(d), f = l1 + l2 - L, e = (L + 0.02 + (f > 0 ? f * f / (f + 1.5) : 0)) / (l1 + l2);      // recta como una columna: lo poco que sube o baja el cuerpo lo absorbe el largo; la rodilla solo dobla si el pie se levanta
			l1 *= e; l2 *= e; const v3 u = mul(d, 1 / L); const double cs = (std::min)(1.0, (std::max)(-1.0, (l1 * l1 + L * L - l2 * l2) / (2 * l1 * L))); v3 n = { 1 - u.x * u.x, -u.y * u.x, -u.z * u.x }; n = mul(n, 1 / len(n)); const v3 B = add(H, add(mul(u, l1 * cs), mul(n, l1 * std::sqrt(1 - cs * cs))));
			R[a] = toward(sub(pos[b], pos[a]), sub(B, H)); P[a] = H; R[b] = toward(sub(pos[p], pos[b]), sub(K, B)); P[b] = B; sz[a] = sz[b] = e; }
		for (int k = 0; k < 2; ++k) { const int h = ix[k ? TRAS_I : TRAS_D], q = parent[h]; const v3 H = add(P[q], rot(R[q], sub(pos[h], pos[q]))), rest = sub(back_to[k], pos[h]), now = sub(back_to[k], H); R[h] = toward(rest, now); P[h] = H; sz[h] = len(now) / len(rest); }
		for (int h = 0; h < nb; ++h) { const double s[3] = { 1, sy[h], sz[h] }; double t[3] = { P[h].x, P[h].y, P[h].z }; const double q[3] = { pos[h].x, pos[h].y, pos[h].z }; for (int i = 0; i < 3; ++i) { for (int j = 0; j < 3; ++j) { out[h][i][j] = R[h].a[i][j] * s[j]; t[i] -= out[h][i][j] * q[j]; } out[h][i][3] = t[i]; } if (joints) joints[h] = P[h]; }
		if (joints) joints[nb] = add(P[ix[TROMPA1] + TROMPA - 1], rot(R[ix[TROMPA1] + TROMPA - 1], sub(tip, pos[ix[TROMPA1] + TROMPA - 1])));
	}
	// Postura de un animal en el segundo `game` del round. start: donde empieza su agenda en este round (la agenda da la vuelta cada `cycle` segundos, fundiendo los ultimos 4).
	void pose(int e, double game, double start, const std::vector<change> *sig, double C[MAXB][CH]) const
	{
		double t = std::fmod(game + start, cycle); if (t < 0) t += cycle; complete(e, t, game - t, sig, C); const double k = sm((t - (cycle - 4)) / 4); if (k <= 0) return;
		double D[MAXB][CH]; complete(e, t - cycle, game - t + cycle, sig, D); for (int i = 0; i < nb; ++i) for (int c = 0; c < CH; ++c) C[i][c] += (D[i][c] - C[i][c]) * k;
	}
	// Numero 0..1 repetible a partir de unos bytes (el mismo de los guiones de Python).
	static double hash(const int *k, int n) { std::uint32_t h = 2166136261u; for (int i = 0; i < n; ++i) { h = (h ^ std::uint32_t(k[i])) * 16777619u; h ^= h >> 15; } h *= 2246822519u; h ^= h >> 13; h *= 3266489917u; h ^= h >> 16; return h / 4294967296.0; }
};

}
