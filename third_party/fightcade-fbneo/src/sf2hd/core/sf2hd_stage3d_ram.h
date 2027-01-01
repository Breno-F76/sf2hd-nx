// SF2HD v31 STAGE 3D: "memoria", los objetos del juego (tambores, barriles) leidos de su RAM en vez de sus sprites. Solo lectura.
//  El arte 2D reconoce los dibujos que se capturaron; si el juego ensena otro (un tambor golpeado desde el otro lado, uno que se queda sin vecino) no hay sprite ni region y la malla no salia, aunque el objeto seguia ahi y chocaba.
//  "memoria": [{ "id": "bidon",                 los grupos lo piden con "en": "bidon-<numero>-<golpes><d|i>"   (d = volteado)
//                "tabla": ["ff9976", 192, 15],  primera ranura, tamano y cuantas (16 como mucho). "clase": 5 = byte +0x20 de los que valen; el numero es el byte +0x21
//                "golpes": 21,                  byte con el dano (0, 1, 2; mas = 2). Sin el campo, siempre 0
//                "lado": [84, 0],               volteado si ese byte vale eso (con "golpes", solo si esta golpeado)
//                "suelo": 240,                  fila = suelo - altura del objeto
//                "sprite": "tambor-{..}",       su dibujo 2D: mientras se mueve manda el sitio de la pantalla (va unos cuadros por detras de la RAM, como los luchadores)
//                "aguanta": 4,                  cuadros que sigue a la vista al romperse, hasta que salen los trozos (el juego lo quita antes de ensenarlos)
//                "pila": 1 }]                   el de arriba tapa al de abajo. Sin el campo, el orden del juego
//  Lo unico que recuerda son los ultimos cuadros, apuntados por el contador del juego (0xFF82F9): si el tiempo vuelve atras se borra lo que aun no ha pasado y ante un salto (cargar un estado) empieza de cero.
#pragma once
#include <algorithm>
#include <cmath>
namespace sf2hd {

struct stage3d_past { int last = -1, n = 0; float v[256];
	void note(int tick, float x, bool step) { tick &= 255; const int d = (tick - last) & 255;      // step: los cuadros que falten llevan el valor de antes; si no, van de uno a otro
		if (last < 0 || (d > 40 && d < 216)) n = 1; else if (d <= 40) { const float from = v[last]; for (int k = 1; k < d; ++k) v[(last + k) & 255] = step ? from : from + (x - from) * float(k) / float(d); n = (std::min)(200, n + d); } else n = (std::max)(1, n - (256 - d));
		v[tick] = x; last = tick; }
	float at(int back) const { return v[(last - (std::min)(back, n - 1)) & 255]; } };

// "suave": media de los ultimos len cuadros con el peso de una campana: arranca y frena sin tirones.
inline float stage3d_calm(int tick, float x, int len) { static stage3d_past h; if (len < 2) return x; h.note(tick, x, false); float s = 0, w = 0; for (int k = 0; k < len && k < 120; ++k) { const float q = 1 - std::cos(6.2831853f * (float(k) + 0.5f) / float(len)); s += q * h.at(k); w += q; } return s / w; }

// Cuanto se corre una llama para nacer de la tapa de la malla que tiene debajo.
inline void stage3d_seat(const stage3d_glow &g, const stage3d_spots &s, float x, float foot, float &dx, float &dy) { dx = dy = 0; if (!g.seated) return; int best = -1; float d = 13;
	for (int k = 0; k < s.n; ++k) { const float far_ = std::fabs(s.at[k].x - x), up = s.at[k].foot - foot; if (s.at[k].hurt >= 0 && far_ < d && up > 40 && up < 90) { d = far_; best = k; } }
	const int i = best < 0 ? 0 : (std::min)(2, s.at[best].hurt); dx = g.seat[i][0] * (best >= 0 && s.at[best].flip ? -1.0f : 1.0f); dy = g.seat[i][1]; }
inline void stage3d_seat(const stage3d_spots_config &c, const stage3d_spots &s, const std::string &id, float x, float foot, int scale, int &ox, int &oy) {
	for (auto const &g : c.glows) if (g.seated && stage3d_names(g.id, id)) { float dx, dy; stage3d_seat(g, s, x, foot, dx, dy); ox += int(std::floor(dx * float(scale) + 0.5f)); oy += int(std::floor(dy * float(scale) + 0.5f)); return; } }

// Como la de siempre, con los objetos de "memoria". ram(a): un byte; cam: columna de la camara; dy: filas que ha subido.
template <class List, class Here, class Ram, class Light> inline void stage3d_gather(const stage3d_spots_config &c, const List &all, Here here, int tick, stage3d_spots &out, Ram ram, int cam, float dy, Light light) {
	if (c.alive.empty()) { stage3d_gather(c, all, here, tick, out, light); return; }
	struct sprite { const std::string *id; float x, foot; bool flip, used; int order, of; } had[64]; int nh = 0, order[48]; bool pile[48]; out.n = 0;
	auto put = [&](const std::string &id, float x, float foot, bool flip, int first, int hurt, bool up) { std::uint32_t kinds = 0; for (std::size_t k = 0; k < c.ids.size() && k < 32; ++k) if (stage3d_names(c.ids[k], id)) kinds |= std::uint32_t(1) << k;
		if (kinds && out.n < 48) { stage3d_spot s; s.kinds = kinds; s.x = x; s.foot = foot; s.flip = flip; s.hurt = hurt; order[out.n] = first; pile[out.n] = up; out.at[out.n++] = s; } };
	for (auto const &q : all) { if (!here(q) || nh >= 64) continue; int of = -1; for (std::size_t m = 0; m < c.alive.size(); ++m) if (stage3d_names(c.alive[m].sprite, q.p->id)) of = int(m); sprite s = { &q.p->id, float(q.x0) + 0.5f * float(q.p->width), float(q.y0 + q.p->height), q.flip != q.p->ref_flip, false, q.first, of }; had[nh++] = s; }
	for (std::size_t m = 0; m < c.alive.size() && m < 2; ++m) { auto const &d = c.alive[m]; static stage3d_past past[2]; auto word = [&](std::uint32_t a) { return int(std::int16_t((unsigned(ram(a)) << 8) | unsigned(ram(a + 1)))); };
		unsigned now = 0, seen = 0; for (int k = 0; k < d.count; ++k) { const std::uint32_t a = d.at + std::uint32_t(d.step * k); if (int(ram(a + 0x20)) == d.kind) { seen |= 1u << k; if (ram(a) == 1) now |= 1u << k; } }
		past[m].note(tick, float(now), true); unsigned show = now; for (int b = 1; b <= d.hold; ++b) show |= unsigned(past[m].at(b)) & seen;
		for (int turn = 0; turn < 2; ++turn) for (int k = 0; k < d.count; ++k) { if (!(show >> k & 1)) continue; const std::uint32_t a = d.at + std::uint32_t(d.step * k); const bool moves = (now >> k & 1) && ram(a + 3) != 0 && ram(a + 3) != 4; if (moves != (turn == 1)) continue;      // primero los que estan quietos: su sitio es seguro
			const int X = word(a + 6), Y = word(a + 10); if (X - cam < -96 || X - cam > 480 || Y < 8 || Y > 420) continue;
			const int hurt = d.hurt >= 0 ? (std::min)(2, int(ram(a + std::uint32_t(d.hurt)) & 15)) : 0; bool flip = d.side >= 0 && int(ram(a + std::uint32_t(d.side))) == d.side_is && (d.hurt < 0 || hurt > 0); float x = float(X - cam), foot = d.floor - float(Y) + dy; int first = 1000 + k;
			if (moves) { int best = -1; float far_ = 48; for (int j = 0; j < nh; ++j) { if (had[j].of != int(m) || had[j].used || std::fabs(had[j].foot - foot) > 48) continue; const float e = std::fabs(had[j].x - x); if (e < far_) { far_ = e; best = j; } } if (best >= 0) { had[best].used = true; x = had[best].x; foot = had[best].foot; if (d.hurt < 0 || hurt > 0) flip = had[best].flip; first = had[best].order; } }
			for (int j = 0; j < nh; ++j) if (had[j].of == int(m) && std::fabs(had[j].x - x) < (d.pile ? 40.0f : 8.0f) && std::fabs(had[j].foot - foot) < (d.pile ? 40.0f : 8.0f)) had[j].used = true;
			const int sub = int(ram(a + 0x21)); std::string id = d.id + "-"; if (sub > 9) id += char('0' + sub / 10 % 10); id += char('0' + sub % 10); id += '-'; id += char('0' + hurt); id += flip ? 'd' : 'i'; put(id, x, foot, flip, first, hurt, d.pile); } }
	for (int j = 0; j < nh; ++j) if (!had[j].used) put(*had[j].id, had[j].x, had[j].foot, had[j].flip, had[j].order, -1, false);
	for (int a = 0; a < out.n; ++a) for (int b = 0; b < out.n; ++b) if (pile[a] == pile[b] && (pile[a] ? out.at[b].foot > out.at[a].foot + 8 : order[b] > order[a])) ++out.at[a].front;
	for (int j = 0; j < nh; ++j) for (auto const &g : c.glows) if (stage3d_names(g.id, *had[j].id)) { float dx, dy_; stage3d_seat(g, out, had[j].x, had[j].foot, dx, dy_);
		const float t = float(tick) * 6.2831853f / 256, p = had[j].x * 0.7f, w = 1 - g.pulse * (0.5f + 0.3f * std::sin(13 * t + p) + 0.2f * std::sin(29 * t + 2 * p)); light((had[j].x + dx) * 4, (had[j].foot + dy_ - g.up) * 4, g.force * w, g.rgb[0], g.rgb[1], g.rgb[2], g.reach); }
}

}
