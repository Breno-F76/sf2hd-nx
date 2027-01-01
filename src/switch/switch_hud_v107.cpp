// SF2HD v1.0.7 — Native OpenGL 4.5 HD Scoreboard + Live Combo Counter + ROUND/FIGHT Banners.
// Exact visual port of Alex Cruz's sf2hd_marcador_draw.h, batched into 1 draw call for marcador.png
// and minimal ordered draw calls for rotulos.png using a 4-slot streaming VBO ring.
#include "switch_hud_v107.h"
#include "switch_vfs.h"
#include "stb_image.h"
#include "sf2hd_marcador_tipo.h"
#include "sf2hd_marcador_datos.h"

#ifdef __SWITCH__
#include <EGL/egl.h>
#include <GL/gl.h>
#else
#include <GL/gl.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

extern const Sf2hdMarcador* Sf2hdGetMarcador();
extern int nSf2hdMarcadorListo;
extern int Sf2hdCombo(int j, int* n, int* d, int* t);
extern int Sf2hdTrainingAsked();

namespace {

static constexpr int kCoDura = 132;
static constexpr int kCoSale = 14;
static constexpr float kMaGiro = -0.085f;
static constexpr int kVboRing = 4;
static constexpr size_t kMaxVerts = 4096;

struct HudVert {
	float x, y;
	float u, v;
	float r, g, b, a;
};

struct HudGl {
	using PFN_CreateShader = GLuint (*)(GLenum);
	using PFN_ShaderSource = void (*)(GLuint, GLsizei, const char* const*, const GLint*);
	using PFN_CompileShader = void (*)(GLuint);
	using PFN_GetShaderiv = void (*)(GLuint, GLenum, GLint*);
	using PFN_DeleteShader = void (*)(GLuint);
	using PFN_CreateProgram = GLuint (*)();
	using PFN_AttachShader = void (*)(GLuint, GLuint);
	using PFN_LinkProgram = void (*)(GLuint);
	using PFN_GetProgramiv = void (*)(GLuint, GLenum, GLint*);
	using PFN_DeleteProgram = void (*)(GLuint);
	using PFN_UseProgram = void (*)(GLuint);
	using PFN_GetUniformLocation = GLint (*)(GLuint, const char*);
	using PFN_Uniform1i = void (*)(GLint, GLint);
	using PFN_GenVertexArrays = void (*)(GLsizei, GLuint*);
	using PFN_DeleteVertexArrays = void (*)(GLsizei, const GLuint*);
	using PFN_BindVertexArray = void (*)(GLuint);
	using PFN_GenBuffers = void (*)(GLsizei, GLuint*);
	using PFN_DeleteBuffers = void (*)(GLsizei, const GLuint*);
	using PFN_BindBuffer = void (*)(GLenum, GLuint);
	using PFN_BufferData = void (*)(GLenum, ptrdiff_t, const void*, GLenum);
	using PFN_BufferSubData = void (*)(GLenum, ptrdiff_t, ptrdiff_t, const void*);
	using PFN_EnableVertexAttribArray = void (*)(GLuint);
	using PFN_VertexAttribPointer = void (*)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
	using PFN_GenTextures = void (*)(GLsizei, GLuint*);
	using PFN_DeleteTextures = void (*)(GLsizei, const GLuint*);
	using PFN_ActiveTexture = void (*)(GLenum);
	using PFN_BindTexture = void (*)(GLenum, GLuint);
	using PFN_TexParameteri = void (*)(GLenum, GLenum, GLint);
	using PFN_TexImage2D = void (*)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
	using PFN_GenerateMipmap = void (*)(GLenum);
	using PFN_Enable = void (*)(GLenum);
	using PFN_Disable = void (*)(GLenum);
	using PFN_BlendFunc = void (*)(GLenum, GLenum);
	using PFN_Scissor = void (*)(GLint, GLint, GLsizei, GLsizei);
	using PFN_DrawArrays = void (*)(GLenum, GLint, GLsizei);

