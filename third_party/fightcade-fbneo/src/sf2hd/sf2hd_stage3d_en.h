// SF2HD v31 STAGE 3D: "en", una malla en el sitio de cada sprite (core/sf2hd_stage3d_en.h). Aqui, los campos del grupo, su lectura (con SF2HD_EN_LEE) y el dibujo (con SF2HD_EN_PINTA).
//  "en": "id" o ["id", ...]     se dibuja una vez por cada sprite de escena con ese id, en su columna y su altura. La malla va alrededor del origen, con la base en Z = 0 y el centro del sprite en X = 0
//  "en_y": 0                    distancia a la que esta (0 = plano de los luchadores). La malla se dibuja a su tamano en ese sitio
//  "en_sube": 0                 filas que se levanta la malla sobre la base del sprite
//  "en_piso": 1                 sombra o reflejo: sigue solo la columna, se queda en el suelo y se borra al subir el sprite ("en_alto": altura a la que queda la mitad, 40)
//  "en_rueda": r                gira en el plano XZ alrededor de (0, r) lo que ha rodado: el angulo sale de su columna en este cuadro. "en_paso": grados fijos de mas
//  "en_vira": grados            la malla se vira de lado sobre su eje vertical (con "en_espejo", al reves en los volteados): un barril que rueda ensena algo de costado
//  "en_col": 128, "en_fila": 200   en vez de "en": un sitio fijo (columna del centro y fila de la base), para lo que en el 2D es una region; se combina con "si"
//  "en_columnas": [160, 208]  solo los que tengan el centro entre esas columnas (el segundo no cuenta): para repartir varias pinturas del mismo dibujo
//  "en_espejo": 1               si el juego voltea el sprite, la malla tambien. 2: solo cambia de lado "en_vira" (para una malla de revolucion con su luz pintada, que no debe voltearse)
//  "en_capa": 0.06              separacion en profundidad entre sprites, sin que cambie lo que se ve: el que el juego pinta delante tapa a los demas. "en_antes": lo mismo, fijo, para ponerse por delante de lo que esta en su sitio
//  "en_tapa": [33, 25, 2.2]     tapa la sombra que los luchadores dejan en el piso: elipse de medio ancho (columnas) y medio alto (filas), subida esas filas sobre la base del sprite
#ifndef SF2HD_STAGE3D_EN_H
#define SF2HD_STAGE3D_EN_H
struct Sf2hdStage3dAt { unsigned kinds = 0; float y = 0, up = 0, half = 40, wheel = 0, step = 0, layer = 0.06f, before = 0, turn = 0, col = 0, row = 0, from = -1e9f, to = 1e9f; bool floor = false, fixed = false; int mirror = 0; };
#endif
#ifdef SF2HD_EN_LEE
#undef SF2HD_EN_LEE
inline bool Sf2hdStage3dAtScene(const sf2hd::json::value& doc, sf2hd::stage3d_config& c)      // de la escena: "fuegos" y "tinta"
{
	if (auto a = doc.get("fuegos")) for (auto const& t : a->items) { sf2hd::stage3d_glow g; g.id = JsonText(t.get("en")); g.up = float(JsonNum(t.get("alto"), g.up)); g.force = float(JsonNum(t.get("fuerza"), g.force)); g.pulse = float(JsonNum(t.get("tiembla"), g.pulse)); g.reach = float(JsonNum(t.get("alcance"), 0)); if (auto v = t.get("color")) for (size_t i = 0; i < 3 && i < v->items.size(); ++i) g.rgb[i] = float(JsonNum(&v->items[i], 1)); if (g.id.empty()) return false; c.spots.glows.push_back(g); }
	if (auto a = doc.get("tinta")) { if (auto v = a->get("ids")) for (auto const& t : v->items) if (!JsonText(&t).empty()) c.spots.dye.push_back(JsonText(&t)); if (auto v = a->get("color")) for (size_t i = 0; i < 3 && i < v->items.size(); ++i) c.rest[i] = float((std::max)(0.0, JsonNum(&v->items[i], 1))); c.spots.dyed = !c.spots.dye.empty(); }
	{ size_t i = 0; if (auto a = doc.get("fuegos")) for (auto const& t : a->items) { auto& g = c.spots.glows[c.spots.glows.size() - a->items.size() + i++]; if (auto v = t.get("tapa")) { g.seated = true; for (size_t k = 0; k < 3; ++k) if (k < v->items.size() && v->items[k].items.size() == 2) for (int j = 0; j < 2; ++j) g.seat[k][j] = float(JsonNum(&v->items[k].items[j], 0)); } } }
	if (auto k = doc.get("mira")) c.spots.calm = int(JsonNum(k->get("suave"), 0));
	if (auto a = doc.get("memoria")) for (auto const& t : a->items) { sf2hd::stage3d_ram m; m.id = JsonText(t.get("id")); m.sprite = JsonText(t.get("sprite")); auto r = t.get("tabla"); if (m.id.empty() || m.sprite.empty() || !r || r->items.size() != 3) return false;
		m.at = std::uint32_t(strtoul(JsonText(&r->items[0]).c_str(), NULL, 16)); m.step = int(JsonNum(&r->items[1], 0)); m.count = int(JsonNum(&r->items[2], 0)); auto n = [&](const char* w, int d) { return int(JsonNum(t.get(w), d)); }; m.kind = n("clase", -1); m.hurt = n("golpes", -1); m.floor = float(n("suelo", 240)); m.hold = n("aguanta", 0); m.pile = n("pila", 0) != 0;
		if (auto v = t.get("lado")) if (v->items.size() == 2) { m.side = int(JsonNum(&v->items[0], -1)); m.side_is = int(JsonNum(&v->items[1], 0)); }
		if (m.at < 0xff0000 || m.step < 48 || m.count < 1 || m.count > 16 || m.at + m.step * m.count > 0xffffff || m.hurt >= m.step || m.side >= m.step || m.hold < 0 || m.hold > 30 || c.spots.alive.size() == 2) return false; c.spots.alive.push_back(m); }
	return true;
}
inline bool Sf2hdStage3dAtGroup(const sf2hd::json::value& g, sf2hd::stage3d_config& c, Sf2hdStage3dAt& q)      // del grupo
{
	auto e = g.get("en"); q.fixed = g.get("en_col") != NULL; if (!e && !q.fixed) return true; auto one = [&](const std::string& s) { if (s.empty()) return; size_t k = 0; while (k < c.spots.ids.size() && c.spots.ids[k] != s) ++k; if (k == c.spots.ids.size()) c.spots.ids.push_back(s); if (k < 32) q.kinds |= 1u << k; };
	if (!e) {} else if (e->type == sf2hd::json::value::array_k) { for (auto const& t : e->items) one(JsonText(&t)); } else one(JsonText(e)); auto n = [&](const char* k, float d) { return float(JsonNum(g.get(k), d)); };
	q.y = n("en_y", 0); q.turn = n("en_vira", 0); q.col = n("en_col", 0); q.row = n("en_fila", 200); if (auto v = g.get("en_columnas")) if (v->items.size() == 2) { q.from = float(JsonNum(&v->items[0], q.from)); q.to = float(JsonNum(&v->items[1], q.to)); } q.up = n("en_sube", 0); q.half = (std::max)(1.0f, n("en_alto", 40)); q.wheel = n("en_rueda", 0); q.step = n("en_paso", 0); q.layer = n("en_capa", 0.06f); q.before = n("en_antes", 0); q.floor = n("en_piso", 0) != 0; q.mirror = int(n("en_espejo", 0));
	if (auto v = g.get("en_tapa")) if (v->items.size() >= 2) { sf2hd::stage3d_veil t; t.kinds = q.kinds; t.hw = float(JsonNum(&v->items[0], 0)); t.hh = float(JsonNum(&v->items[1], 0)); t.up = v->items.size() > 2 ? float(JsonNum(&v->items[2], 0)) : 0; if (t.hw > 0 && t.hh > 0) c.spots.veils.push_back(t); }
	return (q.kinds != 0) != q.fixed && c.spots.ids.size() <= 32;
}
#endif
#ifdef SF2HD_EN_PINTA
#undef SF2HD_EN_PINTA
static bool SfEnAny(const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f) { for (int k = 0; k < f.spots.n; ++k) if (f.spots.at[k].kinds & q.at.kinds) return true; return false; }
// d: el escenario; cx0: la camara; cx: la camara con la "mira"; half: constante c3 (se devuelve como estaba)
static bool SfEnDraw(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f, float cx0, float cx, const float* half, int nvert)
{
	auto const& a = q.at; const float s = d.D / (d.D + a.y); bool ok = true, faded = false;
	for (int k = 0; k < (a.fixed ? 1 : f.spots.n) && ok; ++k) { sf2hd::stage3d_spot p; if (a.fixed) { p.x = a.col; p.foot = a.row + f.dy; } else { p = f.spots.at[k]; if (!(p.kinds & a.kinds) || p.x < a.from || p.x >= a.to) continue; }
		// con la "mira" tambien queda en su columna exacta, como los luchadores y los golpes: (cx - cx0) * (1 - 1 / s) quita lo que se correria por estar mas atras
		const float X = cx0 + (p.x - 192) * 7 / 9 / s + (cx - cx0) * (1 - 1 / s), Z = d.HC - (p.foot - a.up - d.H - f.dy) / s, turn = a.wheel > 0 ? (cx0 + (p.x - 192) * 7 / 9 / s) / a.wheel + a.step * 0.0174533f : 0, c = cosf(turn), n = sinf(turn), h = a.floor && Z > 0 ? 1 / (1 + (Z / a.half) * (Z / a.half)) : 1, m = a.mirror && p.flip ? -1.0f : 1.0f, w = 0.55f + 0.45f * h;
		float r[12] = { c, 0, n, 0, 0, 1, 0, 0, -n, 0, c, a.floor ? 0 : Z }; if (a.wheel > 0) { r[3] -= n * a.wheel; r[11] += a.wheel - c * a.wheel; }
		if (a.mirror == 1 && a.wheel <= 0) { r[0] *= m; r[2] *= m; r[3] *= m; } if (a.turn != 0) { const float v = a.turn * m * 0.0174533f, cv = cosf(v), sv = sinf(v); for (int j = 0; j < 4; ++j) { const float x = r[j], y = r[4 + j]; r[j] = cv * x - sv * y; r[4 + j] = sv * x + cv * y; } }
		r[3] += X; r[7] += a.y; if (a.floor) { r[0] *= w; r[5] *= w; }
		if (!a.floor) { const float e = 1 / (1 + a.before + a.layer * p.front), eye[3] = { cx, -d.D, d.HC }; for (int i = 0; i < 3; ++i) { for (int j = 0; j < 4; ++j) r[i * 4 + j] *= e; r[i * 4 + 3] += eye[i] * (1 - e); } }      // hacia el ojo y mas chico: en pantalla sale igual, pero delante
		if (a.floor) { const float v[4] = { half[0], half[1], half[2], 1 - h }; pD3DDevice->SetVertexShaderConstantF(3, v, 1); faded = true; }
		pD3DDevice->SetVertexShaderConstantF(4, r, 3); ok = SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, nvert, q.first, q.count / 3)); }
	if (faded) pD3DDevice->SetVertexShaderConstantF(3, half, 1); return ok;
}
#endif
