// SF2HD v31, MODO 2D: agua animada (lo incluye sf2hd_paint_gpu.h). Cada entrada de agua.json se pinta en su rectangulo (tijera) justo despues de la orden del
// escenario a la que pertenece: luchadores y objetos la tapan solos. No lee el lienzo, no guarda nada del cuadro anterior y si falta algo se ve el dibujo quieto.
#pragma once
extern int Sf2hdAguaN(); extern const Sf2hdAgua* Sf2hdAguaAt(int i); extern const char* Sf2hdAguaShader(); extern bool Sf2hdAguaHaceFalta(int i);

struct SfAguaDibujo { IDirect3DTexture9* t; unsigned visto; };
static std::map<std::string, SfAguaDibujo> sfAguaTex; static std::vector<IDirect3DPixelShader9*> sfAguaPs; static bool sfAguaListo = false; static unsigned sfAguaReloj = 0;
static void SfAguaRelease() { for (auto& e : sfAguaTex) RELEASE(e.second.t) sfAguaTex.clear(); for (auto& p : sfAguaPs) RELEASE(p) sfAguaPs.clear(); sfAguaListo = false; }
static IDirect3DTexture9* SfAguaDame(const std::string& f) { if (f.empty()) return NULL; auto k = sfAguaTex.find(f); if (k == sfAguaTex.end()) return NULL; k->second.visto = sfAguaReloj; return k->second.t; }
// Una vez por cuadro: sombreadores al empezar y, por adelantado, los dibujos del escenario que se esta cargando (uno por cuadro). Suelta los que llevan un minuto sin usarse.
static void SfAguaTick()
{
	++sfAguaReloj; const int n = Sf2hdAguaN(); if (!n) return;
	if (!sfAguaListo) { sfAguaListo = true; sfAguaPs.assign(size_t(n), (IDirect3DPixelShader9*)NULL); std::string src, code, err; FILE* f = fopen(Sf2hdAguaShader(), "rb"); if (!f) { SfLitLog("agua 2D: falta el sombreador"); return; }
		char buf[16384]; size_t k; while ((k = fread(buf, 1, sizeof(buf), f)) > 0) src.append(buf, k); fclose(f);
		for (int i = 0; i < n; ++i) { const Sf2hdAgua& a = *Sf2hdAguaAt(i); for (int j = 0; j < i && !sfAguaPs[i]; ++j) if (sfAguaPs[j] && Sf2hdAguaAt(j)->tecnica == a.tecnica) { sfAguaPs[i] = sfAguaPs[j]; sfAguaPs[i]->AddRef(); }
			if (!sfAguaPs[i] && (!SfCompile(src, a.tecnica.c_str(), "ps_3_0", code, err) || FAILED(pD3DDevice->CreatePixelShader((const DWORD*)code.data(), &sfAguaPs[i])))) { sfAguaPs[i] = NULL; SfLitLog(("agua 2D: no compila " + a.tecnica + ": " + err).c_str()); } } }
	bool cargado = false; for (int i = 0; i < n; ++i) { if (!Sf2hdAguaHaceFalta(i)) continue; const Sf2hdAgua& a = *Sf2hdAguaAt(i); const std::string* q[2] = { &a.mapa, &a.mascara };
		for (int j = 0; j < 2; ++j) { if (q[j]->empty()) continue; if (sfAguaTex.count(*q[j])) { SfAguaDame(*q[j]); continue; } if (cargado) continue; SfAguaDibujo d = { SfLitLoadPng(*q[j]), sfAguaReloj }; sfAguaTex[*q[j]] = d; cargado = true; } }
	for (auto k = sfAguaTex.begin(); k != sfAguaTex.end();) { if (sfAguaReloj - k->second.visto > 3600) { RELEASE(k->second.t) k = sfAguaTex.erase(k); } else ++k; }
}
// Pinta una. s, c = la orden de su region (sus rectangulos llevan los texeles exactos). Deja la tarjeta como estaba salvo textura 0, sombreador y constantes c0, c10..c28.
static bool SfPaintAgua(const sf2hd::gpu_list& L, const sf2hd::gpu_cmd& c, const SfPaintSrc& s, const sf2hd::agua_cmd& w)
{
	const Sf2hdAgua* a = Sf2hdAguaAt(w.cual); if (!a || w.cual >= (int)sfAguaPs.size() || !sfAguaPs[w.cual]) return true; IDirect3DTexture9 *mapa = SfAguaDame(a->mapa), *masc = SfAguaDame(a->mascara); if (!mapa || (!a->mascara.empty() && !masc)) return true;
	RECT r = { max(0L, LONG(floorf(w.x)) + a->caja[0]), max(0L, LONG(floorf(w.y)) + a->caja[1]), min(LONG(SFPT_VW), LONG(ceilf(w.x)) + a->caja[2]), min(LONG(SFPT_VH), LONG(ceilf(w.y)) + a->caja[3]) }; if (r.left >= r.right || r.top >= r.bottom) return true;
	const float one[4] = { 1, 1, 0, 0 }, c0[4] = { 0, (s.row + 0.5f) / SFPT_ROWS, 0, 0 }, cs[3][4] = { { 1.0f / s.w, 1.0f / s.h, 0, 0 }, { w.cuadro / 256.0f, w.s3x, w.s3y, 0 }, { w.x, w.y, 0, 0 } };
	pD3DDevice->SetScissorRect(&r); pD3DDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE); pD3DDevice->SetTexture(0, s.t); pD3DDevice->SetTexture(4, mapa); pD3DDevice->SetTexture(5, masc);
	for (int i = 4; i < 6; ++i) { pD3DDevice->SetSamplerState(i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR); pD3DDevice->SetSamplerState(i, D3DSAMP_MIPFILTER, D3DTEXF_NONE); pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP); pD3DDevice->SetSamplerState(i, D3DSAMP_SRGBTEXTURE, FALSE); }
	pD3DDevice->SetVertexShaderConstantF(1, one, 1); pD3DDevice->SetPixelShader(sfAguaPs[w.cual]); pD3DDevice->SetPixelShaderConstantF(0, c0, 1); pD3DDevice->SetPixelShaderConstantF(10, cs[0], 3); pD3DDevice->SetPixelShaderConstantF(16, a->k[0], 13);
	bool ok = true;
	if (!a->mezcla) { pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE); ok = SfPaintGeometry(L, c, s, SfPaintFlush); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); }
	else { pD3DDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, TRUE); if (a->mezcla == 2) { pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE); } pD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 7);
		SfPaintQuad(float(r.left), float(r.top), float(r.right), float(r.bottom), 0, 0, 1, 1); ok = SfPaintFlush();
		pD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 15); pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA); pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA); pD3DDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE); }
	pD3DDevice->SetTexture(4, NULL); pD3DDevice->SetTexture(5, NULL); pD3DDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE); return ok;
}
// Silueta de los luchadores (alfa = su material) para las estelas que pasan por detras. Solo cuando el cuadro lleva alguna: 8 MB la primera vez.
static bool SfPaintSilueta(const sf2hd::gpu_list& L, const std::vector<SfPaintSrc>& src)
{
	using namespace sf2hd; SfPaintGpu& p = sfPaint; if (!p.aux && FAILED(pD3DDevice->CreateTexture(SFPT_W, SFPT_H, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &p.aux, NULL))) { p.aux = NULL; return false; }
	if (!SfPaintTarget(p.aux, SFPT_VW, SFPT_VH) || FAILED(pD3DDevice->Clear(0, NULL, D3DCLEAR_TARGET, 0, 0, 0))) return false; const float one[4] = { 1, 1, 0, 0 }; pD3DDevice->SetVertexShaderConstantF(1, one, 1); pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE); bool ok = true;
	for (size_t k = L.pass[0].first; k < size_t(L.pass[0].first) + L.pass[0].count && ok; ++k) { const gpu_cmd& c = L.cmds[k]; if (c.kind != CMD_IMAGE || (c.mat != 2 && c.mat != 3)) continue; SfPaintSrc s = src[k]; if (s.tint >= 0) { s.t = p.tints[s.tint].t; s.w = p.tints[s.tint].tw; s.h = p.tints[s.tint].th; }
		const float cs[16] = { c.mat / 255.0f, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1.0f / s.w, 1.0f / s.h, 127.5f / 255, 2 }; pD3DDevice->SetTexture(0, s.t); pD3DDevice->SetPixelShader(p.mark[c.scaled ? 1 : 0]); pD3DDevice->SetPixelShaderConstantF(7, cs, 4); ok = SfPaintGeometry(L, c, s, SfPaintFlush); }
	pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE); return ok;
}
