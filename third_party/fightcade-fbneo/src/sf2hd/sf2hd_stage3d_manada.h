// SF2HD v31 STAGE 3D: animales con huesos en la tarjeta (los elefantes de Dhalsim). Lo incluye sf2hd_stage3d_gpu.h; las cuentas de la postura, en core/sf2hd_stage3d_manada.h.
//  - La piel la mueve el sombreador de vertices (30 huesos x 3 filas). La luz se calcula por pixel con la normal YA movida y en el espacio del escenario: al levantar la
//    trompa o en los animales en espejo sigue viniendo del mismo sitio. Lo que la tapa va medido por vertice en tres posturas (reposo, orejas abiertas, trompa arriba).
//  - En el orden de dibujo son grupos con "manada": [numeros]. Con "manada_sombra", la sombra blanda de sus trompas en el suelo. La luz de los poderes es la de todos.
#pragma once
struct SfHerdCode { std::string vs, ps[SF3D_LUCES + 1], spot; };
static struct { std::shared_ptr<sf2hd::manada> data; IDirect3DVertexBuffer9* vb; IDirect3DIndexBuffer9* ib; IDirect3DVertexDeclaration9* decl; IDirect3DVertexShader9* vs; IDirect3DPixelShader9 *ps[SF3D_LUCES + 1], *spot; } sfHerd;
static void SfHerdFree() { auto& h = sfHerd; RELEASE(h.vb) RELEASE(h.ib) RELEASE(h.decl) RELEASE(h.vs) RELEASE(h.spot) for (auto& p : h.ps) RELEASE(p) if (h.data) Sf2hdStage3dHerdUse(NULL); h.data.reset(); }
static bool SfHerdInit(const std::shared_ptr<sf2hd::manada>& m, const SfHerdCode& c)
{
	auto& h = sfHerd; SfHerdFree(); if (!m) return true; void* p = NULL; const UINT nv = UINT(m->verts.size()), ni = UINT(m->idx.size() * 2);
	if (FAILED(pD3DDevice->CreateVertexBuffer(nv, D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &h.vb, NULL)) || FAILED(h.vb->Lock(0, 0, &p, 0))) return false; memcpy(p, m->verts.data(), nv); h.vb->Unlock();
	if (FAILED(pD3DDevice->CreateIndexBuffer(ni, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT, &h.ib, NULL)) || FAILED(h.ib->Lock(0, 0, &p, 0))) return false; memcpy(p, m->idx.data(), ni); h.ib->Unlock();
	const D3DVERTEXELEMENT9 el[] = { { 0, 0, D3DDECLTYPE_FLOAT3, 0, D3DDECLUSAGE_POSITION, 0 }, { 0, 12, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_NORMAL, 0 }, { 0, 16, D3DDECLTYPE_FLOAT2, 0, D3DDECLUSAGE_TEXCOORD, 0 }, { 0, 24, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_BLENDINDICES, 0 }, { 0, 28, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_BLENDWEIGHT, 0 }, { 0, 32, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_COLOR, 0 }, { 0, 36, D3DDECLTYPE_D3DCOLOR, 0, D3DDECLUSAGE_COLOR, 1 }, D3DDECL_END() };
	if (FAILED(pD3DDevice->CreateVertexDeclaration(el, &h.decl)) || FAILED(pD3DDevice->CreateVertexShader((const DWORD*)c.vs.data(), &h.vs)) || FAILED(pD3DDevice->CreatePixelShader((const DWORD*)c.spot.data(), &h.spot))) return false;
	for (int n = 0; n <= SF3D_LUCES; ++n) if (!c.ps[n].empty() && FAILED(pD3DDevice->CreatePixelShader((const DWORD*)c.ps[n].data(), &h.ps[n]))) return false;
	h.data = m; Sf2hdStage3dHerdUse(m); return true;
}
// Pinta los animales de un grupo (camara, textura y luces de los poderes ya estan puestas; lights: cuantas hay, step: para cuantas es el sombreador) o sus sombras. Deja el sombreador de la malla normal.
static bool SfHerdDraw(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, int step, IDirect3DVertexBuffer9* vb, IDirect3DIndexBuffer9* ib, IDirect3DVertexDeclaration9* decl, IDirect3DVertexShader9* vs)
{
	auto& h = sfHerd; const Sf2hdStage3dHerdPose* now = Sf2hdStage3dHerdNow(); if (!h.data || !now || !h.ps[step]) return true; bool ok = true;
	if (q.herd_spots) { pD3DDevice->SetPixelShader(h.spot);
		static unsigned char v[64 * 6][40]; int nv = 0; for (int k = 0; k < now->nspots; ++k) { const float* s = now->spots[k]; if (s[3] < 0.01f) continue; for (int c : { 0, 1, 2, 2, 1, 3 }) { const float u = c & 1 ? 1.0f : -1.0f, t = c & 2 ? 1.0f : -1.0f, p[6] = { s[0] + u * s[2], s[1] + t * s[2], 0.3f, 0, u, t }; unsigned char* q = v[nv++]; memset(q, 0, 40); memcpy(q, p, 12); memcpy(q + 16, p + 4, 8); q[35] = (unsigned char)(min(1.0f, max(0.0f, s[3])) * 255 + 0.5f); } }
		ok = nv == 0 || SUCCEEDED(pD3DDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, nv / 3, v, 40)); }
	else { pD3DDevice->SetVertexDeclaration(h.decl); pD3DDevice->SetVertexShader(h.vs); pD3DDevice->SetStreamSource(0, h.vb, 0, 40); pD3DDevice->SetIndices(h.ib); pD3DDevice->SetPixelShader(h.ps[step]); pD3DDevice->SetPixelShaderConstantF(20, &d.herd.light[0][0], 8); pD3DDevice->SetPixelShaderConstantF(30, &d.herd.light[8][0], 1);
		for (int e : q.herd) { if (!ok || e >= now->n || e >= int(d.herd.who.size())) continue; auto const& a = h.data->who[e]; pD3DDevice->SetVertexShaderConstantF(10, &now->bones[e][0][0], h.data->nb * 3); pD3DDevice->SetVertexShaderConstantF(100, now->gesture[e], 1); pD3DDevice->SetPixelShaderConstantF(28, &d.herd.who[e].tone[0], 2);
			ok = SUCCEEDED(pD3DDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, a.v0, a.nv, a.i0, a.ni / 3)); } }
	pD3DDevice->SetVertexDeclaration(decl); pD3DDevice->SetVertexShader(vs); pD3DDevice->SetStreamSource(0, vb, 0, 40); pD3DDevice->SetIndices(ib); return ok;
}
