// SF2HD v31 STAGE 3D: lo que comparten el adaptador (sf2hd_fbneo.cpp, lee la descripcion) y la tarjeta (sf2hd_stage3d_gpu.h, pinta la malla).
// Formato de la carpeta sf2hd/stage3d/<nombre>/ : FORMATO-STAGE3D.txt. Nada aqui es propio de un escenario concreto.
#pragma once
#include <math.h>
#include "core/sf2hd_stage3d.h"
#include "sf2hd_stage3d_mar.h"
#include "sf2hd_stage3d_vaiven.h"
#include "sf2hd_stage3d_en.h"
#include "sf2hd_stage3d_auto.h"
#include "core/sf2hd_stage3d_manada.h"
#include <memory>

// Bloque "sol" de escena.json: donde esta y cuanto pesa cada parte. force las multiplica a todas.
struct Sf2hdStage3dSun { bool on = false, dawn = false; float pos[3] = {}, color[3] = { 1, 0.62f, 0.3f }, glint[3] = { 1, 0.86f, 0.66f }, radius = 7, force = 1;
	float halo = 1, air = 0, beams = 0, streak = 0, star = 0, lens = 0, glints = 1, glow = 1, mirror = 0.3f, fighters = 0.4f, hidden = 0.3f, floor = 177, water = 1, fan = 0, chain = 0; bool rich() const { return !dawn && (fan > 0 || chain > 0); } };      // fan, chain: rayos en abanico ("abanico", sustituyen a "rayos") y cadena de destellos de lente ("cadena") del estilo normal; dawn: el otro estilo ("alba"); floor: fila donde empieza el piso, para sus haces; water: reflejo del sol en el agua de detras
// "recorrido" de un grupo: va de from a to en `lasts` segundos, cada `every`, la primera vez a los `first`. way: 0 siempre, 1 solo las idas (pasadas pares), 2 solo las vueltas (impares, de to a from).
// Sus vertices van alrededor del origen. wheel: ademas gira en el plano XZ alrededor de (cx, cz) con radio r.
struct Sf2hdStage3dPath { Sf2hdStage3dSway bob;      /* "vaiven" */ bool on = false; float from[3] = {}, to[3] = {}, every = 30, lasts = 6, first = 9; int way = 0; float cx = 0, cz = 0, r = 0;
	// "puntos" (en vez de desde / hasta): la ruta, punto a punto con su segundo. El modelo mira hacia +X y gira solo hacia donde va (turn = false: no gira). Una ruta por pasada: no se recorre al reves.
	struct Point { float t, v[4]; }; std::vector<Point> points; bool turn = true;      // v = x, y, z y lo andado hasta ahi (para las ruedas)
	float steer = 0, base = 0;      // "timon": a que lado (y) esta el eje de esta rueda y la distancia entre ejes: se tuerce lo que pide la curva
	float sway[6] = {}; };      // "balanceo": lo que sube y baja, grados de vaiven, veces por segundo, grados hacia fuera por cada 100 de aceleracion en la curva, lo mismo al frenar, altura del eje
