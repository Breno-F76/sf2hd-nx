// SF2HD v31: MODO 3D / MODO 2D (sf2hd.ini, mode_3d). Lo incluye sf2hd_fbneo.cpp detras de sf2hd_stage3d_load.h.
//  - 3D: escenarios en 3D y luz dinamica. El escenario que no pueda cargarse se ve en 2D plano, sin luz.
//  - 2D: fondos dibujados. No se lee, ni se decodifica, ni se sube nada de luz ni de 3D: esas carpetas pueden no existir. Lo unico propio es sf2hd/efectos-2d.
// Solo presentacion: preferencia local, no toca RAM, entradas, estados guardados ni red.
static bool bModoCargado = false;      // los datos del modo 3D ya estan apuntados (al arrancar en 3D, o la primera vez que se elige)
static std::shared_ptr<sf2hd::light_config> pPlano;      // lo que necesita un cuadro plano: variantes de color de los estallidos, particulas y cuerpos electricos

// Modo con el que se arranca. Un sf2hd.ini anterior no trae mode_3d: manda su light_on (apagada = 2D; alta o media = 3D).
static bool ModoAlArrancar()
{
	const char* e = getenv("SF2HD_MODE_3D"); if (!e || !*e) e = getenv("SF2HD_LIGHT_ON");      // la segunda, solo de pruebas
	std::string v = e && *e ? std::string(e) : Setting("SF2HD_MODE_3D", "mode_3d", ""); if (v.empty()) v = Setting("SF2HD_LIGHT_ON", "light_on", "1");
	return atoi(v.c_str()) != 0;
}
// Con el escenario en 3D, las normales y las sustituciones de su dibujo 2D no las mira nadie: ni se cargan. Quedan las de lo que la malla conserva y las de los poderes.
// Se hace una vez por escenario, cuando lo pide su primera pelea (antes el nucleo no lo tiene registrado).
static void PodaLuz3d(const std::set<int>& quiere)
{
	static std::set<int> hechos; for (int i : quiere) { if (hechos.count(i)) continue; std::set<std::string> cubre; bool sabe = false, hay = false;
		for (auto const& s : Stage3ds) if (s.core.scene == LightConfigs[size_t(i)]->scene) { hay = true; if (pCompositor->stage3d_covered(s.core.scene, s.core.keep, cubre)) sabe = true; } if (hay && !sabe) continue; hechos.insert(i);
		FILE* f = getenv("SF2HD_PODA_LOG") ? fopen(getenv("SF2HD_PODA_LOG"), "a") : NULL; int fuera = 0;      // pruebas: la lista
		std::vector<LightRef> sigue; for (auto const& r : LightPackRefs[size_t(i)]) { const bool va = cubre.count(r.key) == 0; if (va) sigue.push_back(r); else ++fuera; if (f) fprintf(f, "%s|%s|%d|%s\n", va ? "queda" : "fuera", LightConfigs[size_t(i)]->scene.c_str(), r.kind, r.file.c_str()); }
		LightPackRefs[size_t(i)].swap(sigue); if (f) fclose(f); char l[200]; _snprintf(l, sizeof(l), "sf2hd modo 3D: %s: %d mapas y sustituciones del dibujo 2D sin cargar (los tapa la malla); quedan %d", LightConfigs[size_t(i)]->scene.c_str(), fuera, (int)LightPackRefs[size_t(i)].size()); l[sizeof(l) - 1] = 0; Log(NULL, l); }
}
// Agua animada de los fondos dibujados (sf2hd/efectos-2d/agua.json; la pinta sf2hd_agua_gpu.h). Sin el archivo, el agua se ve quieta.
static std::vector<Sf2hdAgua> Aguas; static std::string szAguaShader;
static void CargaAgua(sf2hd::light_config& p)
{
	const std::string dir = "sf2hd/efectos-2d/"; std::string text; sf2hd::json::value doc; const char* e = getenv("SF2HD_AGUA_2D"); if (e && *e == '0') return;      // solo pruebas
	if (!ReadFile(NULL, (dir + "agua.json").c_str(), text) || !sf2hd::json::parser::run(text, doc)) { Log(NULL, "sf2hd modo 2D: sin agua.json, el agua va quieta"); return; }
	szAguaShader = dir + JsonText(doc.get("sombreador"));
	if (auto v = doc.get("aguas")) for (auto const& w : v->items) { Sf2hdAgua a; memset(a.caja, 0, sizeof(a.caja)); memset(a.k, 0, sizeof(a.k)); a.tecnica = JsonText(w.get("tecnica")); a.mapa = dir + JsonText(w.get("mapa"));
		if (!JsonText(w.get("mascara")).empty()) a.mascara = dir + JsonText(w.get("mascara")); const std::string m = JsonText(w.get("mezcla")); a.mezcla = m == "vapor" ? 1 : m == "suma" ? 2 : 0;
		if (auto c = w.get("caja")) for (size_t i = 0; i < c->items.size() && i < 4; ++i) a.caja[i] = int(c->items[i].number);
		if (auto k = w.get("k")) for (size_t i = 0; i < k->items.size() && i < 13; ++i) for (size_t j = 0; j < k->items[i].items.size() && j < 4; ++j) a.k[i][j] = float(k->items[i].items[j].number);
		sf2hd::agua_def d; d.scene = JsonText(w.get("escena")); d.region = JsonText(w.get("region")); d.ancla = JsonText(w.get("ancla")); d.u = float(JsonNum(w.get("u"), 0)); d.v = float(JsonNum(w.get("v"), 0)); Aguas.push_back(a); p.aguas.push_back(d); }
}
// Particulas de un cuadro plano: las mismas primitivas que con luz, sin reflejo en el piso y sin luces.
static void FillGpuFx()
{
	const sf2hd::light_packet& pk = PlanoPacket; Sf2hdGpuLight& g = GpuFx; memset(&g, 0, sizeof(g)); g.diag_frame = (int)nCurrentFrame; g.pack = -1;
	g.fx_n = pk.fx.nquads; g.fx_quads = pk.fx.nquads ? &pk.fx.quads[0].x : NULL; g.fx_ndips = min(pk.fx.ndips, 4); g.fx_par[0] = pk.fx_gain; g.fx_par[2] = pk.fx_dip;
	for (int k = 0; k < g.fx_ndips; ++k) { g.fx_dips[k][0] = pk.fx.dips[k].x; g.fx_dips[k][1] = pk.fx.dips[k].y; g.fx_dips[k][2] = pk.fx.dips[k].baja * pk.fx_dip; g.fx_dips[k][3] = pk.fx.dips[k].radio; }
}
// Datos de los cuadros planos. En 3D salen de la tabla de emisivos ya leida; en 2D, de su propia carpeta.
static void CargaPlano()
{
	if (pPlano) return; auto p = std::make_shared<sf2hd::light_config>();
	if (!LightConfigs.empty()) { auto const& q = *LightConfigs[0]; p->variants = q.variants; p->particulas = q.particulas; for (auto const& e : q.fx) if (e.second.actor) p->fx.insert(e); }
	else { std::vector<std::shared_ptr<sf2hd::light_config>> uno(1, p); std::vector<std::string> tipo(1, "fighters"); std::vector<std::vector<LightRef>> refs(1);      // la lee la misma funcion que la tabla de emisivos
		LightConfigs.swap(uno); LightKinds.swap(tipo); LightPackRefs.swap(refs); LoadFxTable("sf2hd/efectos-2d/poderes.json"); LightConfigs.swap(uno); LightKinds.swap(tipo); LightPackRefs.swap(refs);
		if (p->particulas.on) { szFxShader = "sf2hd/efectos-2d/particulas.hlsl"; const double e = atof(Setting("SF2HD_ESTELAS", "estelas", "100").c_str()); p->particulas.estelas = e < 0 ? 0.0f : e > 300 ? 3.0f : float(e / 100.0); } }
	p->on = true; CargaAgua(*p); pPlano = p;
}
static void CargaModo3d(sf2hd::compositor* c)      // c: el compositor, si ya tiene el catalogo
{
	if (bModoCargado) return; bModoCargado = true; LoadLight(); Stage3dLoad(); if (!c) return;
	for (auto& k : LightConfigs) if (k->on) c->set_light(k);
}
static void ModoLog(const char* que)
{
	PROCESS_MEMORY_COUNTERS_EX pm; memset(&pm, 0, sizeof(pm)); GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pm, sizeof(pm)); char l[256];
	_snprintf(l, sizeof(l), "sf2hd modo %s: %s (cuadro %u): %d paquetes de luz, %d mapas de luchadores apuntados, %d en memoria, %d escenarios 3D, memoria privada %.1f MB", bLightUser ? "3D" : "2D", que, (unsigned)nCurrentFrame,
		(int)LightConfigs.size(), (int)FighterRefs.size(), (int)FighterMaps.size(), (int)Stage3ds.size(), double(pm.PrivateUsage) / 1048576.0); l[sizeof(l) - 1] = 0; Log(NULL, l);
}
// Cambio en plena pelea. A 3D: se sigue viendo el fondo dibujado hasta que su malla este lista. A 2D: se sigue viendo la malla hasta que el dibujo este en memoria
// (4 s de plazo); entonces la luz se suelta entera (LightResidencyTick ya no quiere nada).
static ULONGLONG nModoPlazo = 0; static int nModoSuelta = 0;
static bool ModoVisto() { return bLightUser && !bModoSale; }      // el elegido
static void CambiaModo()
{
	if (bModoSale) { bModoSale = false; nModoSuelta = 1; return; }      // se arrepiente antes de terminar
	if (bLightUser) { bModoSale = true; nModoPlazo = GetTickCount64() + 4000; if (pCompositor) pCompositor->keep_both(true); return; }
	bLightUser = true; LARGE_INTEGER t0; QueryPerformanceCounter(&t0); const bool primera = !bModoCargado; CargaModo3d(pCompositor); bModoEspera = true;
	char l[96]; _snprintf(l, sizeof(l), "datos apuntados en %.0f ms", LightMs(t0)); l[95] = 0; ModoLog(primera ? l : "elegido");
}
static void ModoTick()      // cada cuadro, antes de Stage3dTick
{
	if (nModoSuelta > 0 && !--nModoSuelta && !bModoSale && pCompositor) pCompositor->keep_both(false);
	if (!bModoSale || (nStage3dWant >= 0 && nStage3dWant == nStage3dReady && pCompositor && pCompositor->both_missing() && GetTickCount64() < nModoPlazo)) return;
	bModoSale = bLightUser = false; nModoSuelta = 30; ModoLog("elegido");      // keep_both se suelta despues, ya sin malla ni sustituciones: asi no se tira lo recien cargado
}
