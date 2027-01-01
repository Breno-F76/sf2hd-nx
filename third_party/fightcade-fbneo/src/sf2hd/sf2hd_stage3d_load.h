// SF2HD v31 STAGE 3D: lado del adaptador (lo incluye sf2hd_fbneo.cpp dentro de su espacio anonimo). Lee sf2hd/stage3d/*/escena.json al arrancar (solo
// texto), decide cual quiere la pelea vigente y le dice al nucleo si su version 2D hace falta. stage_3d=0 en sf2hd.ini: nada de esto existe.
#pragma once

#define SF2HD_MAR_LEE
#include "sf2hd_stage3d_mar.h"
#undef SF2HD_MAR_LEE
#define SF2HD_VAIVEN_LEE
#include "sf2hd_stage3d_vaiven.h"
#undef SF2HD_VAIVEN_LEE
#define SF2HD_EN_LEE
#include "sf2hd_stage3d_en.h"
#define SF2HD_AUTO_LEE
#include "sf2hd_stage3d_auto.h"
#undef SF2HD_AUTO_LEE
#define SF2HD_AUTO_VIVE
#include "sf2hd_stage3d_auto.h"
#undef SF2HD_AUTO_VIVE
std::vector<Sf2hdStage3d> Stage3ds; Sf2hdStage3dHerdPose Stage3dHerdPose; std::shared_ptr<sf2hd::manada> Stage3dHerdData; int nStage3dWant = -1, nStage3dReady = -1, nStage3dSamples = 4, nStage3dFine = 1; sf2hd::stage3d_frame Stage3dFrame; bool bStage3dShown = false;