// Bloque "sigue": un cuerpo largo que se desliza por un camino cerrado (sf2hd_stage3d_follow.h). go: parte del camino que avanza en `secs` segundos (0 = pausa: la cabeza se separa `lift`, se mece `sway` y saca la lengua en los segundos `tongue`).
struct Sf2hdStage3dLeg { float go = 0, secs = 1, lift = 10, sway = 3; std::vector<float> tongue; float look[2] = { 0, 0 }; };      // look: en una pausa, desde que segundo voltea la cabeza hacia la pantalla y cuanto se queda mirando
struct Sf2hdStage3dBody { bool on = false; std::string file; float length = 0, radius = 1, flat = 0.84f, stiff = 15, head = 37, start = 0, offset = 0, wet[3] = { 0.30f, -0.62f, 0.72f }, wave[3] = { 0, 118, 5.2f }, neck = 62, arch = 0, shade[2] = { 1.45f, 0 }, gloss[20] = {}, thick_at[16] = { 0 }, thick[16] = { 1 }; int nthick = 1; bool shiny = false; std::vector<Sf2hdStage3dLeg> legs; float look_turn = 1, look_neck = 40, look_to[3] = { 0.15f, -1, -0.33f }, look_level = 0.85f; };      // wave: onda que lo recorre siempre (ancho, largo, segundos); neck, arch: cuello que se levanta y cuanto sube; shade: ancho y caida de su sombra; gloss: piel mojada (5 constantes del sombreador), wet: hacia donde mira la piel que refleja el cielo
// Bloque "manada": animales con huesos (sf2hd_stage3d_manada.h). De cada uno: su sitio, y donde apunta el juego (RAM, solo lectura) que esta levantando la trompa.
struct Sf2hdStage3dAnimal { float at[3] = {}, scale = 1, shift = 0; bool mirror = false; float tone[8] = { 1, 1, 1, 0, 0, 0, 0, 0 }; unsigned card = 0; int cry = -1, over[2] = { -1, -1 }, soon = 0; std::vector<unsigned> cry_up, over_up, over_soon; };      // tone: color y aire (el ultimo de los 4 primeros mezcla con los 3 siguientes); card: su ficha; cry, over: estados del barrito y del bucle del final, con los punteros de dibujo en los que sube; soon: cuadros antes de cambiar de dibujo en que ya sube
struct Sf2hdStage3dHerd { bool on = false; std::string file; std::vector<unsigned> seed; float light[9][4] = {}, spot = 0, foot = 0, foot_r = 22, hind[2][2] = {}; std::vector<Sf2hdStage3dAnimal> who; };      // seed: bytes de RAM que no cambian en todo el round; light: constantes del sombreador; spot, foot: fuerza de la sombra de la trompa y de cada pata; foot_r: su radio; hind: donde pisan las de atras (las de delante salen de sus huesos)
struct Sf2hdStage3dHerdPose { int n = 0, nspots = 0; float bones[8][90][4], gesture[8][4], spots[64][4]; };      // lo que hay que pintar en este cuadro. spots: x, y, radio y fuerza
// Bloque "lluvia" (sf2hd_stage3d_rain.h). Mandos: cantidad, inclinacion, velocidad, mojado, salpicaduras, niebla y rayo; 0 = nada de eso.
struct Sf2hdStage3dRain { bool on = false; int tex = 0; float amount = 1, slant = 0.25f, speed = 1, wet = 1, splash = 1, fog = 1, flash = 1, body = 1;
	float drop[3] = { 0.66f, 0.76f, 0.92f }, solid[3] = { 1, 1, 1 }, floor[3] = { 1, 1, 1 }, sky[3] = { 1, 1, 1 }, cloud[3] = { 1, 1, 1 };      // color de la gota; tinte de cada parte del escenario cuando llueve
	float moon[3] = { 0, 6000, 600 }, moon_radius = 30, halo = 0.3f, halo_radius = 40, shine = 1, gloss[3] = { 0.6f, 0.72f, 0.95f };      // la luna: sitio, hasta donde aclara las gotas, bruma a su alrededor, brillo que deja en lo mojado
	struct Lamp { float at[3], reach; }; std::vector<Lamp> lamps; float lamp[3] = { 1, 0.5f, 0.16f }, streak = 0.5f;      // lamparas: tinen las gotas y dejan un reflejo roto en el piso
	float mist[3] = { 0.30f, 0.37f, 0.50f }, fog_rows[2] = { 88, 124 }, fog_from = 420, flash_at[3] = { 0, 6000, 200 }, flash_radius = 60, flash_color[3] = { 0.5f, 0.58f, 0.95f }, more_time = 0, more_up = 0, more_dense = 0.9f;      // more: segunda pasada de nubes (segundos de adelanto, cuanto sube, cuanto tapa)
	struct Thread { float x, y, top, bottom, size; }; std::vector<Thread> threads; struct Crest { float a[3], b[3], length, tall, veil; }; std::vector<Crest> crests;      // hilos de agua que caen de un alero (size 1 = chorro seguido, menos = gotas sueltas); tramos donde saltan mas salpicaduras, con su cortina de rebote (tall = alto, veil = fuerza)
	std::string loop, roll[4]; double loop_seconds = 0; float loop_volume = 1, roll_volume[4] = { 1, 1, 1, 1 }; int rolls = 0; };      // sonido (sf2hd_rain_sound.h)
