// SF2HD v31 STAGE 3D: "en", una malla en el sitio de cada sprite. Un grupo con "en": "tambor-golpe1" se dibuja una vez por cada OBJ de escena con ese id que el juego ensena en el cuadro
// (su columna y su altura, en el plano de los luchadores o en el que diga "en_y"). Aqui, lo que el nucleo apunta de cada uno; el sprite deja de pintarse por no estar en "se_quedan".
// Sin memoria: todo sale de la lista OBJ del cuadro. Sin el campo, la lista queda vacia y nada cambia.
#pragma once
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace sf2hd {

struct stage3d_glow { std::string id; float up = 20, force = 8, pulse = 0.25f, reach = 0, rgb[3] = { 1, 0.55f, 0.2f }; bool seated = false; float seat[3][2] = {}; };      // "fuegos": luz calida en cada sprite que empiece por id (las llamas): filas sobre su base, intensidad, cuanto tiembla, alcance (0 = el del escenario)
struct stage3d_ram { std::string id, sprite; std::uint32_t at = 0; int step = 192, count = 0, kind = -1, hurt = -1, side = -1, side_is = 0, hold = 0; float floor = 240; bool pile = false; };      // "memoria": sf2hd_stage3d_ram.h
struct stage3d_veil { std::uint32_t kinds = 0; float hw = 0, hh = 0, up = 0; };      // "en_tapa": la malla tapa la sombra que los luchadores dejan en el piso: medio ancho en columnas, medio alto y subida en filas
struct stage3d_spots_config { std::vector<std::string> ids; std::vector<stage3d_glow> glows; std::vector<stage3d_veil> veils; bool loose_off = false, pages = false;      /* pages: una region cuya pagina del mapa no se esta viendo ("pegado") no cuenta. loose_off: los trozos sueltos del 2D siguen sin pintarse aunque haya ids */ bool dyed = false; std::vector<std::string> dye; std::vector<stage3d_ram> alive; int calm = 0; };      // como mucho 32 ids distintos; dye ("tinta"): sprites que se quedan y llevan un tinte
struct stage3d_spot { std::uint32_t kinds = 0; float x = 0, foot = 0; bool flip = false; int front = 0, hurt = -1; };      // kinds: bit k = casa con ids[k]; x: columna de su centro; foot: fila de su base; front: 0 el de mas atras
struct stage3d_spots { int n = 0; stage3d_spot at[48]; };

// El id casa con el comienzo de q, entero o a partir de la barra; "nombre-{0,2}" pide el resto exacto (como en "si").
inline bool stage3d_names(const std::string &q, const std::string &id) {
	const std::size_t set = q.find('{');
	if (set != std::string::npos) { if (id.size() <= set || id.compare(0, set, q, 0, set) != 0) return false; const std::size_t n = id.size() - set;
		for (std::size_t i = set + 1; i < q.size();) { std::size_t e = q.find_first_of(",}", i); if (e == std::string::npos) e = q.size(); if (e - i == n && q.compare(i, n, id, set, n) == 0) return true; i = e + 1; } return false; }
	const std::size_t bar = id.find('/'); return id.compare(0, q.size(), q) == 0 || (bar != std::string::npos && id.compare(bar + 1, q.size(), q) == 0);
}
// Quita de la mascara de una sombra (a, de w x h pixeles, con la esquina en x0, y0; S pixeles por pixel nativo) lo que queda detras de una malla: en el 2D el sprite la tapaba.
inline void stage3d_carve(const stage3d_spots_config &c, const stage3d_spots &s, std::uint8_t *a, int x0, int y0, int w, int h, float S) {
	for (auto const &v : c.veils) for (int k = 0; k < s.n; ++k) { if (!(s.at[k].kinds & v.kinds)) continue; const float cx = s.at[k].x * S, cy = (s.at[k].foot - v.up - v.hh) * S, rx = v.hw * S, ry = v.hh * S;
		for (int y = 0; y < h; ++y) { const float q = (float(y0 + y) + 0.5f - cy) / ry, e = 1 - q * q; if (e <= 0) continue; std::uint8_t *to = a + std::size_t(y) * w;
			for (int x = 0; x < w; ++x) { const float p = (float(x0 + x) + 0.5f - cx) / rx, d = (e - p * p) * 25; if (d > 0) to[x] = d >= 1 ? 0 : std::uint8_t(float(to[x]) * (1 - d)); } } }
}
// Un sprite que ya sale como malla no se pinta, este en la carpeta 2D que este.
inline bool stage3d_taken(const stage3d_spots_config &c, const std::string &id) { for (auto const &q : c.ids) if (stage3d_names(q, id)) return true; return false; }
// Recorre los OBJ de escena del cuadro. here: cuales valen; tick: contador de cuadros (0xFF82F9); light(x, y, i, r, g, b, alcance): una luz en px HD.
template <class List, class Here, class Light> inline void stage3d_gather(const stage3d_spots_config &c, const List &all, Here here, int tick, stage3d_spots &out, Light light) {
	out.n = 0; if (c.ids.empty() && c.glows.empty()) return; int order[48];
	for (auto const &q : all) { if (!here(q)) continue; const std::string &id = q.p->id; stage3d_spot s; s.x = q.x0 + 0.5f * q.p->width; s.foot = float(q.y0 + q.p->height); s.flip = q.flip != q.p->ref_flip;
		for (std::size_t k = 0; k < c.ids.size() && k < 32; ++k) if (stage3d_names(c.ids[k], id)) s.kinds |= std::uint32_t(1) << k;
		if (s.kinds && out.n < 48) { order[out.n] = q.first; out.at[out.n++] = s; }
		for (auto const &g : c.glows) if (stage3d_names(g.id, id)) {      // dos ondas que no casan: tiembla como un fuego y da la vuelta con el contador (256 cuadros)
			const float t = float(tick) * 6.2831853f / 256, p = s.x * 0.7f, w = 1 - g.pulse * (0.5f + 0.3f * std::sin(13 * t + p) + 0.2f * std::sin(29 * t + 2 * p)); light(s.x * 4, (s.foot - g.up) * 4, g.force * w, g.rgb[0], g.rgb[1], g.rgb[2], g.reach); } }
	for (int a = 0; a < out.n; ++a) for (int b = 0; b < out.n; ++b) if (order[b] > order[a]) ++out.at[a].front;      // el juego pinta del ultimo OBJ al primero: el de numero mas bajo queda delante
}

}
#include "sf2hd_stage3d_ram.h"