	PFN_CreateShader CreateShader = nullptr;
	PFN_ShaderSource ShaderSource = nullptr;
	PFN_CompileShader CompileShader = nullptr;
	PFN_GetShaderiv GetShaderiv = nullptr;
	PFN_DeleteShader DeleteShader = nullptr;
	PFN_CreateProgram CreateProgram = nullptr;
	PFN_AttachShader AttachShader = nullptr;
	PFN_LinkProgram LinkProgram = nullptr;
	PFN_GetProgramiv GetProgramiv = nullptr;
	PFN_DeleteProgram DeleteProgram = nullptr;
	PFN_UseProgram UseProgram = nullptr;
	PFN_GetUniformLocation GetUniformLocation = nullptr;
	PFN_Uniform1i Uniform1i = nullptr;
	PFN_GenVertexArrays GenVertexArrays = nullptr;
	PFN_DeleteVertexArrays DeleteVertexArrays = nullptr;
	PFN_BindVertexArray BindVertexArray = nullptr;
	PFN_GenBuffers GenBuffers = nullptr;
	PFN_DeleteBuffers DeleteBuffers = nullptr;
	PFN_BindBuffer BindBuffer = nullptr;
	PFN_BufferData BufferData = nullptr;
	PFN_BufferSubData BufferSubData = nullptr;
	PFN_EnableVertexAttribArray EnableVertexAttribArray = nullptr;
	PFN_VertexAttribPointer VertexAttribPointer = nullptr;
	PFN_GenTextures GenTextures = nullptr;
	PFN_DeleteTextures DeleteTextures = nullptr;
	PFN_ActiveTexture ActiveTexture = nullptr;
	PFN_BindTexture BindTexture = nullptr;
	PFN_TexParameteri TexParameteri = nullptr;
	PFN_TexImage2D TexImage2D = nullptr;
	PFN_GenerateMipmap GenerateMipmap = nullptr;
	PFN_Enable Enable = nullptr;
	PFN_Disable Disable = nullptr;
	PFN_BlendFunc BlendFunc = nullptr;
	PFN_Scissor Scissor = nullptr;
	PFN_DrawArrays DrawArrays = nullptr;

	bool load() {
#ifdef __SWITCH__
#define HLOAD(fn) fn = (PFN_##fn)eglGetProcAddress("gl" #fn); if (!fn) return false
		HLOAD(CreateShader); HLOAD(ShaderSource); HLOAD(CompileShader); HLOAD(GetShaderiv); HLOAD(DeleteShader);
		HLOAD(CreateProgram); HLOAD(AttachShader); HLOAD(LinkProgram); HLOAD(GetProgramiv); HLOAD(DeleteProgram);
		HLOAD(UseProgram); HLOAD(GetUniformLocation); HLOAD(Uniform1i);
		HLOAD(GenVertexArrays); HLOAD(DeleteVertexArrays); HLOAD(BindVertexArray);
		HLOAD(GenBuffers); HLOAD(DeleteBuffers); HLOAD(BindBuffer); HLOAD(BufferData); HLOAD(BufferSubData);
		HLOAD(EnableVertexAttribArray); HLOAD(VertexAttribPointer);
		HLOAD(GenTextures); HLOAD(DeleteTextures); HLOAD(ActiveTexture); HLOAD(BindTexture);
		HLOAD(TexParameteri); HLOAD(TexImage2D); HLOAD(GenerateMipmap);
		HLOAD(Enable); HLOAD(Disable); HLOAD(BlendFunc); HLOAD(Scissor); HLOAD(DrawArrays);
#undef HLOAD
		return true;
#else
		return false;
#endif
	}
};

struct HudBatch {
	GLuint tex = 0;
	bool additive = false;
	size_t first = 0;
	size_t count = 0;
};

struct HudState {
	HudGl gl;
	bool glLoaded = false;
	bool tried = false;
	GLuint prog = 0;
	GLint uTex = -1;
	GLuint vao[kVboRing] = {};
	GLuint vbo[kVboRing] = {};
	int ringIdx = 0;
	GLuint tex = 0; // marcador.png (2048x2048, premultiplied)
	GLuint rot = 0; // rotulos.png (2048x1024, premultiplied)

	// Per-frame transform state (matches sfMa)
	float cx = 0.0f, y0 = 0.0f, u = 1.0f, luz = 1.0f;
	float invW = 1.0f, invH = 1.0f;