// "tono": color de un grupo. gain = 3 filas de matriz (rgb) y lo que suma; air = color del aire y su fuerza; air_at = desde que distancia (y), 1 / tramo, altura a la que se acaba y 1 / lo que tarda en irse.
struct Sf2hdStage3dTone { float gain[3][4] = { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } }, air[4] = { 0, 0, 0, 0 }, air_at[4] = { 0, 1, 1e6f, 1 }; };
// "letreros": objetos que ponemos nosotros y se rompen. Solo presentacion: se lee la RAM y la ROM, no se escribe nada.
struct Sf2hdStage3dSignDef { bool on = false; int n = 0; float x[2] = {}, box[4] = { 0, 56, 16, 54 }, ground = 40, wait = 0.1f, volume = 1; int sample = -1; };      // sitio de cada uno (columna de la RAM), su caja (dx, dy, medio ancho, medio alto), fila del suelo en la RAM, segundos del golpe a la rotura y muestra del chip de voz
struct Sf2hdStage3dSigns { float hit[2] = { -1, -1 }, dir[2] = { 1, 1 }; };      // en que segundo del round lo tocaron (-1 = entero) y hacia donde
const Sf2hdStage3dSigns& Sf2hdStage3dSignsNow(); void Sf2hdSignSound(int sample, float volume);      // la segunda, en sf2hd_rain_sound.h
struct Sf2hdStage3dGroup { Sf2hdStage3dAt at;      /* "en" */ int piece = -1; float lean = 0;      /* "pieza", "amortigua" */ int sign = -1, sign_part = 0; float fly[11] = {}, sign_wait = 0;      /* "letrero": cual y que parte (0 entero, 1 restos, 2 pedazo, 3 sombra de un pedazo: va debajo de el, crece al bajar y se queda). fly: centro, velocidad, grados al caer, altura en el piso y segundos que dura */ Sf2hdStage3dTone tone; int round = 0;      /* "ronda": 1 no sale en el segundo round, 2 solo en el */ std::vector<char> show; float show_step = 1;      /* "cuadros": en que pasos del turno se ve */
	 bool faced = false; float face[2] = {};      /* "de_frente": eje (X, Y) de una pieza redonda que se ve siempre de frente */ int stuck = 0;      /* "pegado": se corre lo mismo que esa region 2D (1 = la primera de la lista) y solo sale si esta a la vista */ int sea = 0;      /* "mar": 1 superficie del agua, 2 salpicaduras */ int rain = 0; float clear = 0;      /* "color_poder": 0 = la luz de los poderes toma el color de la superficie; 1 = conserva el suyo (la veta sigue ahi) */ std::vector<int> herd; bool herd_spots = false; int pool = 0, pool_tex = -1; float tile[4] = { 10, 0, 10, 0 }, glaze = 0; std::string name;      // pool ("piscina"): 1 agua, 2 lamina que rebosa, 3 espuma, 4 azulejo vidriado, 5 vapor (sf2hd_stage3d_pool.h)
	 int tex = 0, map = -1, relief = -1, mode = 0; float map_max = 1.0f; unsigned first = 0, count = 0;      // mode: 0 opaco, 1 cielo, 2 alfa
	int counter = -1; float spin = 0; bool spin_v = false; std::uint64_t nots = 0;      /* "si_no" */ std::uint64_t conds = 0; float powers = 1.0f; bool dull = false, water = false; float mrow = 0;      /* "reflejo_fila" */ int part = 0; float sun = 0; bool mirror = false; float day[3] = {}; Sf2hdStage3dPath path; int sun_cover = -1; bool front = false, solid = false; };      // solid ("rayos": 0): los haces del sol no se pintan encima.      // front ("delante"): encima de los luchadores y debajo del marcador.      // part: 1 cuerpo, 2 lengua, 3 sombra de lo que se desliza. sun: destellos del sol; mirror: reflejo del sol en una superficie (usa su posicion, no la direccion); day ("sol_luz"): luz del sol sobre las caras que lo miran, para lo que gira; sun_cover: 0 = el sol la atraviesa (niebla, hojas lejanas), -1 = segun el modo
