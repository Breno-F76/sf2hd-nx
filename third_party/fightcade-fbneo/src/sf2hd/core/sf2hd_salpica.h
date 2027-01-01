// SF2HD v31 SALPICADURAS: gotas y onda cuando un pie pisa un charco del escenario en 3D (al andar, al caer de un salto, al caer derribado).
// SOLO PRESENTACION. Dos partes:
//  - apuntar_pies(): el anfitrion la llama en CADA cuadro emulado, tambien en los que el rollback recalcula. Guarda en una casilla por cuadro de juego
//    (contador 0xFF82F9, 256 casillas) donde esta cada jugador y que hace. Al volver atras las casillas se reescriben; solo lee la RAM.
//  - pisadas(): funcion pura de esas casillas hacia atras desde el cuadro presentado: que apoyos hubo y hace cuantos cuadros. Sin reloj ni azar propios.
#pragma once
#include "sf2hd_fx.h"
#include "sf2hd_pasos.h"
#include "sf2hd_stage3d.h"

namespace sf2hd { namespace fx {

struct huella { bool hay = false; std::int16_t x[2] = {}, y[2] = {}; std::uint8_t st[2] = {}, f4[2] = {}, cara[2] = {}; std::uint32_t anim[2] = {}; };
struct huellas { huella h[256]; std::uint8_t F = 0; bool hay = false; };
template <class R8> void apuntar_pies(R8 &&r8, huellas &N) {
	auto r16 = [&](std::uint32_t a) { return (int(r8(a)) << 8) | int(r8(a + 1)); }; const std::uint8_t F = std::uint8_t(r8(0xff82f9u)); const int salto = std::int8_t(F - N.F);
	if (!N.hay || salto > 1 || salto < -40) for (auto &q : N.h) q.hay = false;      // otro momento de la partida
	N.F = F; N.hay = true; huella &q = N.h[F]; q.hay = true;
	for (int j = 0; j < 2; ++j) { const std::uint32_t b = j ? 0xff86beu : 0xff83beu; q.x[j] = std::int16_t(r16(b + 6)); q.y[j] = std::int16_t(r16(b + 0x0a)); q.st[j] = std::uint8_t(r8(b + 3)); q.f4[j] = std::uint8_t(r8(b + 4)); q.cara[j] = std::uint8_t(r8(b + 0x12));
		q.anim[j] = (std::uint32_t(r8(b + 0x1b)) << 16) | std::uint32_t(r16(b + 0x1c)); }
}
enum { PIS_PASO = 0, PIS_SALTO, PIS_CAIDA };
struct pisada { double x, edad, fuerza; int tipo; std::uint32_t semilla; };      // x = x de mundo (px nativos)
// F = contador del cuadro de RAM; lag = cuadros que el dibujo va por detras. Las mas recientes primero.
inline int pisadas(const huellas &N, int F, int lag, int dura, pisada *o, int max) {
	int n = 0; for (int k = 0; k <= dura && n < max; ++k) { const std::uint8_t e = std::uint8_t(F - lag - k); const huella &a = N.h[e], &b = N.h[std::uint8_t(e - 1)]; if (!a.hay || !b.hay) break;
		for (int j = 0; j < 2 && n < max; ++j) { pisada q; q.edad = k; q.semilla = detail::H(0x5A1Bu, std::uint32_t(j), std::uint32_t(e), std::uint32_t(std::uint16_t(a.x[j]))); const double c = a.cara[j] ? 1 : -1;
			if (b.y[j] > 40 && a.y[j] <= 40) { const bool cae = a.st[j] == 14 || b.st[j] == 14; q.x = a.x[j]; q.tipo = cae ? PIS_CAIDA : PIS_SALTO; q.fuerza = cae ? 1.35 : 1.0; o[n++] = q; continue; }
			if (a.y[j] > 40 || a.st[j] != 0 || a.f4[j] != 2) continue; bool sabe = false; q.tipo = PIS_PASO; q.fuerza = 0.62;
			for (auto const &p : PASOS) { const std::uint32_t d = a.anim[j] - p.first; if (d >= std::uint32_t(p.n) * 24 || d % 24) continue; sabe = true; if (a.anim[j] == b.anim[j]) break;
				for (int i = 0; i < p.k && n < max; ++i) if (int(d / 24) == p.a[i].reg) { q.x = a.x[j] + c * p.a[i].dx / 4.0; o[n++] = q; } break; }
			if (!sabe && e % 24 == 0) { q.x = a.x[j] + c * 20; o[n++] = q; } } }      // caminata sin tabla: un apoyo cada 24 cuadros
	return n; }

// Ondas para el agua (sf2hd_stage3d_gpu.h) y gotas (primitivas de impacto). cam = camara presentada (x pantalla = x mundo - cam), G = linea de plantas (px HD)
inline double x_escena(const stage3d_config &c, double wx) { return (wx - c.center - 192) * 7 / 9; }
inline void ondas(const huellas &N, int F, int lag, const stage3d_config &c, stage3d_frame &f) {
	pisada p[24]; const int n = pisadas(N, F, lag, 34, p, 24); for (int k = 0; k < n && f.nrings < 6; ++k) { const double x = x_escena(c, p[k].x); if (c.depth_at(float(x)) < 0.05f) continue;
		const double t = p[k].edad, v = std::max(0.0, 1.0 - t / 35.0); stage3d_ring &r = f.rings[f.nrings++]; r.x = float(x); r.y = 0; r.r = float(1.5 + (p[k].tipo == PIS_PASO ? 13.0 : 21.0) * (1.0 - std::exp(-t / 14.0))); r.f = float(c.splash * p[k].fuerza * v * v); } }
inline void gotas(const huellas &N, int F, int lag, const stage3d_config &c, double cam, double G, frame &out) {
	using namespace detail; if (c.splash <= 0) return; builder B(out); pisada p[24]; const int n = pisadas(N, F, lag, 26, p, 24); const rgb col = L(206, 222, 232);
	for (int k = 0; k < n; ++k) { const pisada &q = p[k]; const double prof = c.depth_at(float(x_escena(c, q.x))); if (prof < 0.05) continue;
		const double X = 4 * (q.x - cam), Y = G + 5, ag = std::min(1.0, 0.45 + prof), fz = std::min(1.6, double(q.fuerza * c.splash)); const int m = int((q.tipo == PIS_PASO ? 18 : q.tipo == PIS_SALTO ? 46 : 62) * ag);
		for (int i = 0; i < m; ++i) { const double lado = U(q.semilla, i, 0) < 0.5 ? -1 : 1, abre = U(q.semilla, i, 1), sube = U(q.semilla, i, 2), g = 0.52, vy = (q.tipo == PIS_PASO ? 2.4 : 3.8) + (q.tipo == PIS_PASO ? 5.2 : 6.4) * sube * sube * fz, vx = lado * (0.8 + (q.tipo == PIS_PASO ? 4.4 : 6.4) * abre * fz);
			const double x0 = X + lado * (q.tipo == PIS_PASO ? 16 : 40) * (0.3 + 0.7 * U(q.semilla, i, 3)), y0 = Y + 10 * (U(q.semilla, i, 4) - 0.5), t = q.edad - 2.0 * U(q.semilla, i, 5), dura = 2 * vy / g; if (t < 0 || t > dura) continue;
			const double x = x0 + vx * t, y = y0 - vy * t + 0.5 * g * t * t, wy = -vy + g * t, r = (q.tipo == PIS_PASO ? 1.7 : 2.2) + (q.tipo == PIS_PASO ? 1.5 : 2.4) * U(q.semilla, i, 6) * U(q.semilla, i, 7), v = std::min(1.0, (dura - t) / 4.0);
			B.pack(x, y, x - vx * 0.55, y - wy * 0.55, r * 1.12, col, 0.74 * v, Y + 40, true, 0.10, 0.04); } } }

} }
