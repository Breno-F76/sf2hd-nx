// SF2HD v31 STAGE 3D: "vaiven", un barco (o lo que flote) que se mece entero con la marea. Bloque "vaivenes" de escena.json y, en cada grupo, "vaiven": su nombre.
// Rigido: sube y baja, se inclina de costado (alrededor de X) y cabecea (alrededor de Y) sobre un mismo punto. "nivel" = altura media respecto a la malla. Cada movimiento es la suma de hasta 3 ondas [cuanto, segundos, fase], con
// decimales, sin escalones. Sale del reloj del round (el de "recorrido"): el mismo cuadro da siempre lo mismo, asi que la repeticion y el online no cambian.
// "cede": [punto del barco, punto del muelle] = una amarra: la punta del barco va con el y la del muelle no se mueve.
#ifndef SF2HD_STAGE3D_VAIVEN_H
#define SF2HD_STAGE3D_VAIVEN_H
#include <math.h>
struct Sf2hdStage3dSway { bool on = false, rope = false; float at[3] = {}, level = 0, heave[3][3] = {}, roll[3][3] = {}, pitch[3][3] = {}, ship[3] = {}, quay[3] = {}; };
inline void Sf2hdStage3dSwayMatrix(const Sf2hdStage3dSway& w, float time, float m[12])
{
	auto sum = [&](const float (&o)[3][3]) { double v = 0; for (auto const& k : o) if (k[1] > 0) v += k[0] * sin(6.283185307 * fmod(time / double(k[1]), 1.0) + k[2]); return v; };
	const double g = 0.01745329252, z = w.level + sum(w.heave), a = g * sum(w.roll), b = g * sum(w.pitch), ca = cos(a), sa = sin(a), cb = cos(b), sb = sin(b);
	const double r[9] = { cb, 0, -sb, -sa * sb, ca, -sa * cb, ca * sb, sa, ca * cb };      // primero cabecea (la proa, hacia +X, sube) y luego se inclina (lo alto, hacia la camara)
	for (int i = 0; i < 3; ++i) { double d = w.at[i] + (i == 2 ? z : 0); for (int j = 0; j < 3; ++j) { m[i * 4 + j] = float(r[i * 3 + j]); d -= r[i * 3 + j] * w.at[j]; } m[i * 4 + 3] = float(d); }
	if (!w.rope) return; float d[3], k[3], l = 0, q = 0;
	for (int i = 0; i < 3; ++i) { d[i] = m[i * 4 + 3] - w.ship[i]; for (int j = 0; j < 3; ++j) d[i] += m[i * 4 + j] * w.ship[j]; k[i] = w.ship[i] - w.quay[i]; l += k[i] * k[i]; }
	for (int i = 0; i < 3; ++i) { k[i] /= l; q += k[i] * w.quay[i]; } for (int i = 0; i < 3; ++i) { for (int j = 0; j < 3; ++j) m[i * 4 + j] = (i == j ? 1.0f : 0.0f) + d[i] * k[j]; m[i * 4 + 3] = -d[i] * q; }
}
#endif
#ifdef SF2HD_VAIVEN_LEE
inline bool Sf2hdStage3dSwayLee(const sf2hd::json::value& doc, const sf2hd::json::value& g, Sf2hdStage3dSway& w)      // false = el grupo pide un vaiven que no existe o no vale
{
	auto a = g.get("vaiven"); if (!a) return true; auto all = doc.get("vaivenes"); auto s = all ? all->get(JsonText(a).c_str()) : NULL; if (!s) return false;
	auto three = [&](const sf2hd::json::value* v, float* o) { if (v) for (size_t i = 0; i < 3 && i < v->items.size(); ++i) o[i] = float(JsonNum(&v->items[i], 0)); }; auto waves = [&](const char* k, float (&o)[3][3]) { if (auto v = s->get(k)) for (size_t i = 0; i < 3 && i < v->items.size(); ++i) three(&v->items[i], o[i]); };
	three(s->get("eje"), w.at); w.level = float(JsonNum(s->get("nivel"), 0)); waves("sube", w.heave); waves("costado", w.roll); waves("cabeceo", w.pitch); w.on = true;
	if (auto c = g.get("cede")) { if (c->items.size() < 2) return false; three(&c->items[0], w.ship); three(&c->items[1], w.quay); float l = 0; for (int i = 0; i < 3; ++i) l += (w.ship[i] - w.quay[i]) * (w.ship[i] - w.quay[i]); if (l < 1) return false; w.rope = true; } return true;
}
#endif