struct Sf2hdStage3d { std::shared_ptr<Sf2hdStage3d> second; float who_amb[3] = { 1, 1, 1 }, who_sun[3] = { 1, 1, 1 }, who_rim[3] = { 1, 1, 1 }, who_top[3] = { 0, 0, 0 }, who_topdir[3] = { 0, 0, 0 }, who_dir[3] = { 0, 0, 0 }, who_body[3] = { 1, 1, 1 }; float who_fill = -1, who_back[16] = {}; bool who_ontop = false, who_onturn = false, who_onsun = false; bool toned = false;      /* second: el mismo escenario con su bloque "ronda2" puesto encima; toned: algun grupo lleva "tono" */ Sf2hdStage3dMar mar; std::string name, dir, mesh; sf2hd::stage3d_config core; std::vector<std::string> files; std::vector<Sf2hdStage3dGroup> groups;
	float zfar = 24000;      // "camara": { "lejos" }
	float D = 480, HC = 120.2f, H = 84.8f, center = 0;      // camara (unidades: 1 = una fila nativa)
	float depth = 0.33f, reach = 1, force = 1, sheet = 0.6f, peak = 0, spread = 1, puddle = 1;      // luz de los poderes; pool: cuanto queda del charco que pinta en el piso la luz 2D
	float sharp = 0;      // nitidez: cuanto se adelanta el mipmap de las texturas (0 = normal; 0.5 con texturas mas finas que el lienzo)
	bool pool = false; float pool_c[8] = { 0.5f, 0.5f, 1, 0.2f, 1, 1, 1, 1 }, pool_box[5] = { -231, 560, 191, 137, 485 };      // "piscina" de la escena: reflejo, causticas, caudal, vapor, espuma, luz (r, g, b); caja del mural que refleja (x, ancho, z de arriba, alto, y de la pared)
	int streaks = 0; bool polish = false; float shine[8] = {};      /* "pulido" */ float streak[6][4] = {};      // "estelas" del agua: faroles (X, escala por pares), color por fuerza y ancho, filas
	int water_map = -1, water_clock = -1; float reflect = 1, tone[3] = { 0.4f, 0.45f, 0.5f }, sky[3] = { 0, 0, 0 }, box[4] = { -520, 520, 0.55f, 1.16f };      // agua: mapa, reloj, fuerza del reflejo, tono fijo sin reflejo vivo, color que se refleja donde ya no hay malla, caja del mapa (X, X, s, s)
	unsigned clock[3] = { 0xff8abe, 0xff8abf, 0xff82f9 }; int clockStart = 99, clockRate = 40; bool moves = false;      // reloj del round (segundos en BCD, su cuenta por cuadros) y contador de cuadros; moves: hay algo que se mueve solo
	Sf2hdStage3dCar car;      /* "auto" */ Sf2hdStage3dSignDef signs; Sf2hdStage3dSun sun; Sf2hdStage3dBody body; Sf2hdStage3dHerd herd; Sf2hdStage3dRain rain; bool bad = false; };
