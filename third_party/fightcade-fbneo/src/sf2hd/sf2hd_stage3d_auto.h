// SF2HD v31 STAGE 3D: "auto", el coche del bonus como malla viva. Tres cosas que el dibujo 2D no puede dar, todas leidas de la RAM del juego (solo lectura):
//  1. ESTADO: la malla ensena el dano que dice la RAM, no la pieza de fondo que haya llegado a la pantalla. Cuando hay demasiados trozos en el aire el juego se queda sin sitio para la carroceria y
//     durante unos cuadros asoma el esqueleto: aqui no.
//  2. SUSPENSION: cada golpe inclina la carroceria (grupos con "amortigua") lejos de el, rebota y se calma. Las ruedas y la sombra no se mueven.
//  3. TROZOS: cada pieza que el juego lanza (su tabla de objetos) es una malla pequena que gira ("pieza"), en el sitio que le da el juego.
// Los golpes tienen historia (unos 60 cuadros), apuntada por el contador de cuadros 0xFF82F9: si el tiempo vuelve atras se borra lo que aun no ha pasado, y ante un salto (cargar un estado) empieza de cero.
//  escena.json:
//   "auto": { "objeto": "ff0b52",                     palabra de la RAM que apunta al objeto del coche (dentro de 0xFF0000)
//             "region": "coche-chasis/", "dibujos": [ { "es": [0, 3], "region": "dibujo-01-activo" }, ... ]      cada dibujo: bytes +0x91 y +0x92 del objeto. Uno que no este en la lista deja mandar a lo que haya en pantalla
//             "tambien": ["coche-final-aplastado/"],      otras regiones del coche que se callan cuando manda la RAM
//             "suspension": { "eje": [x, y, z], "largo": [x, y], "ancho": [x, y], "fuerza": 1, "tope": 9, "arriba": 0.2, "seco": 15 }      eje: por donde se inclina; largo: hacia el morro; ancho: hacia la derecha; tope: grados;
//                                                     arriba: lo que queda del movimiento con un luchador encima; seco: desde que +0x91 se mueve menos y mas corto
//             "trozos": { "tabla": ["ffb536", 192, 39], "sin_2d": [ids], "clases": [ { "tipo": 26, "sub": 0, "dibujo": ["1b848", "1b860"], "mallas": [1, 2], "escala": [0.7, 1.1], "gira": [4, 14], "delante": 0.5,
//                       "lejos": -6, "cerca": 1, "abre": 8, "nace": 1088, "eje": [1, 0, 0], "mueve": [col, fila], "lado": 0, "cae": 1 }, ... ] } }      sin_2d: sprites que dejan de pintarse. gira: grados por cuadro; delante: parte de ellos que pasa por delante de los luchadores;
//                                                     lejos: a que distancia empieza (0 = plano de los luchadores); cerca: lo que se acerca a la camara cada cuadro; abre: columnas que se separan entre si; nace: velocidad vertical al nacer (sale colocada como en la malla y gira desde ahi); mueve: corrimiento fijo respecto al sitio del juego; lado: solo los volteados (1) o solo los otros (0); cae: sigue cayendo si el juego la quita en el aire
//                       y las fijas (chorros, charcos): { "tipo": 65, "sub": 7, "entre": [200, 400], "mallas": [30], "fijo": 16, "ritmo": 2, "edades": 11, "desde": 0, "dura": 33, "centro": [x, y, z] }      la malla no va donde diga el objeto, sino en su sitio de la escena mientras el objeto viva,
//                                                     sin parpadear (entre: solo los objetos con la X del juego entre esas dos); el grupo trae "fijo" cuadros de igual tamano, uno detras de otro, que cambian cada "ritmo" (fijo x ritmo ha de dividir a 256). Nace desde "desde" y tarda "dura" cuadros: con "edades" n, cada cuadro de la malla viene en n partes iguales y salen de la primera a la ultima; sin ellas, crece desde "centro"
//   grupos: "amortigua": 1 (cuanto de la suspension le toca) y "pieza": n (malla n; sus vertices van alrededor del origen; no sale si no hay ningun trozo suyo)
#ifndef SF2HD_STAGE3D_AUTO_H
#define SF2HD_STAGE3D_AUTO_H
struct Sf2hdStage3dBitClass { int type = -1, sub = -1; unsigned from = 0, to = 0xffffffff; std::vector<int> mesh; float scale[2] = { 1, 1 }, spin[2] = { 5, 10 }, front = 0, near_ = 0, open = 0, born = 0, y = -6, axis[3] = {}, move[2] = {}; int side = -1; bool fall = false; int still = 0, beat = 1, ages = 1; float wait = 0, last = 0, mid[3] = {}, span[2] = { -1e6f, 1e6f }; };
struct Sf2hdStage3dCar { bool on = false; unsigned at = 0; struct Look { int a = 0, b = 0; std::string id; std::uint64_t mask = 0; }; std::vector<Look> looks; std::string region; std::vector<std::string> gone; std::uint64_t all = 0;
	float pivot[3] = {}, along[2] = { 0, -1 }, across[2] = { 1, 0 }, force = 1, limit = 9, rider = 0.2f; int dry = 256; unsigned table = 0; int step = 0, count = 0; std::vector<Sf2hdStage3dBitClass> kinds; };