	std::vector<HudVert> verts;
	std::vector<HudBatch> batches;
};

static HudState g_hud;

static float CoS(float t, float a, float b) {
	const float k = t <= a ? 0.0f : t >= b ? 1.0f : (t - a) / (b - a);
	const float m = 1.0f - k;
	return 1.0f - m * m * m;
}

static GLuint LoadPremulMipTex(const char* relPath, int expectW, int expectH) {
	std::string path = Sf2hdResolvePath(relPath);
	int w = 0, h = 0, n = 0;
	unsigned char* px = stbi_load(path.c_str(), &w, &h, &n, 4);
	if (!px) {
		printf("[HUD107] Failed to load %s (resolved: %s)\n", relPath, path.c_str());
		return 0;
	}
	if (w != expectW || h != expectH) {
		printf("[HUD107] Unexpected size for %s: %dx%d (expected %dx%d)\n", relPath, w, h, expectW, expectH);
		stbi_image_free(px);
		return 0;
	}
	const size_t total = (size_t)w * (size_t)h;
	for (size_t i = 0; i < total; ++i) {
		unsigned char* p = px + i * 4;
		const unsigned a = p[3];
		p[0] = (unsigned char)((p[0] * a) / 255u);
		p[1] = (unsigned char)((p[1] * a) / 255u);
		p[2] = (unsigned char)((p[2] * a) / 255u);
	}
	GLuint t = 0;
	g_hud.gl.GenTextures(1, &t);
	g_hud.gl.ActiveTexture(GL_TEXTURE0);
	g_hud.gl.BindTexture(GL_TEXTURE_2D, t);
	g_hud.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	g_hud.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	g_hud.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	g_hud.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	g_hud.gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
	g_hud.gl.GenerateMipmap(GL_TEXTURE_2D);
	g_hud.gl.BindTexture(GL_TEXTURE_2D, 0);
	stbi_image_free(px);
	printf("[HUD107] Loaded %s (%dx%d premul+mipmaps)\n", relPath, w, h);
	return t;
}

static void EnsureBatch(GLuint tex, bool additive) {
	if (g_hud.batches.empty() || g_hud.batches.back().tex != tex || g_hud.batches.back().additive != additive) {
		HudBatch b;
		b.tex = tex;
		b.additive = additive;
		b.first = g_hud.verts.size();
		b.count = 0;
		g_hud.batches.push_back(b);
	}
}

static void PushQuadPx(GLuint tex, bool additive,
                       float x0, float y0, float x1, float y1,
                       float u0, float v0, float u1, float v1,
                       float al) {
	if (al <= 0.0f || g_hud.verts.size() + 6 > kMaxVerts) return;
	const float k = std::clamp(al, 0.0f, 1.0f);
	const float c = k * g_hud.luz;
	const float nx0 = x0 * g_hud.invW * 2.0f - 1.0f;
	const float nx1 = x1 * g_hud.invW * 2.0f - 1.0f;
	const float ny0 = 1.0f - y0 * g_hud.invH * 2.0f;
	const float ny1 = 1.0f - y1 * g_hud.invH * 2.0f;
	EnsureBatch(tex, additive);
	HudVert v[4] = {
		{ nx0, ny0, u0, v0, c, c, c, k },
		{ nx1, ny0, u1, v0, c, c, c, k },
		{ nx0, ny1, u0, v1, c, c, c, k },
		{ nx1, ny1, u1, v1, c, c, c, k },
	};
	g_hud.verts.push_back(v[0]);
	g_hud.verts.push_back(v[1]);
	g_hud.verts.push_back(v[2]);
	g_hud.verts.push_back(v[1]);
	g_hud.verts.push_back(v[3]);
	g_hud.verts.push_back(v[2]);
	g_hud.batches.back().count += 6;
}

static void MaTrozo(const short* r, float a, float c, float b, float d,
                    float x0, float y0, float x1, float y1, float al) {
	if (al <= 0.0f) return;
	const float X = g_hud.cx, Y = g_hud.y0, u = g_hud.u;
	PushQuadPx(g_hud.tex, false,
	           X + x0 * u, Y + y0 * u, X + x1 * u, Y + y1 * u,
	           (r[0] + r[2] * a) / kMaW, (r[1] + r[3] * c) / kMaH,
	           (r[0] + r[2] * b) / kMaW, (r[1] + r[3] * d) / kMaH, al);
}

static void MaPieza(const short* r, float x, float y, float w, float h, float al, bool espejo) {
	if (espejo) MaTrozo(r, 1, 0, 0, 1, x, y, x + w, y + h, al);
	else        MaTrozo(r, 0, 0, 1, 1, x, y, x + w, y + h, al);
}

static void MaPlaca(const short* r, float li, float ld, float x, float y, float w, float h, float al, bool espejo) {
	const float e = h / r[3], a = li * e, b = ld * e, p = li / r[2], q = 1.0f - ld / r[2];
	if (!espejo) {
		MaTrozo(r, 0, 0, p, 1, x,         y, x + a,     y + h, al);
		MaTrozo(r, p, 0, q, 1, x + a,     y, x + w - b, y + h, al);
		MaTrozo(r, q, 0, 1, 1, x + w - b, y, x + w,     y + h, al);
	} else {
		MaTrozo(r, 1, 0, q, 1, x,         y, x + b,     y + h, al);
		MaTrozo(r, q, 0, p, 1, x + b,     y, x + w - a, y + h, al);
		MaTrozo(r, p, 0, 0, 1, x + w - a, y, x + w,     y + h, al);
	}
}

static int MaLetra(char c) {
	return (c >= 'A' && c <= 'Z') ? (c - 'A')
	     : (c >= '0' && c <= '9') ? (26 + c - '0')
	     : (c == '.') ? 36 : (c == '-') ? 37 : -1;
}

static float MaTexto(const char* t, float x, float base, float cap, float lado, float al) {
	const float e = cap / kMaCapL, junto = cap * 0.10f;
	float w = 0.0f;
	for (const char* p = t; *p; ++p) {
		const int k = MaLetra(*p);
		w += (k < 0) ? (cap * 0.42f) : (kMaLetra[k][2] * e - junto);
	}
	w += junto;
	if (al <= 0.0f) return w;
	float q = x - w * lado;
	for (const char* p = t; *p; ++p) {
		const int k = MaLetra(*p);
		if (k < 0) { q += cap * 0.42f; continue; }
		const short* r = kMaLetra[k];
		MaPieza(r, q, base - kMaLetraSube[k] * e, r[2] * e, r[3] * e, al, false);
		q += r[2] * e - junto;
	}
	return w;
}

static float MaNumero(int n, int cifras, float x, float base, float cap, float lado, float al, float z = 1.0f) {
	char t[16];
	snprintf(t, sizeof(t), cifras == 2 ? "%02d" : "%d", n);
	const float e = cap / kMaCapN;
	float w = 0.0f;
	for (const char* p = t; *p; ++p) {
		if (*p >= '0' && *p <= '9') w += kMaNum[*p - '0'][2] * e + cap * 0.02f;
	}
	if (al <= 0.0f) return w;
	const float cx = x - w * lado + w * 0.5f;
	const float cy = base - cap * 0.5f;
	float q = cx - w * 0.5f * z;
	for (const char* p = t; *p; ++p) {
		if (*p < '0' || *p > '9') continue;
		const int k = *p - '0';
		const short* r = kMaNum[k];
		MaPieza(r, q, cy + cap * 0.5f * z - kMaNumSube[k] * e * z, r[2] * e * z, r[3] * e * z, al, false);
		q += (r[2] * e + cap * 0.02f) * z;
	}
	return w;
}

static void MaRotulo(const short* r, float x, float y, float w, float h, float giro, float al, bool suma) {
	if (al <= 0.0f || g_hud.verts.size() + 6 > kMaxVerts) return;
	const float u = g_hud.u;
	const float X = g_hud.cx + x * u;
	const float Y = g_hud.y0 + y * u;
	const float c = cosf(giro), s = sinf(giro);
	const float a = w * u * 0.5f, b = h * u * 0.5f;
	const float k = std::clamp(al, 0.0f, 1.0f);
	const float col = k * g_hud.luz;
	const float q[4][2] = { { -a, -b }, { a, -b }, { -a, b }, { a, b } };
	HudVert v[4];
	for (int i = 0; i < 4; ++i) {
		const float px = X + q[i][0] * c - q[i][1] * s;
		const float py = Y + q[i][0] * s + q[i][1] * c;
		v[i].x = px * g_hud.invW * 2.0f - 1.0f;
		v[i].y = 1.0f - py * g_hud.invH * 2.0f;
		v[i].u = (r[0] + (i & 1) * r[2]) / kRoW;
		v[i].v = (r[1] + (i >> 1) * r[3]) / kRoH;
		v[i].r = col; v[i].g = col; v[i].b = col; v[i].a = k;
	}
	EnsureBatch(g_hud.rot, suma);
	g_hud.verts.push_back(v[0]);
	g_hud.verts.push_back(v[1]);
	g_hud.verts.push_back(v[2]);
	g_hud.verts.push_back(v[1]);
	g_hud.verts.push_back(v[3]);
	g_hud.verts.push_back(v[2]);
	g_hud.batches.back().count += 6;
}

static void MaRonda(const Sf2hdMarcador& m) {
	const float Y = 510.0f;
	if (m.ronda) {
		const bool num = (m.fase == 6);
		const float T = m.fase == 2 ? float(m.escala + 16) * 0.5f
		              : m.fase == 8 ? 200.0f
		              : num ? (48.0f + (30 - m.cuenta))
		              : (8.0f + (40 - m.cuenta));
		const float golpe = num ? std::max(0.0f, 1.0f - (30 - m.cuenta) / 10.0f) : 0.0f;
		const float sale = (m.fase == 8 && m.escala < 0) ? std::min(1.0f, -m.escala / 9.0f) : 0.0f;
		const float a = std::min(1.0f, std::max(0.0f, T / 4.0f)) * (1.0f - sale);
		if (T >= 0.0f && a > 0.0f) {
			const float k = CoS(T, 0.0f, 10.0f);
			const float z = (1.0f + 1.1f * (1.0f - k) * (1.0f - k)) * (1.0f + 0.35f * sale);
			const float e = 104.0f / kRoCap * z;
			const float br = std::max(0.0f, 1.0f - fabsf(T - 8.0f) / 12.0f);
			const float sep = 24.0f * z;
			const short* p = m.final ? kRoFinal : kRoRound;
			const short* q = m.final ? kRoRound : kRoNum[m.ronda > 3 ? 2 : m.ronda - 1];
			const float w = (p[2] + q[2]) * e + sep;
			const float c = cosf(kMaGiro), s = sinf(kMaGiro);
			const float xa = -w * 0.5f + p[2] * e * 0.5f;
			const float xb =  w * 0.5f - q[2] * e * 0.5f;
			MaRotulo(kRoLuz, 0.0f, Y + 6.0f, 1330.0f * (0.6f + 0.4f * k), 105.0f, kMaGiro * 0.3f, a * (0.45f + 0.55f * br), true);
			MaRotulo(kRoLuz, 0.0f, Y, 910.0f, 532.0f, 0.0f, a * br * 0.8f, true);
			MaRotulo(p, xa * c, Y + xa * s, p[2] * e, p[3] * e, kMaGiro, a, false);
			const float g = 1.0f + 0.3f * golpe * golpe;
			if (golpe > 0.0f) MaRotulo(kRoLuz, xb * c, Y + xb * s, 364.0f, 294.0f, 0.0f, a * golpe, true);
			MaRotulo(q, xb * c, Y + xb * s, q[2] * e * g, q[3] * e * g, kMaGiro, a, false);
		}
	}
	if (m.pelea) {
		const float T = m.escala < 0 ? float(m.escala + 12) * 0.5f : (6.0f + (48 - m.cuenta));
		const float sale = (m.escala >= 0 && m.cuenta < 9) ? (1.0f - m.cuenta / 9.0f) : 0.0f;
		const float a = std::min(1.0f, (T + 1.0f) / 3.0f) * (1.0f - sale);
		if (T >= 0.0f && a > 0.0f) {
			const float k = CoS(T, 0.0f, 7.0f);
			const float z = (1.0f + 1.5f * (1.0f - k) * (1.0f - k)) * (1.0f + 0.5f * sale);
			const float br = T < 4.0f ? 0.0f : std::max(0.0f, 1.0f - (T - 4.0f) / 26.0f);
			const float tiembla = (T > 5.0f && T < 16.0f) ? ((16.0f - T) * 0.56f * ((int(T) & 1) ? 1.0f : -1.0f)) : 0.0f;
			const float w = 616.0f * z;
			MaRotulo(kRoLuz, 0.0f, Y + 7.0f, 1050.0f * (1.0f + 0.25f * (1.0f - br)), 700.0f * (1.0f + 0.2f * (1.0f - br)), 0.0f, a * (0.35f + 0.65f * br), true);
			MaRotulo(kRoFight, tiembla, Y - tiembla * 0.6f, w, w * kRoFight[3] / kRoFight[2], kMaGiro, a, false);
		}
	}
	g_hud.luz = m.luz;
	if (m.batalla >= 0) {
		char t[20];
		snprintf(t, sizeof(t), "BATTLE %02d", m.batalla);
		const float w = MaTexto(t, 0.0f, 0.0f, 30.0f, 0.0f, 0.0f) + 110.0f;
		MaPlaca(kMaCombo, 84.0f, 84.0f, -w * 0.5f, 606.0f, w, 56.0f, 1.0f, false);
		MaTexto(t, 0.0f, 649.0f, 30.0f, 0.5f, 1.0f);
	}
}

static bool InitGlResources() {
	if (!g_hud.glLoaded) {
		g_hud.glLoaded = g_hud.gl.load();
		if (!g_hud.glLoaded) return false;
	}
	if (!g_hud.prog) {
		static const char* kVs =
			"#version 330 core\n"
			"layout(location=0) in vec2 aPos;\n"
			"layout(location=1) in vec2 aUv;\n"
			"layout(location=2) in vec4 aCol;\n"
			"out vec2 vUv;\n"
			"out vec4 vCol;\n"
			"void main() { gl_Position = vec4(aPos, 0.0, 1.0); vUv = aUv; vCol = aCol; }\n";
		static const char* kFs =
			"#version 330 core\n"
			"in vec2 vUv;\n"
			"in vec4 vCol;\n"
			"uniform sampler2D uTex;\n"
			"out vec4 fragColor;\n"
			"void main() { fragColor = texture(uTex, vUv) * vCol; }\n";
		GLuint vs = g_hud.gl.CreateShader(GL_VERTEX_SHADER);
		g_hud.gl.ShaderSource(vs, 1, &kVs, nullptr);
		g_hud.gl.CompileShader(vs);
		GLuint fs = g_hud.gl.CreateShader(GL_FRAGMENT_SHADER);
		g_hud.gl.ShaderSource(fs, 1, &kFs, nullptr);
		g_hud.gl.CompileShader(fs);
		GLuint p = g_hud.gl.CreateProgram();
		g_hud.gl.AttachShader(p, vs);
		g_hud.gl.AttachShader(p, fs);
		g_hud.gl.LinkProgram(p);
		g_hud.gl.DeleteShader(vs);
		g_hud.gl.DeleteShader(fs);
		GLint ok = 0;
		g_hud.gl.GetProgramiv(p, GL_LINK_STATUS, &ok);
		if (!ok) {
			g_hud.gl.DeleteProgram(p);
			return false;
		}
		g_hud.prog = p;
		g_hud.uTex = g_hud.gl.GetUniformLocation(p, "uTex");

		g_hud.gl.GenVertexArrays(kVboRing, g_hud.vao);
		g_hud.gl.GenBuffers(kVboRing, g_hud.vbo);
		for (int i = 0; i < kVboRing; ++i) {
			g_hud.gl.BindVertexArray(g_hud.vao[i]);
			g_hud.gl.BindBuffer(GL_ARRAY_BUFFER, g_hud.vbo[i]);
			g_hud.gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(kMaxVerts * sizeof(HudVert)), nullptr, GL_STREAM_DRAW);
			g_hud.gl.EnableVertexAttribArray(0);
			g_hud.gl.VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(HudVert), (const void*)offsetof(HudVert, x));
			g_hud.gl.EnableVertexAttribArray(1);
			g_hud.gl.VertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(HudVert), (const void*)offsetof(HudVert, u));
			g_hud.gl.EnableVertexAttribArray(2);
			g_hud.gl.VertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(HudVert), (const void*)offsetof(HudVert, r));
		}
		g_hud.gl.BindVertexArray(0);
		g_hud.gl.BindBuffer(GL_ARRAY_BUFFER, 0);
	}
	return true;
}

} // namespace