inline const Sf2hdStage3d& Sf2hdStage3dNow(const Sf2hdStage3d& d, const sf2hd::stage3d_frame& f) { return f.second && d.second ? *d.second : d; }      // el que toca en este cuadro
float Sf2hdRainFlashAt(int n); void Sf2hdRainSoundLoad(const std::string& loop, double seconds, double volume, const std::string* rolls, const float* volumes, int n); void Sf2hdRainSoundFrame(bool rain, float t);      // sf2hd_rain_sound.h, dentro de sf2hd_music.cpp
// Un pedazo t segundos despues de romperse: parabola, un rebote y se queda tumbado. dir = -1: lo mismo visto en un espejo.
inline void Sf2hdStage3dFly(const float* q, float t, float dir, float m[12])
{
	const float G = 620, fall = q[2] - q[9], v = sqrtf((q[5] * q[5] + 2 * G * fall) > 1 ? q[5] * q[5] + 2 * G * fall : 1.0f), land = (q[5] + v) / G > 0.01f ? (q[5] + v) / G : 0.01f, up = 0.26f * v, hop = 2 * up / G; float z = q[9], go = land + 0.4f * hop, a = 1;
	if (t < land) { z = q[2] + q[5] * t - G / 2 * t * t; go = t; a = t / land; } else if (t < land + hop) { const float u = t - land; z = q[9] + up * u - G / 2 * u * u; go = land + 0.4f * u; }
	float k = 1; if (q[10] > 0 && t > 0.7f * q[10]) { k = (q[10] - t) / (0.3f * q[10]); if (k < 0) k = 0; }
	for (int i = 0; i < 12; ++i) m[i] = i % 5 ? 0.0f : k; const float rad = 0.0174533f * a, w[3] = { q[6] * rad, q[7] * rad * dir, q[8] * rad * dir };
	auto turn = [&](int i, int j, float r) { const float s = sinf(r), c = cosf(r); for (int e = 0; e < 4; ++e) { const float x = m[i * 4 + e], y = m[j * 4 + e]; m[i * 4 + e] = x * c - y * s; m[j * 4 + e] = x * s + y * c; } }; turn(1, 2, w[0]); turn(2, 0, w[1]); turn(0, 1, w[2]);
	const float to[3] = { q[0] + dir * q[3] * go, q[1] + q[4] * go, z }; for (int i = 0; i < 3; ++i) m[i * 4 + 3] = to[i] - (m[i * 4] * q[0] + m[i * 4 + 1] * q[1] + m[i * 4 + 2] * q[2]);
}
struct Sf2hdStage3dData { std::shared_ptr<sf2hd::manada> herd; bool ok = false; std::string error; std::vector<unsigned char> mesh, path; std::vector<std::vector<unsigned char>> files; double ms = 0; };