struct Sf2hdStage3dBitPose { int mesh = 0; bool front = false; float col = 0, row = 0, y = 0, r[9] = {}; int parts = 0, part = 0, ages = 1, upto = 1; };      // sitio en la pantalla, distancia y giro por escala
struct Sf2hdStage3dCarPose { bool on = false; int look = -1; float roll = 0, pitch = 0, heave = 0; int n = 0; Sf2hdStage3dBitPose bits[96]; };
const Sf2hdStage3dCarPose* Sf2hdStage3dCarNow();      // el cuadro vigente (NULL = no hay coche)
// La carroceria inclinada: giro alrededor del eje largo y del ancho, que pasan por el pivote. k: cuanto le toca al grupo. Se pone encima de lo que ya traiga m (3 filas de 4).
inline void Sf2hdStage3dCarLean(const Sf2hdStage3dCar& c, const Sf2hdStage3dCarPose& p, float k, float m[12])
{
	auto turn = [&](const float* w, float deg) { const float a = deg * k * 0.0174533f, s = sinf(a), n = 1 - cosf(a), x = w[0], y = w[1], R[9] = { 1 - n * y * y, n * x * y, s * y, n * x * y, 1 - n * x * x, -s * x, -s * y, s * x, 1 - n };
		for (int j = 0; j < 4; ++j) { const float v[3] = { m[j] - (j == 3 ? c.pivot[0] : 0), m[4 + j] - (j == 3 ? c.pivot[1] : 0), m[8 + j] - (j == 3 ? c.pivot[2] : 0) }; for (int i = 0; i < 3; ++i) m[i * 4 + j] = R[i * 3] * v[0] + R[i * 3 + 1] * v[1] + R[i * 3 + 2] * v[2] + (j == 3 ? c.pivot[i] : 0); } };
	turn(c.along, p.roll); turn(c.across, p.pitch); m[11] += p.heave * k;
}
#endif
#ifdef SF2HD_AUTO_LEE
#undef SF2HD_AUTO_LEE
inline bool Sf2hdStage3dCarLee(const sf2hd::json::value& doc, sf2hd::stage3d_config& core, Sf2hdStage3dCar& c)
{
	auto a = doc.get("auto"); if (!a) return true; core.spots.pages = true; using sf2hd::json::value; auto hex = [](const value* v) { return unsigned(strtoul(JsonText(v).c_str(), NULL, 16)); }; auto some = [](const value* v, float* to, size_t n) { if (v) for (size_t i = 0; i < n && i < v->items.size(); ++i) to[i] = float(JsonNum(&v->items[i], to[i])); };
	c.at = hex(a->get("objeto")); c.region = JsonText(a->get("region")); c.gone.push_back(c.region); if (auto l = a->get("tambien")) for (auto const& e : l->items) if (!JsonText(&e).empty()) c.gone.push_back(JsonText(&e)); if (auto l = a->get("dibujos")) for (auto const& e : l->items) { Sf2hdStage3dCar::Look k; auto v = e.get("es"); if (!v || v->items.size() != 2) return false; k.a = int(JsonNum(&v->items[0], 0)); k.b = int(JsonNum(&v->items[1], 0)); k.id = c.region + JsonText(e.get("region")); c.looks.push_back(k); }
	if (auto s = a->get("suspension")) { some(s->get("eje"), c.pivot, 3); some(s->get("largo"), c.along, 2); some(s->get("ancho"), c.across, 2); c.force = float(JsonNum(s->get("fuerza"), c.force)); c.limit = float(JsonNum(s->get("tope"), c.limit)); c.rider = float(JsonNum(s->get("arriba"), c.rider)); c.dry = int(JsonNum(s->get("seco"), c.dry));
		for (float* v : { c.along, c.across }) { const float l = sqrtf(v[0] * v[0] + v[1] * v[1]); if (l < 1e-4f) return false; v[0] /= l; v[1] /= l; } }
	if (auto t = a->get("trozos")) { auto q = t->get("tabla"); if (!q || q->items.size() != 3) return false; c.table = hex(&q->items[0]); c.step = int(JsonNum(&q->items[1], 0)); c.count = int(JsonNum(&q->items[2], 0)); if (c.table < 0xff0000 || c.step < 0x44 || c.count < 1 || c.count > 64 || c.table + unsigned(c.step * c.count) > 0x1000000) return false;
		core.spots.loose_off = core.spots.ids.empty(); if (auto l = t->get("sin_2d")) for (auto const& e : l->items) { const std::string s = JsonText(&e); if (!s.empty() && std::find(core.spots.ids.begin(), core.spots.ids.end(), s) == core.spots.ids.end()) core.spots.ids.push_back(s); }      // como los de "en": un sprite que ya sale como malla no se pinta
		if (auto l = t->get("clases")) for (auto const& e : l->items) { Sf2hdStage3dBitClass k; k.type = int(JsonNum(e.get("tipo"), -1)); k.sub = int(JsonNum(e.get("sub"), -1)); if (auto v = e.get("dibujo")) if (v->items.size() == 2) { k.from = hex(&v->items[0]); k.to = hex(&v->items[1]); } if (auto v = e.get("mallas")) for (auto const& i : v->items) k.mesh.push_back(int(JsonNum(&i, 0)));
			some(e.get("escala"), k.scale, 2); some(e.get("gira"), k.spin, 2); some(e.get("eje"), k.axis, 3); some(e.get("mueve"), k.move, 2); k.side = int(JsonNum(e.get("lado"), -1)); auto n = [&](const char* w) { return float(JsonNum(e.get(w), 0)); }; k.front = n("delante"); k.near_ = n("cerca"); k.open = n("abre"); k.born = n("nace"); k.y = float(JsonNum(e.get("lejos"), k.y)); k.fall = n("cae") != 0; k.still = int(n("fijo")); k.beat = (std::max)(1, int(n("ritmo"))); k.ages = (std::max)(1, int(n("edades"))); k.wait = n("desde"); k.last = n("dura"); some(e.get("centro"), k.mid, 3); some(e.get("entre"), k.span, 2); if (k.still < 0 || k.still > 128) return false; if (k.mesh.empty()) return false; c.kinds.push_back(k); } }
	c.on = c.at >= 0xff0000 && c.at < 0xffffff && !c.looks.empty() && core.spots.ids.size() <= 32; return c.on;
}
// Cuando ya estan todas las condiciones de la escena: cuales son del coche y cuales tocan con cada dibujo.
inline void Sf2hdStage3dCarMasks(const sf2hd::stage3d_config& core, Sf2hdStage3dCar& c)
{
	for (size_t k = 0; c.on && k < core.conds.size() && k < 64; ++k) { bool ours = false; for (auto const& r : c.gone) ours = ours || core.conds[k].compare(0, r.size(), r) == 0; if (!ours) continue; const std::uint64_t bit = std::uint64_t(1) << k; c.all |= bit; for (auto& l : c.looks) if (sf2hd::stage3d_names(core.conds[k], l.id)) l.mask |= bit; }
}
#endif
#ifdef SF2HD_AUTO_VIVE
#undef SF2HD_AUTO_VIVE
Sf2hdStage3dCarPose Stage3dCar;
struct Stage3dBit { unsigned char on, type, sub, life; short vx, vy, g; bool flip; unsigned draw; float x, y; };
struct Stage3dCarSnap { int n; unsigned at; int a, b, turns, left; float ride, cam; short tall[2]; Stage3dBit bits[64]; };
struct Stage3dCarHit { int n; float roll, pitch, heave; bool strong; };
struct Stage3dCarLost { int n, slot; Stage3dBit b; };
// Cada cuadro, antes de componer. La lista de sprites que se va a ver lleva SF2HD_FBNEO_GUARD_LAG cuadros de retraso respecto a la RAM: todo lo de aqui se ensena con ese mismo retraso.
void Stage3dCarTick(const Sf2hdStage3d& s)
{
	static const Sf2hdStage3d* whose = NULL; static int tick = -1; static std::vector<Stage3dCarSnap> past; static std::vector<Stage3dCarHit> hits; static std::vector<Stage3dCarLost> lost; auto const& c = s.car; auto& o = Stage3dCar; o.on = false; o.n = 0; o.look = -1; if (!c.on) { whose = NULL; return; }
	auto b = [](unsigned a) { return int(Ram8(NULL, a)); }; auto w = [&](unsigned a) { return int(short(b(a) << 8 | b(a + 1))); }; auto l = [&](unsigned a) { return unsigned(w(a) & 0xffff) << 16 | unsigned(w(a + 2) & 0xffff); }; auto rom = [](unsigned a) { return CpsRom && a < nCpsRomLen ? int((signed char)(CpsRom[a ^ 1])) : 0; };
	const unsigned at = 0xff0000u | unsigned(w(c.at) & 0xffff); if (at > 0xffff40u || !b(at)) { whose = NULL; return; }
	Stage3dCarSnap q; q.at = at; q.a = b(at + 0x91); q.b = b(at + 0x92); q.turns = b(at + 0x93); q.left = 0; for (int i = 0; i < 4; ++i) q.left += w(at + 0x80 + 2 * i); q.ride = b(at + 0x90) ? 1.0f : 0.0f; q.cam = float(w(0xff8bc4)); for (int i = 0; i < 2; ++i) q.tall[i] = short(b(i ? 0xff86be : 0xff83be) ? w((i ? 0xff86be : 0xff83be) + 10) : 0);      // left: golpes que le quedan a cada lado; baja con cada uno y se rellena al cambiar de dibujo
	for (int i = 0; i < c.count; ++i) { const unsigned p = c.table + c.step * i; auto& t = q.bits[i]; t.on = b(p) && (b(p + 2) == 2 || b(p + 2) == 4); if (!t.on) continue; t.type = (unsigned char)b(p + 0x20); t.sub = (unsigned char)b(p + 0x21); t.life = (unsigned char)b(p + 0x1e); t.vx = short(w(p + 0x3c)); t.vy = short(w(p + 0x3e)); t.g = short(w(p + 0x42)); t.flip = b(p + 0x12) != 0; t.draw = l(p + 0x1a); t.x = float(int(l(p + 6))) / 65536; t.y = float(int(l(p + 10))) / 65536; }
	const int now = b(0xff82f9), gone = tick < 0 ? 0 : int((signed char)(unsigned char)(now - tick)); tick = now;
	auto behind = [](const Stage3dCarSnap& x, const Stage3dCarSnap& y) { return x.turns != y.turns ? x.turns < y.turns : x.left > y.left; };      // x es de antes que y
	if (whose != &s || past.empty() || past.back().at != at || gone > 30 || gone < -30) { past.clear(); hits.clear(); lost.clear(); whose = &s; q.n = 1000; past.push_back(q); }
	else { q.n = past.back().n + gone; const Stage3dCarSnap top = past.back(); while (!past.empty() && (past.back().n >= q.n || behind(q, past.back()))) past.pop_back(); const int since = past.empty() ? -1 : past.back().n;
		if (gone <= 0 || behind(q, top)) { auto old = [&](int n) { return n > since; }; hits.erase(std::remove_if(hits.begin(), hits.end(), [&](const Stage3dCarHit& h) { return old(h.n); }), hits.end()); lost.erase(std::remove_if(lost.begin(), lost.end(), [&](const Stage3dCarLost& e) { return old(e.n + 1); }), lost.end()); }
		if (!past.empty()) { auto const& p = past.back(); const int d = q.n - p.n; const bool above = q.ride > 0 && p.ride < 0.02f; q.ride += (p.ride - q.ride) * expf(-float(d) / 5);
			if (q.turns != p.turns || q.left != p.left || q.a != p.a || above) {      // un golpe (o alguien que cae encima): de que lado, a que altura y si cambia de dibujo
				float tall = 0.6f; bool drop = b(at + 0x90) != 0; for (int k = 0; k < 2; ++k) { const unsigned u = k ? 0xff86be : 0xff83be; if (!b(u)) continue; const unsigned frame = l(u + 0x1a), table = l(u + 0x34); const int id = rom(frame + 0x0d); if (!id) continue; const unsigned e = table + short((rom(table + 0x0a) & 255) << 8 | (rom(table + 0x0b) & 255)) + id * 4;
					tall = (float(w(u + 10) + rom(e + 1)) - 50) / 70; drop = drop || (q.tall[k] > 48 && q.tall[k] < p.tall[k]); }
				tall = (std::max)(0.0f, (std::min)(1.0f, tall)); const bool strong = q.a != p.a; const float side = b(at + 0x54) ? -1.0f : 1.0f, vary = 0.85f + 0.3f * float((q.left * 37 + q.turns * 91) & 63) / 63, k = vary * (strong ? 1.5f : 1.0f) * c.force;
				Stage3dCarHit h = { q.n, side * k * (drop ? 2.4f : 3.4f + 1.6f * tall), k * (drop ? 3.0f : -2.3f + 4.6f * tall), drop ? -4.5f * k : -0.9f * k, strong }; if (above && q.left == p.left && q.a == p.a) { h.roll = 0; h.pitch = 1.5f; h.heave = -3; }
				if (!hits.empty() && q.n - hits.back().n <= 2) { if (strong && !hits.back().strong) { auto& e = hits.back(); e.roll *= 1.5f; e.pitch *= 1.5f; e.heave *= 1.5f; e.strong = true; } } else hits.push_back(h);
#ifdef SF2HD_AUTO_DEPURA
				if (FILE* g = fopen("auto-golpes.txt", "a")) { fprintf(g, "n %d dibujo %d,%d cambios %d quedan %d arriba %d alto %d baja %d lado %d fuerte %d -> balanceo %d cabeceo %d hunde %d (x10)%c", q.n, q.a, q.b, q.turns, q.left, b(at + 0x90), int(tall * 100), drop, b(at + 0x54), strong, int(h.roll * 10), int(h.pitch * 10), int(h.heave * 10), 10); fclose(g); }
#endif
				}
			for (int i = 0; i < c.count; ++i) { auto const& x = p.bits[i], &y = q.bits[i]; if (!x.on || (y.on && y.type == x.type && y.sub == x.sub && y.vx == x.vx && y.g == x.g && y.vy <= x.vy)) continue; bool fall = false; for (auto const& k : c.kinds) if (k.type == x.type && (k.sub < 0 || k.sub == x.sub)) { fall = k.fall; break; } if (fall && lost.size() < 24) { Stage3dCarLost e = { p.n, i, x }; lost.push_back(e); } } }
		past.push_back(q); if (past.size() > 70) past.erase(past.begin()); }
	const int see = q.n - SF2HD_FBNEO_GUARD_LAG; size_t k = past.size() - 1; while (k > 0 && past[k].n > see) --k; auto const& v = past[k]; const int late = (std::max)(0, see - v.n);      // el cuadro que se va a ver, o el mas cercano que haya
	while (!hits.empty() && hits.front().n < see - 90) hits.erase(hits.begin()); while (!lost.empty() && lost.front().n < see - 90) lost.erase(lost.begin());
	for (size_t i = 0; i < c.looks.size(); ++i) if (c.looks[i].a == v.a && c.looks[i].b <= v.b && (o.look < 0 || c.looks[i].b > c.looks[o.look].b)) o.look = int(i);
	// Resorte con amortiguador: sale deprisa, se pasa una vez y se para. Vale 1 en su punto mas alto.
	const bool dry = v.a >= c.dry; auto spring = [&](float t, float hz, float calm) { if (t <= 0) return 0.0f; if (dry) { hz *= 1.6f; calm *= 0.5f; } const float r = 6.2831853f * hz, f = atanf(r * calm); return sinf(r * t) * expf(-t / calm) / (sinf(f) * expf(-f / (r * calm))); };
	float roll = 0, pitch = 0, heave = 0; for (auto const& h : hits) { const float t = float(see - h.n) / 59.6374f; roll += h.roll * spring(t, 2.1f, 0.19f); pitch += h.pitch * spring(t, 2.5f, 0.17f); heave += h.heave * spring(t, 2.9f, 0.15f); }
	const float less = (dry ? 0.6f : 1.0f) * (1 - (1 - c.rider) * v.ride), lim = c.limit; auto cap = [](float x, float top) { return top * tanhf(x / top); }; o.roll = less * cap(roll, lim); o.pitch = less * cap(pitch, 0.7f * lim); o.heave = less * cap(heave, 7);
	auto place = [&](const Stage3dBit& t, int slot, float more) { if (o.n >= 96 || t.g <= 0) return; const Sf2hdStage3dBitClass* kind = NULL; for (auto const& e : c.kinds) if (!e.still && e.type == t.type && (e.sub < 0 || e.sub == t.sub) && t.draw >= e.from && t.draw <= e.to && (e.side < 0 || e.side == int(t.flip))) { kind = &e; break; } if (!kind) return; auto const& e = *kind;
		unsigned seed = unsigned(slot) * 2654435761u ^ unsigned(t.vx & 0xffff) * 40503u ^ unsigned(t.g) * 7919u ^ unsigned(t.type * 256 + t.sub) * 104729u; auto any = [&]() { seed ^= seed >> 15; seed *= 0x2c1b3c6du; seed ^= seed >> 12; seed *= 0x297a2d39u; seed ^= seed >> 15; return float(seed & 0xffff) / 65535; };      // siempre lo mismo para el mismo trozo
		const float vy = t.vy - t.g * more, age = (e.born - vy) / t.g, x = t.x + t.vx * more / 256, y = t.y + (t.vy * more - t.g * more * more / 2) / 256; if (y < -60) return; auto& p = o.bits[o.n++]; p.parts = 0; /* las que nacen juntas ocupan casillas seguidas: mallas distintas */ p.mesh = e.mesh[size_t(slot) % e.mesh.size()]; p.front = any() < e.front;
		float size = e.scale[0] + (e.scale[1] - e.scale[0]) * any(); if (!e.fall && t.life < 6) size *= (std::max)(0.15f, float(t.life) / 6);      // el juego los quita en el aire: se encogen en los ultimos cuadros
		const float grown = (std::max)(0.0f, e.born > 0 ? age : age + 14), out = (any() * 2 - 1) * e.open * (std::min)(1.0f, grown / 20), up = (any() * 2 - 1) * e.open * 0.6f * (std::min)(1.0f, grown / 20); p.col = x - v.cam + out + e.move[0]; p.row = 224 - y + up + e.move[1]; p.y = e.y - e.near_ * grown; if (e.born <= 0) p.y -= 14 * any();
		float ax[3] = { any() * 2 - 1, any() * 2 - 1, any() * 2 - 1 }, first = any() * 360; const float rate = e.spin[0] + (e.spin[1] - e.spin[0]) * any(); float way = any() < 0.5f ? -1.0f : 1.0f; if (e.born > 0) { first = 0; way = t.vx < 0 ? -1.0f : 1.0f; for (int i = 0; i < 3; ++i) ax[i] = e.axis[i] + 0.25f * ax[i]; }
		float len = sqrtf(ax[0] * ax[0] + ax[1] * ax[1] + ax[2] * ax[2]); if (len < 0.05f) { ax[0] = len = 1; ax[1] = ax[2] = 0; } for (float& i : ax) i /= len;
		float m[9] = { size, 0, 0, 0, size, 0, 0, 0, size }; auto turn = [&](const float* u, float deg) { const float a = deg * 0.0174533f, sn = sinf(a), cs = cosf(a), k1 = 1 - cs, X = u[0], Y = u[1], Z = u[2], R[9] = { cs + k1 * X * X, k1 * X * Y - sn * Z, k1 * X * Z + sn * Y, k1 * X * Y + sn * Z, cs + k1 * Y * Y, k1 * Y * Z - sn * X, k1 * X * Z - sn * Y, k1 * Y * Z + sn * X, cs + k1 * Z * Z }; float z[9]; for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) z[i * 3 + j] = R[i * 3] * m[j] + R[i * 3 + 1] * m[3 + j] + R[i * 3 + 2] * m[6 + j]; memcpy(m, z, sizeof(z)); };
		if (e.born <= 0) { const float z[3] = { 0, 0, 1 }; turn(z, any() * 360); } turn(ax, first + way * rate * age); const float lean[3] = { ax[1], -ax[2], ax[0] }; turn(lean, (e.born > 0 ? 0.0f : 40.0f) + way * 0.37f * rate * age); memcpy(p.r, m, sizeof(m)); };
	for (int i = 0; i < c.count; ++i) if (v.bits[i].on) for (auto const& e : c.kinds) { auto const& t = v.bits[i]; if (!e.still || o.n >= 96 || e.type != t.type || (e.sub >= 0 && e.sub != t.sub) || (e.side >= 0 && e.side != int(t.flip)) || t.x < e.span[0] || t.x > e.span[1]) continue;      // las fijas: la edad sale de la historia; si no alcanza a ver el comienzo, ya nacieron
		size_t j = k; while (j > 0 && past[j - 1].bits[i].on && past[j - 1].bits[i].type == t.type && past[j - 1].bits[i].sub == t.sub) --j; const float age = j ? float(see - past[j].n) : 1e6f, grown = (std::min)(1.0f, (age - e.wait + 1) / (std::max)(1.0f, e.last)); if (grown <= 0) continue;
		auto& p = o.bits[o.n++]; p = Sf2hdStage3dBitPose(); p.mesh = e.mesh[0]; p.parts = e.still; p.part = ((now - SF2HD_FBNEO_GUARD_LAG) & 255) / e.beat % e.still; p.ages = e.ages; p.upto = e.ages > 1 ? (std::max)(1, int(ceilf(grown * e.ages))) : 1; const float big = e.ages > 1 ? 1.0f : 1 - (1 - grown) * (1 - grown); for (int q1 = 0; q1 < 3; ++q1) { p.r[q1 * 4] = big; (&p.col)[q1] = e.mid[q1] * (1 - big); } }
	for (int i = 0; i < c.count; ++i) if (v.bits[i].on) place(v.bits[i], i, float(late)); for (auto const& e : lost) if (e.n < see - late) place(e.b, e.slot, float(see - e.n));
	o.on = true;
}
// Antes de componer: que condiciones del coche se quitan y cuales quedan, con el dibujo que dice la RAM en vez del que llegue a la pantalla.
void Stage3dCarLook(const Sf2hdStage3d& s, std::uint64_t& off, std::uint64_t& put)
{
	off = put = 0; auto const& c = s.car; if (!c.on || !Stage3dCar.on || Stage3dCar.look < 0 || !c.looks[Stage3dCar.look].mask) return; off = c.all; put = c.looks[Stage3dCar.look].mask;
}
#endif
#ifdef SF2HD_AUTO_PINTA
#undef SF2HD_AUTO_PINTA
static bool SfCarAny(const Sf2hdStage3dGroup& q) { auto p = Sf2hdStage3dCarNow(); for (int k = 0; p && k < p->n; ++k) if (p->bits[k].mesh == q.piece && p->bits[k].front == q.front) return true; return false; }
// Una vez por cada trozo de esta malla. cx0: la camara; cx: con la "mira". Queda en su columna y su fila exactas, este a la distancia que este (como los de "en").
static bool SfCarDraw(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f, float cx0, float cx, int nvert)
{
	auto o = Sf2hdStage3dCarNow(); bool ok = true; for (int k = 0; o && k < o->n && ok; ++k) { auto const& p = o->bits[k]; if (p.mesh != q.piece || p.front != q.front) continue;
		if (p.parts) { float m[12] = { p.r[0], 0, 0, p.col, 0, p.r[4], 0, p.row, 0, 0, p.r[8], p.y }; if (q.lean > 0) Sf2hdStage3dCarLean(sfStage.def->car, *o, q.lean, m); const int one = q.count / p.parts, some = one / p.ages * p.upto; pD3DDevice->SetVertexShaderConstantF(4, m, 3); ok = some < 3 || SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, nvert, q.first + one * p.part, some / 3)); continue; }      // fija: en su sitio de la escena
		const float s = d.D / (d.D + p.y), X = cx0 + (p.col - 192) * 7 / 9 / s + (cx - cx0) * (1 - 1 / s), Z = d.HC - (p.row - d.H - f.dy) / s;
		const float m[12] = { p.r[0], p.r[1], p.r[2], X, p.r[3], p.r[4], p.r[5], p.y, p.r[6], p.r[7], p.r[8], Z }; pD3DDevice->SetVertexShaderConstantF(4, m, 3); ok = SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, nvert, q.first, q.count / 3)); } return ok;
}
#endif