void Sf2hdHudV107Init() {
	if (g_hud.tried) return;
	g_hud.tried = true;
	if (!InitGlResources()) return;
	g_hud.tex = LoadPremulMipTex("sf2hd/versus/marcador.png", int(kMaW), int(kMaH));
	g_hud.rot = LoadPremulMipTex("sf2hd/versus/rotulos.png", int(kRoW), int(kRoH));
	nSf2hdMarcadorListo = (g_hud.tex && g_hud.rot) ? 1 : 0;
	g_hud.verts.reserve(1024);
	g_hud.batches.reserve(8);
	printf("[HUD107] Ready=%d (marcador=%u, rotulos=%u)\n", nSf2hdMarcadorListo, g_hud.tex, g_hud.rot);
}

void Sf2hdHudV107Shutdown() {
	if (g_hud.glLoaded) {
		if (g_hud.tex) { g_hud.gl.DeleteTextures(1, &g_hud.tex); g_hud.tex = 0; }
		if (g_hud.rot) { g_hud.gl.DeleteTextures(1, &g_hud.rot); g_hud.rot = 0; }
		if (g_hud.vao[0]) { g_hud.gl.DeleteVertexArrays(kVboRing, g_hud.vao); memset(g_hud.vao, 0, sizeof(g_hud.vao)); }
		if (g_hud.vbo[0]) { g_hud.gl.DeleteBuffers(kVboRing, g_hud.vbo); memset(g_hud.vbo, 0, sizeof(g_hud.vbo)); }
		if (g_hud.prog) { g_hud.gl.DeleteProgram(g_hud.prog); g_hud.prog = 0; }
	}
	g_hud.tried = false;
	nSf2hdMarcadorListo = 0;
}