void Stage3dBody(const sf2hd::json::value& s, Sf2hdStage3dBody& b)      // bloque "sigue"; si algo no cuadra se queda apagado y esos grupos no se dibujan
{
	b.file = JsonText(s.get("archivo")); auto one = [&](const char* k, float& v) { v = float(JsonNum(s.get(k), v)); }; one("largo", b.length); one("radio", b.radius); one("aplanado", b.flat); one("rigido", b.stiff); one("cabeza", b.head); one("origen", b.start); one("empieza", b.offset); one("cuello", b.neck); one("arco", b.arch);
	auto some = [&](const sf2hd::json::value* a, float* v, size_t n) { if (a) for (size_t i = 0; i < n && i < a->items.size(); ++i) v[i] = float(JsonNum(&a->items[i], v[i])); }; some(s.get("onda"), b.wave, 3); some(s.get("sombra"), b.shade, 2); some(s.get("brillo"), b.gloss, 20); b.shiny = b.gloss[2] > 0 && b.gloss[4] > 0 && b.gloss[9] > 0; if (!(b.wave[1] > 0 && b.wave[2] > 0)) b.wave[0] = 0, b.wave[1] = b.wave[2] = 1; if (b.neck <= 0) b.neck = 62;
	if (auto a = s.get("mojado")) for (size_t i = 0; i < 3 && i < a->items.size(); ++i) b.wet[i] = float(JsonNum(&a->items[i], 0));
	if (auto a = s.get("grosor")) { b.nthick = 0; for (auto const& t : a->items) if (t.items.size() == 2 && b.nthick < 16) { b.thick_at[b.nthick] = float(JsonNum(&t.items[0], 0)); b.thick[b.nthick++] = float(JsonNum(&t.items[1], 1)); } }
	if (auto m = s.get("mirada")) { b.look_turn = max(0.1f, float(JsonNum(m->get("gira"), b.look_turn))); b.look_neck = max(10.0f, float(JsonNum(m->get("cuello"), b.look_neck))); b.look_level = float(JsonNum(m->get("endereza"), b.look_level)); some(m->get("hacia"), b.look_to, 3); }
	float go = 0; if (auto a = s.get("tramos")) for (auto const& t : a->items) { Sf2hdStage3dLeg l; l.go = float(JsonNum(t.get("avanza"), 0)); l.secs = float(JsonNum(t.get("segundos"), 0)); l.lift = float(JsonNum(t.get("separa"), 10)); l.sway = float(JsonNum(t.get("vaiven"), 3)); if (auto m = t.get("mira")) if (m->items.size() == 2 && l.go == 0) for (int i = 0; i < 2; ++i) l.look[i] = float(JsonNum(&m->items[i], 0)); if (auto e = t.get("lengua")) for (auto const& v : e->items) l.tongue.push_back(float(JsonNum(&v, 0))); if (l.secs <= 0 || l.go < 0) return; go += l.go; b.legs.push_back(l); }
	b.on = !b.file.empty() && b.length > 0 && b.radius > 0 && b.nthick > 0 && !b.legs.empty() && go > 0;
}
void Stage3dHerd(const sf2hd::json::value& s, Sf2hdStage3dHerd& h)      // bloque "manada"
{
	using sf2hd::json::value; auto hex = [](const value* v) { return unsigned(strtoul(JsonText(v).c_str(), NULL, 16)); }; auto some = [&](const value* a, float* v, size_t n) { if (a) for (size_t i = 0; i < n && i < a->items.size(); ++i) v[i] = float(JsonNum(&a->items[i], v[i])); }; auto list = [&](const value* a, std::vector<unsigned>& to) { if (a) for (auto const& e : a->items) to.push_back(hex(&e)); };
	h.file = JsonText(s.get("archivo")); list(s.get("semilla"), h.seed); h.spot = float(JsonNum(s.get("sombra_trompa"), 0)); if (auto f = s.get("sombra_patas")) { h.foot = float(JsonNum(f->get("fuerza"), 0)); h.foot_r = float(JsonNum(f->get("radio"), 22)); some(f->get("atras_d"), h.hind[0], 2); some(f->get("atras_i"), h.hind[1], 2); } if (auto l = s.get("luz")) { static const char* const name[9] = { "principal", "principal_color", "cielo", "suelo", "sol", "sol_color", "pintura", "tela", "contra" }; for (int i = 0; i < 9; ++i) some(l->get(name[i]), h.light[i], 4); }
	if (auto w = s.get("animales")) for (auto const& e : w->items) { Sf2hdStage3dAnimal a; some(e.get("sitio"), a.at, 3); a.scale = float(JsonNum(e.get("escala"), 1)); a.shift = float(JsonNum(e.get("centro"), 0)); a.mirror = JsonNum(e.get("espejo"), 0) != 0; some(e.get("tono"), a.tone, 8); a.card = hex(e.get("ficha")); if (a.card && (a.card < 0xff0000 || a.card > 0xffffe0)) a.card = 0;
		if (auto c = e.get("barrito")) { a.cry = int(JsonNum(c->get("estado"), -1)); list(c->get("arriba"), a.cry_up); } if (auto c = e.get("final")) { if (auto q = c->get("estados")) for (size_t i = 0; i < 2 && i < q->items.size(); ++i) a.over[i] = int(JsonNum(&q->items[i], -1)); list(c->get("arriba"), a.over_up); list(c->get("antes"), a.over_soon); a.soon = int(JsonNum(c->get("cuadros"), 0)); } h.who.push_back(a); }
	h.on = !h.file.empty() && !h.who.empty() && h.who.size() <= 8;
}
void Stage3dRain(const sf2hd::json::value& s, Sf2hdStage3d& o)      // bloque "lluvia"
{
	using sf2hd::json::value; auto& u = o.rain; auto one = [&](const char* k, float& v) { v = float(JsonNum(s.get(k), v)); }; auto some = [&](const value* a, float* v, size_t n) { if (a) for (size_t i = 0; i < n && i < a->items.size(); ++i) v[i] = float(JsonNum(&a->items[i], v[i])); };
	const int round = int(JsonNum(s.get("round"), 2)); o.core.rain_round = round > 0 ? round - 1 : -2; u.tex = int(JsonNum(s.get("textura"), -1)); u.on = u.tex >= 0 && u.tex < int(o.files.size()); if (!u.on) { o.core.rain_round = -1; return; }
	one("cantidad", u.amount); one("inclinacion", u.slant); one("velocidad", u.speed); one("mojado", u.wet); one("salpicaduras", u.splash); one("niebla", u.fog); one("rayo", u.flash); one("luchadores", u.body); some(s.get("color_gota"), u.drop, 3);
	if (auto t = s.get("tinte")) { some(t->get("solido"), u.solid, 3); some(t->get("piso"), u.floor, 3); some(t->get("cielo"), u.sky, 3); some(t->get("nubes"), u.cloud, 3); }
	some(s.get("luna"), u.moon, 3); one("luna_alcance", u.moon_radius); one("bruma_luna", u.halo); one("bruma_radio", u.halo_radius); one("brillo", u.shine); some(s.get("color_brillo"), u.gloss, 3); some(s.get("color_lampara"), u.lamp, 3); one("reflejo_lampara", u.streak);
	some(s.get("color_niebla"), u.mist, 3); some(s.get("niebla_filas"), u.fog_rows, 2); one("niebla_desde", u.fog_from); some(s.get("rayo_sitio"), u.flash_at, 3); one("rayo_radio", u.flash_radius); some(s.get("color_rayo"), u.flash_color, 3); { float m[3] = { 0, 0, 0.9f }; some(s.get("nubes_extra"), m, 3); u.more_time = m[0]; u.more_up = m[1]; u.more_dense = m[2]; }
	if (auto a = s.get("lamparas")) for (auto const& t : a->items) if (t.items.size() == 4 && u.lamps.size() < 4) { float v[4] = {}; some(&t, v, 4); Sf2hdStage3dRain::Lamp l = { { v[0], v[1], v[2] }, (std::max)(1.0f, v[3]) }; u.lamps.push_back(l); }
	if (auto a = s.get("hilos")) for (auto const& t : a->items) if (t.items.size() >= 4 && u.threads.size() < 64) { float v[5] = { 0, 0, 0, 0, 1 }; some(&t, v, 5); Sf2hdStage3dRain::Thread l = { v[0], v[1], v[2], v[3], v[4] }; u.threads.push_back(l); }
	if (auto a = s.get("crestas")) for (auto const& t : a->items) if (t.items.size() >= 6 && u.crests.size() < 256) { float v[9] = { 0, 0, 0, 0, 0, 0, 1, 0, 0 }; some(&t, v, 9); Sf2hdStage3dRain::Crest c = { { v[0], v[1], v[2] }, { v[3], v[4], v[5] }, 0, v[7], v[8] }; float l = 0; for (int k = 0; k < 3; ++k) l += (v[k + 3] - v[k]) * (v[k + 3] - v[k]); c.length = v[6] * sqrtf(l) * o.D / (o.D + 0.5f * (v[1] + v[4])); if (c.length > 0) u.crests.push_back(c); }      // septimo numero: cuantas mas; octavo y noveno: alto y fuerza de la cortina de rebote
	if (auto q = s.get("sonido")) { u.loop = JsonText(q->get("bucle")); if (!u.loop.empty()) u.loop = o.dir + u.loop; u.loop_seconds = JsonNum(q->get("bucle_segundos"), 0); u.loop_volume = float(JsonNum(q->get("volumen"), 1)); auto l = q->get("truenos"); if (l) for (auto const& e : l->items) if (u.rolls < 4) u.roll[u.rolls++] = o.dir + JsonText(&e); some(q->get("volumen_truenos"), u.roll_volume, 4); }
	u.amount = (std::min)(1.5f, (std::max)(0.0f, u.amount)); u.speed = (std::max)(0.1f, u.speed); u.moon_radius = (std::max)(1.0f, u.moon_radius); u.halo_radius = (std::max)(1.0f, u.halo_radius); u.flash_radius = (std::max)(1.0f, u.flash_radius); if (u.flash > 0) o.moves = true;
}
void Stage3dTone(const sf2hd::json::value& s, Sf2hdStage3dTone& t)      // bloque "tono": saturacion, contraste (alrededor de "medio"), tinte y suma, en ese orden; y el aire
{
	auto some = [&](const sf2hd::json::value& o, const char* k, float* v, size_t n) { if (auto a = o.get(k)) for (size_t i = 0; i < n && i < a->items.size(); ++i) v[i] = float(JsonNum(&a->items[i], v[i])); };
	float tint[3] = { 1, 1, 1 }, add[3] = {}, range[2] = { 0, 1000 }, tall[2] = { 0, 0 }; some(s, "tinte", tint, 3); some(s, "suma", add, 3); const float sat = float(JsonNum(s.get("saturacion"), 1)), con = float(JsonNum(s.get("contraste"), 1)), mid = float(JsonNum(s.get("medio"), 0.42)), lum[3] = { 0.30f, 0.59f, 0.11f };
	for (int i = 0; i < 3; ++i) { for (int j = 0; j < 3; ++j) t.gain[i][j] = tint[i] * con * ((1 - sat) * lum[j] + (i == j ? sat : 0)); t.gain[i][3] = tint[i] * mid * (1 - con) + add[i]; }
	if (auto a = s.get("aire")) { some(*a, "color", t.air, 3); t.air[3] = float(JsonNum(a->get("fuerza"), 0)); some(*a, "filas", range, 2); if (range[1] <= range[0]) range[1] = range[0] + 1; t.air_at[0] = range[0]; t.air_at[1] = 1 / (range[1] - range[0]); some(*a, "alto", tall, 2); if (tall[1] > tall[0]) { t.air_at[2] = tall[1]; t.air_at[3] = 1 / (tall[1] - tall[0]); } }
}
void Stage3dOver(sf2hd::json::value& to, const sf2hd::json::value& from)      // pone un bloque encima de otro, campo a campo; null quita el campo
{
	using sf2hd::json::value; if (to.type != value::object_k || from.type != value::object_k) { to = from; return; }
	for (auto const& m : from.members) { size_t k = 0; while (k < to.members.size() && to.members[k].first != m.first) ++k; if (m.second.type == value::null_k) { if (k < to.members.size()) to.members.erase(to.members.begin() + k); } else if (k < to.members.size()) Stage3dOver(to.members[k].second, m.second); else to.members.push_back(m); }
}
bool Stage3dDescribe(const std::string& name, const sf2hd::json::value& doc, Sf2hdStage3d& o, std::string& why)
{
	using sf2hd::json::value; o.name = name; o.dir = "sf2hd/stage3d/" + name + "/";
	o.core.scene = JsonText(doc.get("escena")); o.mesh = JsonText(doc.get("malla")); const value *cam = doc.get("camara"), *tex = doc.get("texturas"), *gr = doc.get("grupos");
	if (o.core.scene.empty() || o.mesh.empty() || !cam || !tex || !gr || tex->items.empty() || tex->items.size() > 12 || gr->items.empty()) { why = "faltan campos"; return false; }
	o.D = float(JsonNum(cam->get("distancia"), 480)); o.HC = float(JsonNum(cam->get("altura"), 120.2)); o.H = float(JsonNum(cam->get("horizonte"), 84.8)); o.center = float(JsonNum(cam->get("centro"), 0)); o.core.row = int(JsonNum(cam->get("fila"), 200));
	for (auto const& t : tex->items) o.files.push_back(JsonText(&t));
	if (auto k = doc.get("filas_fuera")) for (auto const& t : k->items) { const int r = int(JsonNum(&t, -1)); if (r >= 0 && r < 32) o.core.loose |= 1u << r; }
	o.core.keep_row = float(JsonNum(doc.get("fila_se_quedan"), 0));
	if (auto k = doc.get("pegado")) for (auto const& t : k->items) { sf2hd::stage3d_config::resting r; r.id = JsonText(t.get("region")); r.x = int(JsonNum(t.get("x"), 0)); r.y = int(JsonNum(t.get("y"), 0)); if (!r.id.empty()) o.core.slides.push_back(r); }
	if (cam) o.zfar = (std::max)(1000.0f, float(JsonNum(cam->get("lejos"), 24000)));
	if (auto k = doc.get("mira")) { o.core.look = float(JsonNum(k->get("fuerza"), 0)); o.core.look_max = fabsf(float(JsonNum(k->get("tope"), 40))); }
	if (auto z = doc.get("zona")) { const std::string file = JsonText(z); if (file.empty()) o.core.zone = JsonNum(z, 1) != 0; else { std::vector<std::uint32_t> px; int w = 0, h = 0; if (!LoadRgba(NULL, (o.dir + file).c_str(), px, w, h) || w < 1 || h < 1) { why = "no se lee " + file; return false; } o.core.zone_mask.resize(px.size()); for (size_t i = 0; i < px.size(); ++i) o.core.zone_mask[i] = std::uint8_t((px[i] >> 16) & 255); o.core.zone_w = w; o.core.zone_h = h; } }
	if (auto k = doc.get("sombra_cruza")) { auto& c = o.core.cross[0]; auto n = [&](const char* w, double d) { return float(JsonNum(k->get(w), d)); }; c.id = JsonText(k->get("id")); c.cx = n("centro", 0); c.foot = n("pie", 0); c.hw = n("ancho", 0); c.hh = n("alto", 0); c.a = n("fuerza", 0); c.wa = n("fuerza_rueda", 0);
		if (auto v = k->get("corre")) if (v->items.size() == 2) { c.dx = float(JsonNum(&v->items[0], 0)); c.dy = float(JsonNum(&v->items[1], 0)); } if (auto v = k->get("ruedas")) for (auto const& e : v->items) if (e.items.size() == 2) c.wheels.push_back({ float(JsonNum(&e.items[0], 0)), float(JsonNum(&e.items[1], 0)) }); o.core.cross[1] = c; }
	if (auto k = doc.get("letreros")) { auto& c = o.signs; if (auto a = k->get("sitios")) for (auto const& e : a->items) if (c.n < 2) c.x[c.n++] = float(JsonNum(&e, 0)); if (auto a = k->get("caja")) for (size_t i = 0; i < 4 && i < a->items.size(); ++i) c.box[i] = float(JsonNum(&a->items[i], 0));
		c.ground = float(JsonNum(k->get("suelo"), 40)); c.wait = float(JsonNum(k->get("espera"), 6)) / 60; c.volume = float(JsonNum(k->get("volumen"), 1)); const std::string w = JsonText(k->get("sonido")); c.sample = w.empty() ? -1 : int(strtoul(w.c_str(), NULL, 16)); c.on = c.n > 0; o.moves = o.moves || c.on; }
	if (auto k = doc.get("se_quedan")) for (auto const& t : k->items) if (!JsonText(&t).empty()) o.core.keep.push_back(JsonText(&t));
	if (auto c = doc.get("reloj")) { static const char* const name[] = { "segundos", "cuadros", "contador" }; for (int i = 0; i < 3; ++i) if (auto a = c->get(name[i])) o.clock[i] = unsigned(strtoul(JsonText(a).c_str(), NULL, 16)); o.clockStart = int(JsonNum(c->get("inicio"), 99)); o.clockRate = int(JsonNum(c->get("por_segundo"), 40)); }
	if (auto s = doc.get("cuerpos")) { auto v3 = [&](const char* n, float* o) { if (auto v = s->get(n)) if (v->items.size() == 3) for (int k = 0; k < 3; ++k) o[k] = float(JsonNum(&v->items[k], 1)); }; auto uno = [](float* o) { const float n = std::sqrt(o[0] * o[0] + o[1] * o[1] + o[2] * o[2]); if (n > 1e-6f) for (int k = 0; k < 3; ++k) o[k] /= n; }; v3("ambiente", o.who_amb); v3("luz", o.who_sun); v3("borde", o.who_rim); v3("cuerpo", o.who_body); o.who_ontop = s->get("arriba") != nullptr; v3("arriba", o.who_top); o.who_fill = float(JsonNum(s->get("relleno"), -1)); o.who_onturn = s->get("arriba_dir") != nullptr; v3("arriba_dir", o.who_topdir); uno(o.who_topdir); o.who_onsun = s->get("luz_dir") != nullptr; v3("luz_dir", o.who_dir); uno(o.who_dir); if (auto b = s->get("contra")) { float* k = o.who_back; k[0] = 1; k[1] = float(JsonNum(b->get("lado"), -1)); k[2] = float(JsonNum(b->get("alto"), 0.35)); k[3] = float(JsonNum(b->get("franja"), 0.6)); k[4] = float(JsonNum(b->get("filo"), 0.6)); k[5] = k[6] = k[7] = 1; if (auto c = b->get("color")) if (c->items.size() == 3) for (int i = 0; i < 3; ++i) k[5 + i] = float(JsonNum(&c->items[i], 1)); k[8] = k[9] = k[10] = 1; if (auto c = b->get("frente")) if (c->items.size() == 3) for (int i = 0; i < 3; ++i) k[8 + i] = float(JsonNum(&c->items[i], 1)); k[11] = float(JsonNum(b->get("x"), 0)); k[12] = float(JsonNum(b->get("alcance"), 0)); k[13] = float(JsonNum(b->get("pulso"), 0)); k[14] = float(JsonNum(b->get("fondo"), 1)); } }
	if (auto s = doc.get("sigue")) Stage3dBody(*s, o.body); o.moves = o.body.on; if (auto s = doc.get("manada")) { Stage3dHerd(*s, o.herd); if (!o.herd.on) { why = "manada no valida"; return false; } o.moves = true; }
	if (auto k = doc.get("objetos")) for (auto const& t : k->items) { sf2hd::stage3d_config::object b; b.id = JsonText(t.get("si")); auto hex = [&](const value* v) { return std::uint32_t(strtoul(JsonText(v).c_str(), NULL, 16)); }; auto a = t.get("tabla"), d = t.get("dibujo"); if (b.id.empty() || !a || a->items.size() != 3 || !d) { why = "objeto no valido"; return false; }
		b.at = hex(&a->items[0]); b.step = std::uint32_t(JsonNum(&a->items[1], 0)); b.count = int(JsonNum(&a->items[2], 0)); for (auto const& e : d->items) b.draws.push_back(hex(&e)); if (b.at < 0xff0000 || b.count < 1 || b.count > 64 || b.at + b.step * b.count > 0xffffff) { why = "objeto fuera de la RAM"; return false; } o.core.objects.push_back(b); }
	if (auto l = doc.get("luz")) { o.depth = float(JsonNum(l->get("profundidad"), 0.33)); o.reach = float(JsonNum(l->get("alcance"), 1)); o.force = float(JsonNum(l->get("fuerza"), 1)); o.sheet = float(JsonNum(l->get("lamina"), 0.6)); o.peak = float(JsonNum(l->get("tope"), 0)); o.spread = float((std::max)(0.25, JsonNum(l->get("caida"), 1))); o.puddle = float(JsonNum(l->get("charco"), 1)); }
	o.sharp = float(JsonNum(doc.get("nitidez"), 0)); if (!(o.sharp >= 0 && o.sharp <= 2)) o.sharp = 0;
	if (auto w = doc.get("agua")) { auto &c = o.core; c.water = true; c.center = o.center; c.level = float(JsonNum(w->get("nivel"), 0)); c.splash = float(JsonNum(w->get("salpicaduras"), 1)); o.reflect = float(JsonNum(w->get("reflejo"), 1)); o.water_map = int(JsonNum(w->get("mapa"), -1));
		if (auto t = w->get("tono")) for (size_t k = 0; k < 3 && k < t->items.size(); ++k) o.tone[k] = float(JsonNum(&t->items[k], 0.45)); if (auto t = w->get("cielo")) for (size_t k = 0; k < 3 && k < t->items.size(); ++k) o.sky[k] = float(JsonNum(&t->items[k], 0)); if (auto t = w->get("caja")) for (size_t k = 0; k < 4 && k < t->items.size(); ++k) o.box[k] = float(JsonNum(&t->items[k], 0));
		if (auto e = w->get("estelas")) { auto num = [&](const char* k, double v) { return float(JsonNum(e->get(k), v)); }; for (int k = 0; k < 8; ++k) { o.streak[k / 2][k % 2 * 2] = 1e6f; o.streak[k / 2][k % 2 * 2 + 1] = 1; }      // farol ausente: lejisimos
			if (auto l = e->get("luces")) for (auto const& p : l->items) if (p.items.size() >= 2 && o.streaks < 8) { float* v = &o.streak[o.streaks / 2][o.streaks % 2 * 2]; v[0] = float(JsonNum(&p.items[0], 0)); v[1] = float(o.D / (o.D + JsonNum(&p.items[1], 0))); ++o.streaks; }
			float col[3] = { 1, 0.62f, 0.28f }; if (auto a = e->get("color")) for (size_t k = 0; k < 3 && k < a->items.size(); ++k) col[k] = float(JsonNum(&a->items[k], col[k])); const float fu = num("fuerza", 0.35); for (int k = 0; k < 3; ++k) o.streak[4][k] = col[k] * fu; o.streak[4][3] = 9 / (7 * (std::max)(0.1f, num("ancho", 1.8)));
			o.streak[5][0] = float(o.H); o.streak[5][1] = num("desde", 160); o.streak[5][2] = 1 / (std::max)(0.1f, num("sube", 5)); o.streak[5][3] = 1 / (std::max)(0.1f, num("baja", 42)); if (fu <= 0) o.streaks = 0; }
		if (auto e = w->get("pulido")) { auto num = [&](const char* k, double v) { return float(JsonNum(e->get(k), v)); }; o.polish = true; o.shine[0] = num("fila", 160.5); o.shine[1] = num("fuerza", 0.68); o.shine[2] = 1 / (std::max)(1.0f, num("caida", 330)); o.shine[4] = float(o.H); o.shine[5] = num("pies", 205); }
		if (auto t = w->get("linea")) { c.line_x0 = float(JsonNum(t->get("x0"), 0)); c.line_dx = float(JsonNum(t->get("dx"), 4)); if (auto h = t->get("alturas")) for (auto const& v : h->items) c.line.push_back(float(JsonNum(&v, 9))); }
		const std::string clk = JsonText(w->get("reloj")); if (!clk.empty()) { o.water_clock = int(c.counters.size()); c.counters.push_back(std::uint32_t(strtoul(clk.c_str(), NULL, 16))); }
		if (o.water_map < 0 || o.water_map >= int(tex->items.size()) || o.box[1] <= o.box[0] || o.box[3] <= o.box[2] || c.line_dx <= 0) { why = "agua no valida"; return false; } }
	if (auto p = doc.get("piscina")) { o.pool = o.moves = true; static const char* const w[] = { "reflejo", "causticas", "caudal", "vapor", "espuma" }; for (int k = 0; k < 5; ++k) o.pool_c[k] = float(JsonNum(p->get(w[k]), o.pool_c[k])); if (auto a = p->get("luz")) for (size_t k = 0; k < 3 && k < a->items.size(); ++k) o.pool_c[5 + k] = float(JsonNum(&a->items[k], 1)); if (auto a = p->get("mural")) for (size_t k = 0; k < 5 && k < a->items.size(); ++k) o.pool_box[k] = float(JsonNum(&a->items[k], o.pool_box[k])); if (o.pool_box[1] <= 0 || o.pool_box[3] <= 0) { why = "piscina no valida"; return false; } }
	if (auto s = doc.get("sol")) { Sf2hdStage3dSun& u = o.sun; u.on = o.core.over = true; auto three = [&](const char* k, float* v) { if (auto a = s->get(k)) for (size_t i = 0; i < 3 && i < a->items.size(); ++i) v[i] = float(JsonNum(&a->items[i], v[i])); }; auto one = [&](const char* k, float& v) { v = float(JsonNum(s->get(k), v)); };
		u.dawn = JsonText(s->get("estilo")) == "alba"; three("posicion", u.pos); three("color", u.color); three("color_destellos", u.glint); one("radio", u.radius); one("fuerza", u.force); one("halo", u.halo); one("aire", u.air); one("rayos", u.beams); one("estria", u.streak); one("estrella", u.star); one("lente", u.lens);
		one("destellos", u.glints); one("resplandor", u.glow); one("espejo", u.mirror); one("luchadores", u.fighters); one("tapado", u.hidden); one("fila_piso", u.floor); one("rio", u.water); one("abanico", u.fan); one("cadena", u.chain); if (u.rich()) o.moves = true; if (u.radius <= 0) { why = "sol sin radio"; return false; } }
	if (auto s = doc.get("lluvia")) Stage3dRain(*s, o);
	if (!Sf2hdStage3dMarLee(doc, o.mar)) { why = "mar no valido"; return false; }
	if (!Sf2hdStage3dAtScene(doc, o.core)) { why = "fuegos no validos"; return false; }
	if (!Sf2hdStage3dCarLee(doc, o.core, o.car)) { why = "auto no valido"; return false; } if (o.car.on) o.moves = true;
	std::vector<std::string> seen; auto cond = [&](const std::string& t) { size_t k = 0; while (k < seen.size() && seen[k] != t) ++k; if (k < seen.size()) return k;      // "id" o "id@desde:hasta" (columnas de mundo)
		seen.push_back(t); const size_t at = t.find('@'); float a = 1, b = 0; if (at != std::string::npos && sscanf(t.c_str() + at + 1, "%f:%f", &a, &b) != 2) { a = 1; b = 0; } o.core.conds.push_back(t.substr(0, at)); o.core.cond_x.push_back({ a, b }); return k; };
	for (auto const& g : gr->items) { Sf2hdStage3dGroup q; if (doc.get("tono") || g.get("tono")) { value t; t.type = value::object_k; if (auto a = doc.get("tono")) Stage3dOver(t, *a); if (auto a = g.get("tono")) Stage3dOver(t, *a); Stage3dTone(t, q.tone); o.toned = true; } q.round = int(JsonNum(g.get("ronda"), 0));
			if (auto c = g.get("cuadros")) { const int own = int(JsonNum(c->get("este"), 0)); if (auto a = c->get("turno")) for (auto const& e : a->items) q.show.push_back(int(JsonNum(&e, -1)) == own); q.show_step = float(JsonNum(c->get("segundos"), 0.15)); if (q.show.empty() || q.show_step <= 0) { why = "cuadros no validos: " + JsonText(g.get("nombre")); return false; } o.moves = true; }
			if (auto a = g.get("de_frente")) if (a->items.size() == 2) { q.faced = true; for (int k = 0; k < 2; ++k) q.face[k] = float(JsonNum(&a->items[k], 0)); }
			q.lean = o.car.on ? float(JsonNum(g.get("amortigua"), 0)) : 0; q.piece = g.get("pieza") ? int(JsonNum(g.get("pieza"), -1)) : -1; if (q.piece >= 0 && !o.car.on) { why = "pieza sin auto: " + JsonText(g.get("nombre")); return false; }
		q.stuck = int(JsonNum(g.get("pegado"), 0)); q.sea = o.mar.on ? int(JsonNum(g.get("mar"), 0)) : 0; q.name = JsonText(g.get("nombre")); q.tex = int(JsonNum(g.get("textura"), 0)); q.first = unsigned(JsonNum(g.get("primero"), 0)); q.count = unsigned(JsonNum(g.get("indices"), 0));
		const std::string m = JsonText(g.get("modo")); q.mode = m == "alfa" ? 2 : m == "cielo" ? 1 : m == "luz" ? 3 : 0; q.map = int(JsonNum(g.get("mapa_luz"), -1)); q.map_max = float(JsonNum(g.get("luz_max"), 1)); q.relief = int(JsonNum(g.get("relieve"), -1)); q.powers = float(JsonNum(g.get("poderes"), 1)); q.dull = JsonNum(g.get("reflejo"), 1) == 0; q.mrow = float(JsonNum(g.get("reflejo_fila"), 0)); q.sun = float(JsonNum(g.get("sol"), 0)); q.mirror = JsonNum(g.get("sol_espejo"), 0) != 0; if (o.pool) { q.pool = int(JsonNum(g.get("piscina"), 0)); q.pool_tex = int(JsonNum(g.get("refleja"), -1)); q.glaze = float(JsonNum(g.get("vidrio"), 0)); if (auto a = g.get("azulejo")) for (size_t k = 0; k < 4 && k < a->items.size(); ++k) q.tile[k] = float(JsonNum(&a->items[k], q.tile[k])); if (q.pool < 0 || q.pool > 5 || q.pool_tex >= int(tex->items.size()) || (q.pool == 1 && q.pool_tex < 0) || q.tile[0] <= 0 || q.tile[2] <= 0) { why = "piscina no valida en " + q.name; return false; } } q.sun_cover = int(JsonNum(g.get("tapa_sol"), -1)); q.solid = JsonNum(g.get("rayos"), 1) == 0; q.water = JsonNum(g.get("agua"), 0) != 0 && doc.get("agua"); if ((q.front = JsonNum(g.get("delante"), 0) != 0 && !q.water)) o.core.over = true;
		if (auto s = g.get("gira")) { const std::uint32_t a = std::uint32_t(strtoul(JsonText(s->get("contador")).c_str(), NULL, 16)); size_t k = 0; while (k < o.core.counters.size() && o.core.counters[k] != a) ++k; if (k == o.core.counters.size()) o.core.counters.push_back(a);
			q.counter = int(k); q.spin = float(JsonNum(s->get("vueltas"), 1) * JsonNum(s->get("paso"), 1) / 256.0); q.spin_v = JsonText(s->get("eje")) == "v"; }
		{ const std::string w = JsonText(g.get("en_lluvia")); q.rain = w == "teja" ? 1 : w == "piso" ? 2 : w == "cielo" ? 3 : w == "nubes" ? 4 : w == "lejos" ? 5 : w == "tinte" ? 6 : 0; if (q.map >= 0 || q.relief >= 0 || q.water) q.rain = 0; q.clear = (std::min)(1.0f, float(JsonNum(g.get("color_poder"), 0))); }
		{ const std::string w = JsonText(g.get("sigue")); q.part = w == "cuerpo" ? 1 : w == "lengua" ? 2 : w == "sombra" ? 3 : 0; }
		if (auto a = g.get("manada")) for (auto const& e : a->items) { const int k = int(JsonNum(&e, -1)); if (k < 0 || k >= int(o.herd.who.size())) { why = "animal sin definir: " + q.name; return false; } q.herd.push_back(k); } q.herd_spots = JsonNum(g.get("manada_sombra"), 0) != 0 && o.herd.on;
		if (auto d = g.get("sol_luz")) for (size_t i = 0; i < 3 && i < d->items.size(); ++i) q.day[i] = float(JsonNum(&d->items[i], 0));
		if (!Sf2hdStage3dSwayLee(doc, g, q.path.bob)) { why = "vaiven no valido: " + q.name; return false; } if (q.path.bob.on || o.mar.on) o.moves = true;
		if (auto r = g.get("recorrido")) { auto& p = q.path; p.on = true; auto route = [&](const value* s) { auto three = [&](const char* k, float* v) { if (auto a = s->get(k)) for (size_t i = 0; i < 3 && i < a->items.size(); ++i) v[i] = float(JsonNum(&a->items[i], v[i])); }; three("desde", p.from); three("hasta", p.to); auto one = [&](const char* k, float& v) { v = float(JsonNum(s->get(k), v)); };
			one("cada", p.every); one("dura", p.lasts); one("primera", p.first); if (auto a = s->get("sentido")) { const std::string w = JsonText(a); p.way = w == "ida" ? 1 : w == "vuelta" ? 2 : 0; } if (auto a = s->get("gira")) p.turn = JsonNum(a, 1) != 0;
			if (auto a = s->get("rueda")) if (a->items.size() == 3) { p.cx = float(JsonNum(&a->items[0], 0)); p.cz = float(JsonNum(&a->items[1], 0)); p.r = float(JsonNum(&a->items[2], 0)); }
			if (auto a = s->get("timon")) if (a->items.size() == 2) { p.steer = float(JsonNum(&a->items[0], 0)); p.base = float(JsonNum(&a->items[1], 0)); } if (auto a = s->get("balanceo")) for (size_t i = 0; i < 6 && i < a->items.size(); ++i) p.sway[i] = float(JsonNum(&a->items[i], 0));
			if (auto a = s->get("puntos")) { p.points.clear(); for (auto const& e : a->items) { if (e.items.size() < 3) continue; Sf2hdStage3dPath::Point k = { float(JsonNum(&e.items[0], 0)), { float(JsonNum(&e.items[1], 0)), float(JsonNum(&e.items[2], 0)), e.items.size() > 3 ? float(JsonNum(&e.items[3], 0)) : 0.0f, 0 } };
				if (!p.points.empty()) { auto const& b = p.points.back(); if (k.t <= b.t) continue; k.v[3] = b.v[3] + sqrtf((k.v[0] - b.v[0]) * (k.v[0] - b.v[0]) + (k.v[1] - b.v[1]) * (k.v[1] - b.v[1])); } p.points.push_back(k); }
				if (p.points.size() < 2 || p.points[0].t != 0) p.points.clear(); else p.lasts = p.points.back().t; } };
			// "de": empieza por lo que diga ese nombre en el bloque "recorridos" de la escena; lo que traiga el grupo manda
			if (auto a = r->get("de")) { auto all = doc.get("recorridos"); auto base = all ? all->get(JsonText(a).c_str()) : NULL; if (!base) { why = "recorrido sin definir: " + q.name; return false; } route(base); } route(r);
			if (p.lasts <= 0 || p.every < p.lasts) { why = "recorrido no valido: " + q.name; return false; } o.moves = true; }
		if (auto a = g.get("letrero")) { q.sign = a->items.size() == 2 ? int(JsonNum(&a->items[0], -1)) : -1; if (q.sign < 0 || q.sign >= o.signs.n) { why = "letrero no valido: " + q.name; return false; } const std::string w = JsonText(&a->items[1]); q.sign_part = w == "restos" ? 1 : w == "pedazo" ? 2 : w == "sombra" ? 3 : 0; q.sign_wait = o.signs.wait;
			if (auto f = g.get("vuelo")) { static const char* const name[] = { "centro", "v", "acaba" }; for (int i = 0; i < 3; ++i) if (auto v = f->get(name[i])) for (size_t e = 0; e < 3 && e < v->items.size(); ++e) q.fly[i * 3 + e] = float(JsonNum(&v->items[e], 0)); q.fly[9] = float(JsonNum(f->get("suelo"), 1)); q.fly[10] = float(JsonNum(f->get("dura"), 0)); } }
		if (!Sf2hdStage3dAtGroup(g, o.core, q.at)) { why = "\"en\" no valido: " + q.name; return false; }
		if (auto s = g.get("si_no")) { if (s->type == value::array_k) { for (auto const& t : s->items) q.nots |= std::uint64_t(1) << (cond(JsonText(&t)) & 63); } else q.nots |= std::uint64_t(1) << (cond(JsonText(s)) & 63); }
		if (auto s = g.get("si")) { if (s->type == value::array_k) { for (auto const& t : s->items) q.conds |= std::uint64_t(1) << (cond(JsonText(&t)) & 63); } else q.conds |= std::uint64_t(1) << (cond(JsonText(s)) & 63); }
		const int n = int(o.files.size()); if (q.tex < 0 || q.tex >= n || q.map >= n || q.relief >= n || q.count % 3 || q.counter > 7) { why = "grupo no valido: " + q.name; return false; } o.groups.push_back(q); }
	if (o.core.conds.size() > 64) { why = "mas de 64 condiciones"; return false; }
	Sf2hdStage3dCarMasks(o.core, o.car);
	return true;
}
bool Stage3dParse(const std::string& name, Sf2hdStage3d& o, std::string& why)
{
	using sf2hd::json::value; std::string text; value doc; if (!ReadFile(NULL, ("sf2hd/stage3d/" + name + "/escena.json").c_str(), text)) { why = "sin escena.json"; return false; }
	if (!sf2hd::json::parser::run(text, doc) || JsonText(doc.get("formato")) != "sf2hd-stage3d-v1") { why = "escena.json ilegible o de otro formato"; return false; } if (!Stage3dDescribe(name, doc, o, why)) return false;
	// Segundo round: la misma descripcion con sus bloques "ronda2" encima. Si algo no cuadra, el escenario queda igual en todos los rounds.
	value two = doc; bool any = false; value rest; { size_t k = 0; while (k < two.members.size() && two.members[k].first != "ronda2") ++k; if (k < two.members.size()) { const value v = two.members[k].second; two.members.erase(two.members.begin() + k); if (auto q = v.get("quedan")) rest = *q; Stage3dOver(two, v); any = true; } }
	for (auto& m : two.members) if (m.first == "grupos") for (auto& g : m.second.items) { size_t k = 0; while (k < g.members.size() && g.members[k].first != "ronda2") ++k; if (k < g.members.size()) { const value v = g.members[k].second; g.members.erase(g.members.begin() + k); Stage3dOver(g, v); any = true; } }
	for (auto const& g : o.groups) any = any || g.round; if (!any) return true;
	auto s = std::make_shared<Sf2hdStage3d>(); if (!Stage3dDescribe(name, two, *s, why)) { why = "sin segundo round: " + why; return true; }
	bool same = s->files == o.files && s->mesh == o.mesh && s->groups.size() == o.groups.size() && s->core.conds == o.core.conds && s->core.counters == o.core.counters && s->core.water == o.core.water && s->pool == o.pool && s->herd.on == o.herd.on && s->body.on == o.body.on && s->mar.on == o.mar.on && s->sun.dawn == o.sun.dawn;
	for (size_t k = 0; same && k < o.groups.size(); ++k) { auto const &a = o.groups[k], &b = s->groups[k]; same = a.first == b.first && a.count == b.count && a.water == b.water && a.pool == b.pool && a.sea == b.sea && a.part == b.part && a.front == b.front && (!(a.water || a.pool) || (a.map >= 0) == (b.map >= 0)); }
	if (auto t = two.get("agua_cielo")) for (size_t i = 0; i < 3 && i < t->items.size(); ++i) s->sky[i] = float(JsonNum(&t->items[i], 0));
	s->core.level += float(JsonNum(two.get("agua_nivel"), 0));
	if (!same) { why = "sin segundo round: cambia algo que tiene que ser igual (texturas, malla, orden de grupos, agua o estilo del sol)"; return true; }
	o.core.second = true; o.core.cross[1] = s->core.cross[0]; o.core.dry2 = s->core.splash <= 0; o.core.over = o.core.over || s->core.over; o.moves = o.moves || s->moves; o.toned = s->toned = o.toned || s->toned; if (auto a = rest.get("tinte")) for (size_t i = 0; i < 3 && i < a->items.size(); ++i) o.core.rest[i] = float((std::max)(0.0, JsonNum(&a->items[i], 1))); if (auto a = rest.get("fuera")) for (auto const& e : a->items) if (!JsonText(&e).empty()) o.core.gone.push_back(JsonText(&e));
	o.second = s; return true;
}
void Stage3dLoad()      // al arrancar
{
	if (const char* e = getenv("SF2HD_STAGE3D")) if (*e && !atoi(e)) return;      // solo pruebas: lo decide mode_3d
	 nStage3dSamples = atoi(Setting("SF2HD_STAGE3D_AA", "stage_3d_aa", "4").c_str()); nStage3dFine = atoi(Setting("SF2HD_STAGE3D_NITIDEZ", "stage_3d_nitidez", "1").c_str());
	WIN32_FIND_DATAA fd; HANDLE h = FindFirstFileA("sf2hd/stage3d/*", &fd); if (h == INVALID_HANDLE_VALUE) return;
	do { if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == '.') continue; Sf2hdStage3d d; std::string why; const bool ok = Stage3dParse(fd.cFileName, d, why); if (ok) Stage3ds.push_back(d);
		Log(NULL, ("sf2hd: escenario 3D " + std::string(fd.cFileName) + (ok ? ": apuntado para " + d.core.scene + (d.second ? ", con segundo round" : "") + (why.empty() ? "" : " (" + why + ")") : ": NO se usa (" + why + ")")).c_str()); } while (FindNextFileA(h, &fd)); FindClose(h);
}
// Tiempo de lo que se mueve solo: el reloj del round. Mientras el reloj anda al paso del juego no se recuerda nada (pausa y retroceso del online salen gratis);
// si esta parado (KO) o alguien lo repone (entrenamiento), se le suma lo que avanzo el contador de cuadros. Round nuevo o salto: vuelve a mandar el reloj.
// Un desfase chico que quede se deshace despacio (1 cuadro cada 8) en cuanto el reloj vuelve a andar.
float Stage3dTime(const Sf2hdStage3d& s)
{
	static int offset = 0, last = 0; static std::uint8_t tick = 0; static bool still = false; if (!s.moves) return 0;
	const int b = Ram8(NULL, s.clock[0]), c = Ram8(NULL, s.clock[1]), clock = (s.clockStart - (b >> 4) * 10 - (b & 15)) * s.clockRate + s.clockRate - (c > s.clockRate ? 0 : c);      // c > clockRate: el entrenamiento reescribe el reloj en cada cuadro y la cuenta queda en 255
	const std::uint8_t now = Ram8(NULL, s.clock[2]); const int d = std::int8_t(now - tick), dc = clock - last, e = dc - d;
	if (e == 0 || (dc > 0 && (e & 255) == 0)) { if (d > 0 && offset && offset <= 45 && offset >= -45 && !(now & 7)) offset += offset > 0 ? -1 : 1; } else if (e >= -45 && e <= 45) offset -= e; else offset = 0;
	if (!s.mar.on && !s.pool && clock <= 0 && dc == 0 && (still || d == 0)) offset = 0; still = clock <= 0 && dc == 0; last = clock; tick = now; return float(clock + offset) / 59.6374f;
}
// La postura de cada animal en este cuadro. El juego apunta en su RAM quien levanta la trompa; aqui solo se guarda en que segundos del round subio y bajo, para que baje con
// peso. Si el tiempo vuelve atras (el online rebobina), se olvida lo que aun no ha pasado: el mismo cuadro da siempre la misma postura.
// Letreros. Depende del reloj del round: si el online vuelve a antes del golpe, el letrero vuelve a estar entero, y al empezar otro round tambien.
Sf2hdStage3dSigns Stage3dSigns;
void Stage3dSignsTick(const Sf2hdStage3d& s, float now)
{
	static const Sf2hdStage3d* whose = NULL; static int round = -1, was[2] = {}; static bool grab[2] = {}; static ULONGLONG rang[2] = {}; auto& g = Stage3dSigns; auto const& d = s.signs; if (!d.on) { whose = NULL; return; }
	auto b = [](unsigned a) { return int(Ram8(NULL, a)); }; auto w = [&](unsigned a) { return int(short(b(a) << 8 | b(a + 1))); }; auto l = [&](unsigned a) { return unsigned(w(a) & 0xffff) << 16 | unsigned(w(a + 2) & 0xffff); }; auto rom = [](unsigned a) { return CpsRom && a < nCpsRomLen ? int((signed char)(CpsRom[a ^ 1])) : 0; };
	const int phase = b(0xff8009), r = b(0xff8a41) - ((phase >= 0x0c && phase <= 0x12) || (b(0xff8001) == 2 && b(0xff8005) != 4) ? 1 : 0); if (whose != &s || r != round) { g = Sf2hdStage3dSigns(); whose = &s; round = r; }
	for (int n = 0; n < d.n; ++n) if (g.hit[n] >= 0 && now < g.hit[n] - 0.001f) g.hit[n] = -1;
	// Rompe el cuerpo que va por el aire: +0x181 vale 254 o 255 mientras vuela derribado (1 = salto o rebote: no cuenta, como con las cajas de Guile). Al que tienen agarrado el juego le quita esa marca y su caja (id 0), y lo pasa por
	// encima del cartel a saltos de 45 a 110 columnas: se mira todo lo que barrio de un cuadro a otro. Quieto en un agarre (Honda, Balrog, Blanka: menos de 32) no rompe nada.
	for (int k = 0; k < 2; ++k) { const unsigned p = k ? 0xff86be : 0xff83be, q = k ? 0xff83be : 0xff86be; const int x = w(p + 6), from = was[k], moved = x - from; const bool before = grab[k]; was[k] = x; grab[k] = false; if (!b(p)) continue;
		const unsigned frame = l(p + 0x1a), table = l(p + 0x34); const int id = rom(frame + 0x0d), flag = b(p + 0x181); grab[k] = !id && !flag && b(q + 3) == 0x0a && b(p + 3) != 0x0a; const bool thrown = grab[k] && before && abs(moved) >= 32; if (!thrown && (!id || flag < 0x80)) continue;
		float cx = (x + from) * 0.5f, cy = d.ground + d.box[1], hw = abs(moved) * 0.5f + 16, hh = 0; if (!thrown) { const unsigned at = table + short((rom(table + 0x0a) & 255) << 8 | (rom(table + 0x0b) & 255)) + id * 4; cx = float(x + (b(p + 0x12) ? -rom(at) : rom(at))); cy = float(w(p + 0x0a) + rom(at + 1)); hw = float(rom(at + 2)); hh = float(rom(at + 3)); }
		for (int n = 0; n < d.n; ++n) if (g.hit[n] < 0 && fabsf(cx - d.x[n] - d.box[0]) <= hw + d.box[2] && fabsf(cy - d.ground - d.box[1]) <= hh + d.box[3]) { g.hit[n] = now; g.dir[n] = moved ? (moved > 0 ? 1.0f : -1.0f) : x >= w(q + 6) ? 1.0f : -1.0f; const ULONGLONG t = GetTickCount64(); if (d.sample >= 0 && t - rang[n] > 900) { rang[n] = t; Sf2hdSignSound(d.sample, d.volume); } } }
}
void Stage3dHerdTick(const Sf2hdStage3d& s, double now)
{
	static std::vector<sf2hd::manada::change> past[8]; Sf2hdStage3dHerdPose& o = Stage3dHerdPose; o.n = o.nspots = 0; auto const& m = Stage3dHerdData; if (!s.herd.on || !m) { for (auto& p : past) p.clear(); return; } const int n = int(min(s.herd.who.size(), m->who.size())); auto in = [](const std::vector<unsigned>& v, unsigned x) { return std::find(v.begin(), v.end(), x) != v.end(); };
	for (int e = 0; e < n; ++e) { auto const& a = s.herd.who[e]; auto& p = past[e]; bool up = false; if (a.card) { const int state = Ram8(NULL, a.card + 3), left = Ram8(NULL, a.card + 0x19); unsigned at = 0; for (int i = 0; i < 4; ++i) at = at << 8 | Ram8(NULL, a.card + 0x1A + i); up = state == a.cry ? in(a.cry_up, at) : (state == a.over[0] || state == a.over[1]) && (in(a.over_up, at) || (in(a.over_soon, at) && left <= a.soon)); }
		while (!p.empty() && p.back().t > now + 1e-4) p.pop_back(); while (p.size() > 2 && p[1].t < now - 14) p.erase(p.begin()); if (up != (!p.empty() && p.back().up)) { sf2hd::manada::change c = { now, up }; p.push_back(c); } }
	int seed[8], ns = 0; for (unsigned a : s.herd.seed) if (ns < 8) seed[ns++] = Ram8(NULL, a); const double start = ns ? sf2hd::manada::hash(seed, ns) * max(0.0, m->cycle - 90) : 0;
	for (int e = 0; e < n; ++e) { auto const& a = s.herd.who[e]; double C[sf2hd::manada::MAXB][sf2hd::manada::CH], M[sf2hd::manada::MAXB][3][4]; sf2hd::manada::v3 J[sf2hd::manada::MAXB]; m->pose(e, now, start, past, C); m->matrices(C, M, J); const double S = a.scale, X = a.mirror ? -1 : 1, row[3] = { X * S, S, S }, add[3] = { a.at[0] + X * a.shift, a.at[1], a.at[2] };
		for (int h = 0; h < m->nb; ++h) for (int i = 0; i < 3; ++i) for (int j = 0; j < 4; ++j) o.bones[e][h * 3 + i][j] = float(row[i] * M[h][i][j] + (j == 3 ? add[i] : 0));
		auto part = [](double v) { return float(v < 0 ? 0 : v > 1 ? 1 : v); }; const int od = m->ix[sf2hd::manada::OREJA_D], oi = m->ix[sf2hd::manada::OREJA_I], tr = m->ix[sf2hd::manada::TROMPA1]; float* g = o.gesture[e]; g[0] = part((C[od][2] - m->who[e].base[od][2]) / 44); g[1] = part((m->who[e].base[oi][2] - C[oi][2]) / 44); g[2] = part((C[tr][1] - m->who[e].base[tr][1]) / 57); g[3] = 0;
		for (int i = 0; s.herd.foot > 0 && i < 4 && o.nspots < 64; ++i) { const sf2hd::manada::v3 q = i < 2 ? J[m->ix[i ? sf2hd::manada::SUP_I : sf2hd::manada::SUP_D] + 2] : sf2hd::manada::v3{ s.herd.hind[i - 2][0], s.herd.hind[i - 2][1], 0 }; const double z = i < 2 ? max(0.0, q.z - m->pos[m->ix[sf2hd::manada::SUP_D] + 2].z) * S : 0, k = 1 / (1 + z / 7);
			float* w = o.spots[o.nspots++]; w[0] = float(add[0] + row[0] * q.x); w[1] = float(add[1] + S * q.y); w[2] = float((s.herd.foot_r + z) * S); w[3] = float(s.herd.foot * k * k); }
		for (int i = 3; s.herd.spot > 0 && i <= sf2hd::manada::TROMPA && o.nspots < 64; ++i) { const sf2hd::manada::v3 q = J[i < sf2hd::manada::TROMPA ? tr + i : m->nb]; const double z = max(0.0, S * q.z - (i < 8 ? m->rad[i] : m->rad[7])), k = 1 / (1 + z / 9); const float* K = s.herd.light[0]; float* w = o.spots[o.nspots++]; w[0] = float(add[0] + row[0] * q.x - K[0] / K[2] * z * 0.5); w[1] = float(add[1] + S * q.y - K[1] / K[2] * z * 0.5); w[2] = float(m->rad[min(i, 7)] * 2.1 + z * 0.55); w[3] = float(s.herd.spot * k * k); } }
	o.n = n;
}
void Stage3dTick()      // cada cuadro, antes de componer: politica de carga
{
	if (Stage3ds.empty() || !pCompositor) return; static std::vector<int> told; told.resize(Stage3ds.size(), -1); int want = -1;
	for (size_t i = 0; i < Stage3ds.size(); ++i) if (bLightUser && !Stage3ds[i].bad && want < 0 && pCompositor->light_want_scene(Stage3ds[i].core.scene)) want = int(i);
	nStage3dWant = want; if (want < 0 || nStage3dReady == want) bModoEspera = false;      // v31 modo 2D
	for (size_t i = 0; i < Stage3ds.size(); ++i) { const int mode = !bLightUser || Stage3ds[i].bad ? 0 : nStage3dReady == int(i) ? 2 : bModoEspera ? 0 : 1; if (mode == told[i] || !pCompositor->set_stage3d_scene(Stage3ds[i].core.scene, Stage3ds[i].core.keep, mode)) continue; told[i] = mode; if (!mode) ++LightSubsGen; }
}