// Sitio de un recorrido en el segundo t de la pasada: posicion, velocidad y lo andado. Curva suave por los puntos; todo sale de t.
inline void Sf2hdStage3dWalk(const Sf2hdStage3dPath& p, float t, float pos[4], float vel[2])
{
	auto const& q = p.points; const int n = int(q.size()); t = t < q[0].t ? q[0].t : t > q[n - 1].t ? q[n - 1].t : t; int k = 0; while (k < n - 2 && t > q[k + 1].t) ++k;
	const float h = q[k + 1].t - q[k].t, u = (t - q[k].t) / h, u2 = u * u, u3 = u2 * u; auto slope = [&](int i, int c) { const int a = i ? i - 1 : 0, b = i < n - 1 ? i + 1 : i; return (q[b].v[c] - q[a].v[c]) / (q[b].t - q[a].t) * h; };
	for (int c = 0; c < 4; ++c) { const float a = q[k].v[c], b = q[k + 1].v[c], s = slope(k, c), e = slope(k + 1, c); pos[c] = a * (2 * u3 - 3 * u2 + 1) + s * (u3 - 2 * u2 + u) + b * (3 * u2 - 2 * u3) + e * (u3 - u2);
		if (c < 2) vel[c] = (a * (6 * u2 - 6 * u) + s * (3 * u2 - 4 * u + 1) + b * (6 * u - 6 * u2) + e * (3 * u2 - 2 * u)) / h; }
}
// La matriz (3 filas de 4) de un grupo en este cuadro. false = no toca verlo. Sin memoria de otros cuadros: con el mismo reloj sale lo mismo.
inline bool Sf2hdStage3dMatrix(const Sf2hdStage3dPath& p, float time, float m[12])
{
	for (int i = 0; i < 12; ++i) m[i] = i % 5 ? 0.0f : 1.0f; if (p.bob.on) { Sf2hdStage3dSwayMatrix(p.bob, time, m); return true; } if (!p.on) return true;
	const float t = time - p.first; const int n = t < 0 ? -1 : int(t / p.every); float u = (t - n * p.every) / p.lasts; if (n < 0 || u > 1 || (p.way && p.way != 1 + (n & 1))) return false;
	auto turn = [&](int a, int b, float angle) { const float s = sinf(angle), c = cosf(angle); for (int k = 0; k < 4; ++k) { const float x = m[a * 4 + k], y = m[b * 4 + k]; m[a * 4 + k] = x * c - y * s; m[b * 4 + k] = x * s + y * c; } };      // gira lo ya puesto en el plano ab
	auto move = [&](float x, float y, float z) { m[3] += x; m[7] += y; m[11] += z; }; auto wheel = [&](float gone) { if (p.r > 0) { move(-p.cx, 0, -p.cz); turn(0, 2, -gone / p.r); move(p.cx, 0, p.cz); } };
	if (p.points.empty()) { if (p.way == 2) u = 1 - u; float c[3]; for (int i = 0; i < 3; ++i) c[i] = p.from[i] + (p.to[i] - p.from[i]) * u; wheel(c[0] - p.from[0]); move(c[0], c[1], c[2]); return true; }
	const float at = u * p.lasts, step = 0.12f, rad = 0.0174533f; float pos[4], v[2], x[4], a[2], b[2]; Sf2hdStage3dWalk(p, at, pos, v); if (!p.turn) { move(pos[0], pos[1], pos[2]); return true; }
	Sf2hdStage3dWalk(p, at - step, x, a); Sf2hdStage3dWalk(p, at + step, x, b); const float speed = sqrtf(v[0] * v[0] + v[1] * v[1]), push = (sqrtf(b[0] * b[0] + b[1] * b[1]) - sqrtf(a[0] * a[0] + a[1] * a[1])) / (2 * step), bend = atan2f(a[0] * b[1] - a[1] * b[0], a[0] * b[0] + a[1] * b[1]) / (2 * step);
	wheel(pos[3]); if (p.base > 0) { move(-p.cx, -p.steer, 0); turn(0, 1, atanf(p.base * bend / (speed + 1))); move(p.cx, p.steer, 0); }
	if (p.sway[2] > 0) { const float w = 6.2831853f * p.sway[2] * at, k = 0.4f + 0.6f * (speed < 150 ? speed / 150 : 1); move(0, 0, -p.sway[5]);
		turn(1, 2, rad * (k * p.sway[1] * 0.7f * (0.6f * sinf(0.61f * w + 2.1f) + 0.4f * sinf(1.37f * w)) + p.sway[3] * speed * bend / 100)); turn(0, 2, rad * (k * p.sway[1] * (0.6f * sinf(0.83f * w + 0.7f) + 0.4f * sinf(1.9f * w)) + p.sway[4] * push / 100));
		move(0, 0, p.sway[5] + k * p.sway[0] * (0.65f * sinf(w) + 0.35f * sinf(1.73f * w + 1.3f))); }
	turn(0, 1, atan2f(v[1], v[0])); move(pos[0], pos[1], pos[2]); return true;
}

const Sf2hdStage3d* Sf2hdStage3dWanted(int* index);                 // el de la pelea vigente (NULL = ninguno)
void Sf2hdStage3dState(int index, int state, const char* text);      // la tarjeta avisa: 1 listo, 0 no, -1 fallo (se queda el 2D)
void Sf2hdStage3dRead(const Sf2hdStage3d& def, Sf2hdStage3dData& out);      // lee sus archivos; cualquier hilo
const sf2hd::stage3d_frame* Sf2hdStage3dFrame();                    // lo que hay que pintar en el cuadro vigente (NULL = nada)
bool Sf2hdStage3dMirror();                                           // reflejo vivo en el agua: solo con la luz en ALTA
void Sf2hdStage3dHerdUse(const std::shared_ptr<sf2hd::manada>& m);    // la tarjeta ya tiene sus mallas (NULL = las suelta)
const Sf2hdStage3dHerdPose* Sf2hdStage3dHerdNow();                  // la postura del cuadro vigente (NULL = no hay animales)
int Sf2hdStage3dCount();                                            // cuantos hay instalados
int Sf2hdStage3dFine();                                             // detalle fino a la resolucion de la ventana (stage_3d_nitidez): 0 no, 1 con la luz encendida, 2 siempre
int Sf2hdStage3dSamples();                                          // muestras por pixel pedidas (stage_3d_aa)
