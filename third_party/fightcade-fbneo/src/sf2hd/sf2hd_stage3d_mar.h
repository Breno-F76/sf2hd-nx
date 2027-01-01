// SF2HD v31 STAGE 3D: bloque "mar" de escena.json. Lo incluyen sf2hd_stage3d.h (los datos) y sf2hd_stage3d_load.h (Sf2hdStage3dMarLee, con SF2HD_MAR_LEE).
// Agua viva hasta el horizonte, con el dibujo y la cuenta del mar 2D de Ken, y espuma y salpicaduras contra los cascos. Todo sale del reloj del round (el de "recorrido"): el mismo cuadro da siempre lo mismo y no hay nada que recordar.
// Las vueltas de las olas son por cada 256 cuadros (4,3 s) y pueden llevar decimales. Sin el bloque, no se crea ni se compila nada.
#ifndef SF2HD_STAGE3D_MAR_H
#define SF2HD_STAGE3D_MAR_H
struct Sf2hdStage3dMar { bool on = false; int nwaves = 0; float wave[6][5] = {};      // olas: kx, ky, vueltas, alto, fase
	float fade = 60;      // distancia a la que las olas cortas de la malla se empiezan a apagar
	float drawn[4] = { 0.9f, 0.21f, 0.7f, 1.3f };      // "dibujo": luz media, sombra de la ola, fuerza de los destellos, corte de las crestas que brillan (los mismos numeros que el mar 2D)
	float pace[4] = { 30, 0.164f, 4.6f, 3 };      // "paso": deriva en pixeles HD, avance hacia el muelle (parte de la fila), oleaje en pixeles HD, encendidos por ciclo
	float edge[4] = { 4, 6, 5, 0.92f };      // "horizonte": borde mas alto y cuanto lo recortan las olas (pixeles HD), franjas de distancia, filas del dibujo por pixel
	float tint[4] = { 1, 1, 1, 1 };      // "tinte" y cuanta espuma hay junto a los cascos
	float strip[4] = { 2048, 0, 0.661132813f, 0.5f };      // "tira": pixeles HD de las dos tiras del dibujo, donde empieza cada copia y cuanto se encoge a lo ancho hacia el horizonte
	float level = -9, drop[4] = { 1, 0, 0, 0 }; };      // nivel del agua; salpicaduras: gravedad (unidades por vida al cuadrado)
#endif
#ifdef SF2HD_MAR_LEE
inline bool Sf2hdStage3dMarLee(const sf2hd::json::value& doc, Sf2hdStage3dMar& m)
{
	auto s = doc.get("mar"); if (!s) return true; auto some = [&](const char* k, float* v, size_t n) { if (auto a = s->get(k)) for (size_t i = 0; i < n && i < a->items.size(); ++i) v[i] = float(JsonNum(&a->items[i], v[i])); };
	if (auto w = s->get("olas")) for (auto const& t : w->items) if (m.nwaves < 6) { for (size_t i = 0; i < 5 && i < t.items.size(); ++i) m.wave[m.nwaves][i] = float(JsonNum(&t.items[i], 0)); ++m.nwaves; }
	some("dibujo", m.drawn, 4); some("paso", m.pace, 4); some("horizonte", m.edge, 4); some("tinte", m.tint, 4); some("tira", m.strip, 4); some("gotas", m.drop, 4); m.fade = float(JsonNum(s->get("lejos"), m.fade)); m.level = float(JsonNum(s->get("nivel"), m.level));
	if (m.fade <= 0 || m.edge[2] <= 0 || m.strip[0] <= 0) return false; return m.on = true;
}
#endif