void Sf2hdHudV107Draw(float bx0, float by0, float bx1, float by1,
                      int vl, int vt, int vr, int vb,
                      int screenW, int screenH) {
	if (!g_hud.tried) Sf2hdHudV107Init();
	const Sf2hdMarcador* d = Sf2hdGetMarcador();
	if (!d || !nSf2hdMarcadorListo || !g_hud.prog || screenW <= 0 || screenH <= 0) return;
	const Sf2hdMarcador& m = *d;
	if (m.luz <= 0.0f) return;

	g_hud.u = (by1 - by0) / 1080.0f;
	if (g_hud.u <= 0.001f) return;
	g_hud.cx = (bx0 + bx1) * 0.5f;
	g_hud.y0 = by0;
	g_hud.luz = m.luz;
	g_hud.invW = 1.0f / float(screenW);
	g_hud.invH = 1.0f / float(screenH);
	g_hud.verts.clear();
	g_hud.batches.clear();

	const float borde = (g_hud.cx - float(vl)) / g_hud.u;
	const float k = Sf2hdTrainingAsked() ? 0.0f : std::clamp((borde - 720.0f) / 240.0f, 0.0f, 1.0f);
	auto entre = [k](float a, float b) { return a + (b - a) * k; };
	static const char* const N[12] = {
		"RYU", "E.HONDA", "BLANKA", "GUILE", "KEN", "CHUN-LI",
		"ZANGIEF", "DHALSIM", "M.BISON", "SAGAT", "BALROG", "VEGA"
	};

	const float fl = entre(112.0f, 172.0f), fx = entre(-714.0f, -780.0f), fy = entre(62.0f, 42.0f);
	const float ny = entre(150.0f, 152.0f), nh = entre(48.0f, 56.0f), ncap = entre(27.0f, 32.0f);

	for (int j = 0; j < 2; ++j) {
		auto lado = [j](float x, float w) { return j ? -x - w : x; };
		if (m.nombre[j] && m.ch[j] >= 0 && m.ch[j] < 12) {
			const char* t = N[m.ch[j]];
			const float tw = MaTexto(t, 0.0f, 0.0f, ncap, 0.0f, 0.0f);
			const float nx = -601.0f, ini = entre(20.0f, 24.0f), w = ini + tw + nh * 1.02f;
			MaPlaca(kMaNombre, 40.0f, 116.0f, lado(nx, w), ny, w, nh, 1.0f, j == 1);
			MaTexto(t, lado(nx + ini, tw), ny + nh * 0.5f + ncap * 0.5f, ncap, 0.0f, 1.0f);
			const float fw = fl, fh = fl * kMaMarco[3] / kMaMarco[2], px = lado(fx, fw);
			MaPieza(kMaMarco, px, fy, fw, fh, 1.0f, false);
			const int alt = (m.alt[j] != 0) ? 1 : 0;
			MaPieza(kMaCara[alt][m.ch[j]],
			        px + fw * kMaHueco[0], fy + fh * kMaHueco[1],
			        fw * (kMaHueco[2] - kMaHueco[0]), fh * (kMaHueco[3] - kMaHueco[1]),
			        1.0f, j == 1);
		}
		const char* av = m.aviso[j];
		const bool pts = m.pts[j][0] != 0;
		if (pts || *av) {
			const char* et = j ? "2P" : "1P";
			const float cap = 20.0f, h = 44.0f, y = 30.0f;
			const float a = pts ? MaTexto(et, 0.0f, 0.0f, cap, 0.0f, 0.0f) : 0.0f;
			const float b = MaTexto(pts ? m.pts[j] : av, 0.0f, 0.0f, cap, 0.0f, 0.0f);
			const float w = std::max(214.0f, pts ? (a + b + 84.0f) : (b + 56.0f));
			const float x = lado(-601.0f, w);
			MaPlaca(kMaPuntos, 44.0f, 44.0f, x, y, w, h, 1.0f, false);
			if (pts) {
				MaTexto(et, x + 26.0f, y + h * 0.5f + cap * 0.5f, cap, 0.0f, 1.0f);
				MaTexto(m.pts[j], x + w - 24.0f, y + h * 0.5f + cap * 0.5f, cap, 1.0f, 1.0f);
			} else {
				MaTexto(av, x + w * 0.5f, y + h * 0.5f + cap * 0.5f, cap, 0.5f, 1.0f);
			}
		}
		if (m.nombre[j]) {
			for (int i = 0; i < 2; ++i) {
				MaPieza(m.gana[j] > i ? kMaGana : kMaVacio, lado(-186.0f + i * 44.0f, 40.0f), 156.0f, 40.0f, 40.0f, 1.0f, false);
			}
		}
	}

	if (m.rec[0]) {
		const float cap = 24.0f, h = 50.0f, y = 14.0f;
		const float a = MaTexto(m.ini, 0.0f, 0.0f, cap, 0.0f, 0.0f);
		const float b = MaTexto(m.rec, 0.0f, 0.0f, cap, 0.0f, 0.0f);
		const float w = a + b + 26.0f + 150.0f, x = -w * 0.5f;
		MaPlaca(kMaRecord, 72.0f, 72.0f, x, y, w, h, 1.0f, false);
		MaTexto(m.ini, x + 75.0f, y + h * 0.5f + cap * 0.5f, cap, 0.0f, 1.0f);
		MaTexto(m.rec, x + w - 75.0f, y + h * 0.5f + cap * 0.5f, cap, 1.0f, 1.0f);
	}

	if (m.reloj >= 0) {
		const float z = m.suma ? 0.76f : 1.0f;
		MaPieza(kMaReloj, -84.0f * z, 154.0f, 168.0f * z, 104.0f * z, 1.0f, false);
		MaNumero(m.reloj, 2, 0.0f, 154.0f + 85.0f * z, 66.0f * z, 0.5f, 1.0f);
	}

	// Live Combo Counter: "X HIT COMBO" + "DAMAGE" plate
	for (int j = 0; j < 2; ++j) {
		int n = 0, da = 0, ti = 0;
		if (!Sf2hdCombo(j, &n, &da, &ti) || ti >= kCoDura || (j && Sf2hdTrainingAsked())) continue;
		const float T = float(ti), s = j ? 1.0f : -1.0f;
		const float fuera = CoS(T, float(kCoDura - kCoSale), float(kCoDura));
		const float a = 1.0f - fuera;
		const float ent = CoS(T, 0.0f, 9.0f);
		const float en2 = CoS(T, 5.0f, 14.0f);
		const float h = entre(54.0f, 70.0f), c1 = h * 0.62f, c2 = h * 0.41f;
		const float y = entre(212.0f, 228.0f), x0 = fx + entre(4.0f, -48.0f);
		const float wn = MaNumero(n, 1, 0.0f, 0.0f, c1, 0.0f, 0.0f);
		const float wt = MaTexto("HIT COMBO", 0.0f, 0.0f, c2, 0.0f, 0.0f);
		const float w = wn + wt + h * 0.16f + h * 1.36f;
		const float x = (j ? -x0 - w : x0) + s * (90.0f * (1.0f - ent) + 70.0f * fuera);
		MaPlaca(kMaCombo, 84.0f, 84.0f, x, y, w, h, a * ent, false);
		const float g = CoS(T, 2.0f, 10.0f), z = 1.0f + 0.9f * (1.0f - g) * (1.0f - g);
		MaTexto("HIT COMBO", x + h * 0.68f + wn + h * 0.16f, y + h * 0.5f + c2 * 0.5f, c2, 0.0f, a * ent);
		MaNumero(n, 1, x + h * 0.68f, y + h * 0.5f + c1 * 0.5f, c1, 0.0f, a * ent, z);

		char t[16];
		snprintf(t, sizeof(t), "%d", da > 999 ? 999 : da);
		const float h2 = h * 0.8f, c3 = h2 * 0.38f, c4 = h2 * 0.5f;
		const float wd = MaTexto("DAMAGE", 0.0f, 0.0f, c3, 0.0f, 0.0f);
		const float wv = MaTexto(t, 0.0f, 0.0f, c4, 0.0f, 0.0f);
		const float w2 = wd + wv + h2 * 0.3f + h2 * 1.36f;
		const float x2 = (j ? -x0 - w2 : x0) + s * (90.0f * (1.0f - en2) + 70.0f * fuera);
		const float y2 = y + h + 3.0f;
		MaPlaca(kMaCombo, 84.0f, 84.0f, x2, y2, w2, h2, a * en2, false);
		MaTexto("DAMAGE", x2 + h2 * 0.68f, y2 + h2 * 0.5f + c3 * 0.5f, c3, 0.0f, a * en2);
		MaTexto(t, x2 + w2 - h2 * 0.68f, y2 + h2 * 0.5f + c4 * 0.5f, c4, 1.0f, a * en2);
	}

	g_hud.luz = 1.0f;
	MaRonda(m);

	if (g_hud.verts.empty()) return;

	// Upload once to current slot in 4-buffer streaming VBO ring
	const int slot = (g_hud.ringIdx++) & (kVboRing - 1);
	g_hud.gl.UseProgram(g_hud.prog);
	if (g_hud.uTex >= 0) g_hud.gl.Uniform1i(g_hud.uTex, 0);
	g_hud.gl.BindVertexArray(g_hud.vao[slot]);
	g_hud.gl.BindBuffer(GL_ARRAY_BUFFER, g_hud.vbo[slot]);
	g_hud.gl.BufferSubData(GL_ARRAY_BUFFER, 0, (ptrdiff_t)(g_hud.verts.size() * sizeof(HudVert)), g_hud.verts.data());

	g_hud.gl.Enable(GL_BLEND);
	g_hud.gl.Enable(GL_SCISSOR_TEST);
	g_hud.gl.Scissor(vl, screenH - vb, std::max(0, vr - vl), std::max(0, vb - vt));
	g_hud.gl.ActiveTexture(GL_TEXTURE0);

	for (const auto& b : g_hud.batches) {
		if (b.count == 0) continue;
		g_hud.gl.BindTexture(GL_TEXTURE_2D, b.tex);
		g_hud.gl.BlendFunc(GL_ONE, b.additive ? GL_ONE : GL_ONE_MINUS_SRC_ALPHA);
		g_hud.gl.DrawArrays(GL_TRIANGLES, (GLint)b.first, (GLsizei)b.count);
	}

	g_hud.gl.Disable(GL_SCISSOR_TEST);
	g_hud.gl.Disable(GL_BLEND);
	g_hud.gl.BindVertexArray(0);
	g_hud.gl.BindBuffer(GL_ARRAY_BUFFER, 0);
	g_hud.gl.UseProgram(0);
}
