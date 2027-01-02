// SF2HD v1.0.7 — Bloco 2: VS "Miradas" (sf2hd_cine_draw.h) + Defeat & Continue (sf2hd_final_draw.h)
// + Round 1 Tip Banner (sf2hd_consejo_draw.h) — Native OpenGL 4.5 Core Port for Nintendo Switch.
// Thread-safety rule: ALWAYS uses joinable std::thread pinned to Core 2 (NEVER std::thread::detach()!).
#include "switch_cine_v107.h"
#include "switch_vfs.h"
#include "stb_image.h"
#include "imgui.h"
#include "sf2hd_cine.h"
#include "sf2hd_cine_datos.h"
#include "sf2hd_final.h"
#include "sf2hd_final_datos.h"

#ifdef __SWITCH__
#include <switch.h>
#include <EGL/egl.h>
#include <GL/gl.h>
#else
#include <GL/gl.h>
#endif

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

struct Sf2hdConsejo { int cual; float t, fin; };
extern const Sf2hdConsejo* Sf2hdConsejoGet();
extern int Sf2hdTrainingAsked();

namespace {

static constexpr int kCiRing = 4;
static constexpr size_t kCiMaxVerts = 8192;

struct CiVert {
	float x, y;
	float u, v;
	float r, g, b, a;
};

struct CiGl {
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
	using PFN_Uniform1f = void (*)(GLint, GLfloat);
	using PFN_Uniform4fv = void (*)(GLint, GLsizei, const GLfloat*);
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
	using PFN_TexSubImage2D = void (*)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void*);
	using PFN_Enable = void (*)(GLenum);
	using PFN_Disable = void (*)(GLenum);
	using PFN_BlendFunc = void (*)(GLenum, GLenum);
	using PFN_Scissor = void (*)(GLint, GLint, GLsizei, GLsizei);
	using PFN_DrawArrays = void (*)(GLenum, GLint, GLsizei);

	PFN_CreateShader CreateShader = nullptr; PFN_ShaderSource ShaderSource = nullptr;
	PFN_CompileShader CompileShader = nullptr; PFN_GetShaderiv GetShaderiv = nullptr; PFN_DeleteShader DeleteShader = nullptr;
	PFN_CreateProgram CreateProgram = nullptr; PFN_AttachShader AttachShader = nullptr;
	PFN_LinkProgram LinkProgram = nullptr; PFN_GetProgramiv GetProgramiv = nullptr; PFN_DeleteProgram DeleteProgram = nullptr;
	PFN_UseProgram UseProgram = nullptr; PFN_GetUniformLocation GetUniformLocation = nullptr;
	PFN_Uniform1i Uniform1i = nullptr; PFN_Uniform1f Uniform1f = nullptr; PFN_Uniform4fv Uniform4fv = nullptr;
	PFN_GenVertexArrays GenVertexArrays = nullptr; PFN_DeleteVertexArrays DeleteVertexArrays = nullptr; PFN_BindVertexArray BindVertexArray = nullptr;
	PFN_GenBuffers GenBuffers = nullptr; PFN_DeleteBuffers DeleteBuffers = nullptr;
	PFN_BindBuffer BindBuffer = nullptr; PFN_BufferData BufferData = nullptr; PFN_BufferSubData BufferSubData = nullptr;
	PFN_EnableVertexAttribArray EnableVertexAttribArray = nullptr; PFN_VertexAttribPointer VertexAttribPointer = nullptr;
	PFN_GenTextures GenTextures = nullptr; PFN_DeleteTextures DeleteTextures = nullptr;
	PFN_ActiveTexture ActiveTexture = nullptr; PFN_BindTexture BindTexture = nullptr;
	PFN_TexParameteri TexParameteri = nullptr; PFN_TexImage2D TexImage2D = nullptr; PFN_TexSubImage2D TexSubImage2D = nullptr;
	PFN_Enable Enable = nullptr; PFN_Disable Disable = nullptr;
	PFN_BlendFunc BlendFunc = nullptr; PFN_Scissor Scissor = nullptr; PFN_DrawArrays DrawArrays = nullptr;

	bool load() {
#ifdef __SWITCH__
#define CILOAD(fn) fn = (PFN_##fn)eglGetProcAddress("gl" #fn); if (!fn) return false
		CILOAD(CreateShader); CILOAD(ShaderSource); CILOAD(CompileShader); CILOAD(GetShaderiv); CILOAD(DeleteShader);
		CILOAD(CreateProgram); CILOAD(AttachShader); CILOAD(LinkProgram); CILOAD(GetProgramiv); CILOAD(DeleteProgram);
		CILOAD(UseProgram); CILOAD(GetUniformLocation); CILOAD(Uniform1i); CILOAD(Uniform1f); CILOAD(Uniform4fv);
		CILOAD(GenVertexArrays); CILOAD(DeleteVertexArrays); CILOAD(BindVertexArray);
		CILOAD(GenBuffers); CILOAD(DeleteBuffers); CILOAD(BindBuffer); CILOAD(BufferData); CILOAD(BufferSubData);
		CILOAD(EnableVertexAttribArray); CILOAD(VertexAttribPointer);
		CILOAD(GenTextures); CILOAD(DeleteTextures); CILOAD(ActiveTexture); CILOAD(BindTexture);
		CILOAD(TexParameteri); CILOAD(TexImage2D); CILOAD(TexSubImage2D);
		CILOAD(Enable); CILOAD(Disable); CILOAD(BlendFunc); CILOAD(Scissor); CILOAD(DrawArrays);
#undef CILOAD
		return true;
#else
		return false;
#endif
	}
};

enum { CI_CHOQUE, CI_RAYOS, CI_TEXTOS, CI_VS, CI_BUSTO1, CI_BUSTO2, CI_OJOS1, CI_OJOS2, CI_CANAL, CI_N };
enum { FI_LETRAS, FI_FONDO, FI_VENCIDO, FI_GANADOR, FI_FRASE, FI_SANO, FI_OFF, FI_ON, FI_N };
enum { FL_CONTINUE, FL_START, FL_COIN, FL_NOMBRE, FL_COMILLA = FL_NOMBRE + 12, FL_CIFRA, FL_OVER = FL_CIFRA + 10 };

struct CiSlot {
	int key = 0;
	char file[96] = {}, mask[96] = {};
	std::atomic<int> state{0}; // 0=empty, 1=loading, 2=decoded, 3=on GPU, 4=missing
	unsigned char *px = nullptr, *aux = nullptr;
	int w = 0, h = 0, aw = 0, ah = 0;
	GLuint tex = 0, texAux = 0;
};

struct CiState {
	CiGl gl;
	bool inited = false;

	GLuint prog = 0, progPanel = 0;
	GLint uTex = -1, uHasTex = -1, uGris = -1;
	GLint pOff = -1, pOn = -1, pEst = -1, pH = -1;

	GLuint vao[kCiRing] = {}, vbo[kCiRing] = {};
	int ringIdx = 0;
	size_t vboOff = 0;

	GLuint dot = 0, vig = 0, cone = 0, est = 0;

	// VS slots & thread
	CiSlot ci[CI_N];
	std::thread ciThr;
	std::atomic<bool> ciBusy{false};
	int ciWait = 0, ciLast = 0;
	bool ciIdle = true;

	// Final (Defeat & Continue) slots & thread
	CiSlot fi[FI_N];
	std::thread fiThr;
	std::atomic<bool> fiBusy{false};
	bool fiIdle = true;

	// Active canvas metrics
	float bx = 0, by = 0, k = 1, W = 1920, invW = 1, invH = 1;
	bool addBlend = false;
	float gris = 0.0f;
};

static CiState g_ci;

static const char* const kCiVs = R"GLSL(
#version 330 core
layout(location=0) in vec2 aPos;
layout(location=1) in vec2 aUv;
layout(location=2) in vec4 aCol;
out vec2 vUv;
out vec4 vCol;
void main() { gl_Position = vec4(aPos, 0.0, 1.0); vUv = aUv; vCol = aCol; }
)GLSL";

static const char* const kCiFs = R"GLSL(
#version 330 core
in vec2 vUv;
in vec4 vCol;
uniform sampler2D uTex;
uniform int uHasTex;
uniform float uGris;
out vec4 fragColor;
void main() {
	vec4 a = (uHasTex != 0) ? texture(uTex, vUv) : vec4(1.0);
	if (uGris > 0.001) {
		float l = dot(a.rgb, vec3(0.30, 0.59, 0.11));
		a.rgb = mix(a.rgb, vec3(l), uGris);
	}
	fragColor = a * vCol;
}
)GLSL";

static const char* const kPanelFs = R"GLSL(
#version 330 core
in vec2 vUv;
in vec4 vCol;
uniform sampler2D uOff;
uniform sampler2D uOn;
uniform sampler2D uEst;
uniform vec4 uH[4]; // h0, h1, h2, media
out vec4 fragColor;
void main() {
	vec3 p = vec3(vUv, 1.0);
	vec2 g = vec2(dot(uH[0].xyz, p), dot(uH[1].xyz, p)) / dot(uH[2].xyz, p);
	vec2 q = clamp(g, vec2(0.0), vec2(5.0, 7.0));
	vec2 f = fract(q);
	vec2 t = q - f + smoothstep(0.38, 0.62, f);
	vec3 w = texture(uEst, (t + 0.5) / 8.0).rgb;
	w = mix(w, uH[3].rgb, clamp(length(g - q) * 0.9 - 0.45, 0.0, 1.0));
	vec4 a = texture(uOff, vUv);
	vec3 b = texture(uOn, vUv).rgb;
	a.rgb *= a.rgb;
	vec3 l = a.rgb + max(b * b * 1.35 - a.rgb, vec3(-0.02)) * w;
	fragColor = vec4(sqrt(clamp(l, 0.0, 1.0)) * vCol.rgb, a.a * vCol.a);
}
)GLSL";

static float CiSm(float t, float a, float b) {
	float q = std::clamp((t - a) / (b - a), 0.0f, 1.0f);
	return q * q * (3.0f - 2.0f * q);
}
static float CiOut(float t, float a, float b) {
	float q = 1.0f - std::clamp((t - a) / (b - a), 0.0f, 1.0f);
	return 1.0f - q * q * q;
}
static float CiRnd(unsigned n) {
	n = (n ^ 61u) ^ (n >> 16); n *= 9u; n ^= n >> 4; n *= 0x27d4eb2du; n ^= n >> 15;
	return float(n & 0xffffffu) / 16777216.0f;
}
static float CiMod(float a, float m) { a = fmodf(a, m); return a < 0.0f ? a + m : a; }

static GLuint MakeTexRgbaOrA8(int w, int h, const unsigned char* rgba, const unsigned char* a8) {
	std::vector<unsigned char> tmp;
	const unsigned char* src = rgba;
	if (!src && a8) {
		tmp.resize((size_t)w * h * 4u);
		for (int i = 0; i < w * h; ++i) {
			tmp[i * 4 + 0] = 255; tmp[i * 4 + 1] = 255; tmp[i * 4 + 2] = 255; tmp[i * 4 + 3] = a8[i];
		}
		src = tmp.data();
	}
	if (!src) return 0;
	GLuint t = 0;
	g_ci.gl.GenTextures(1, &t);
	g_ci.gl.ActiveTexture(GL_TEXTURE0);
	g_ci.gl.BindTexture(GL_TEXTURE_2D, t);
	g_ci.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	g_ci.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	g_ci.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	g_ci.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	g_ci.gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, src);
	g_ci.gl.BindTexture(GL_TEXTURE_2D, 0);
	return t;
}

static void DropSlot(CiSlot& s) {
	if (s.tex)    { g_ci.gl.DeleteTextures(1, &s.tex); s.tex = 0; }
	if (s.texAux) { g_ci.gl.DeleteTextures(1, &s.texAux); s.texAux = 0; }
	if (s.px)     { stbi_image_free(s.px); s.px = nullptr; }
	if (s.aux)    { free(s.aux); s.aux = nullptr; }
	s.state.store(0, std::memory_order_release);
	s.key = 0;
}

static void DrawVerts(GLuint tex, const CiVert* v, size_t n, GLenum mode, bool mirrorWrap = false) {
	if (n == 0) return;
	const int slot = g_ci.ringIdx;
	g_ci.gl.UseProgram(g_ci.prog);
	g_ci.gl.Uniform1i(g_ci.uTex, 0);
	g_ci.gl.Uniform1i(g_ci.uHasTex, tex ? 1 : 0);
	g_ci.gl.Uniform1f(g_ci.uGris, g_ci.gris);
	g_ci.gl.BlendFunc(GL_SRC_ALPHA, g_ci.addBlend ? GL_ONE : GL_ONE_MINUS_SRC_ALPHA);
	if (tex) {
		g_ci.gl.ActiveTexture(GL_TEXTURE0);
		g_ci.gl.BindTexture(GL_TEXTURE_2D, tex);
		const GLint wrap = mirrorWrap ? GL_MIRRORED_REPEAT : GL_CLAMP_TO_EDGE;
		g_ci.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
		g_ci.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
	}
	g_ci.gl.BindVertexArray(g_ci.vao[slot]);
	g_ci.gl.BindBuffer(GL_ARRAY_BUFFER, g_ci.vbo[slot]);
	if (g_ci.vboOff + n > kCiMaxVerts) {
		g_ci.gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(kCiMaxVerts * sizeof(CiVert)), nullptr, GL_STREAM_DRAW);
		g_ci.vboOff = 0;
	}
	const size_t drawN = std::min(n, kCiMaxVerts);
	g_ci.gl.BufferSubData(GL_ARRAY_BUFFER, (ptrdiff_t)(g_ci.vboOff * sizeof(CiVert)), (ptrdiff_t)(drawN * sizeof(CiVert)), v);
	g_ci.gl.DrawArrays(mode, (GLint)g_ci.vboOff, (GLsizei)drawN);
	g_ci.vboOff += drawN;
}

static CiVert MkV(float x, float y, float u, float v, float r, float g, float b, float a) {
	const float px = g_ci.bx + x * g_ci.k;
	const float py = g_ci.by + y * g_ci.k;
	return { px * g_ci.invW * 2.0f - 1.0f, 1.0f - py * g_ci.invH * 2.0f, u, v, r, g, b, a };
}

static void CiRect(GLuint tex, float x0, float y0, float x1, float y1,
                   float u0, float v0, float u1, float v1,
                   float rt, float gt, float bt, float at,
                   float rb, float gb, float bb, float ab) {
	CiVert q[4] = {
		MkV(x0, y0, u0, v0, rt, gt, bt, at),
		MkV(x1, y0, u1, v0, rt, gt, bt, at),
		MkV(x0, y1, u0, v1, rb, gb, bb, ab),
		MkV(x1, y1, u1, v1, rb, gb, bb, ab)
	};
	DrawVerts(tex, q, 4, GL_TRIANGLE_STRIP);
}
static void CiRectU(GLuint tex, float x0, float y0, float x1, float y1,
                    float u0, float v0, float u1, float v1,
                    float a, float r, float g, float b) {
	CiRect(tex, x0, y0, x1, y1, u0, v0, u1, v1, r, g, b, a, r, g, b, a);
}
static void CiSprite(GLuint tex, float w, float h, float ax, float ay, float x, float y, float e, bool flip,
                     float a, float r, float g, float b) {
	if (!tex) return;
	if (flip) ax = w - ax;
	CiRectU(tex, x - ax * e, y - ay * e, x + (w - ax) * e, y + (h - ay) * e,
	        flip ? 1.0f : 0.0f, 0.0f, flip ? 0.0f : 1.0f, 1.0f, a, r, g, b);
}
static void CiGlow(float x, float y, float rx, float ry, float a, float r, float g, float b) {
	CiRectU(g_ci.dot, x - rx * 2.6f, y - ry * 2.6f, x + rx * 2.6f, y + ry * 2.6f, 0, 0, 1, 1, a, r, g, b);
}
static void CiShade(float a, float r, float g, float b) {
	if (a <= 0.002f) return;
	CiRectU(0, 0, 0, g_ci.W, 1080.0f, 0, 0, 0, 0, a, r, g, b);
}
static void CiCover(GLuint tex, int tw, int th, float z, float cx, float cy, float dx, float dy,
                    float a, float r, float g, float b, float yb, float hh, float inc) {
	if (!tex || tw <= 0 || th <= 0) return;
	const float W = g_ci.W, H = 1080.0f, e = std::max(W / tw, H / th) * z;
	CiVert q[4];
	for (int i = 0; i < 4; ++i) {
		float x = (i & 1) ? W : 0.0f;
		float y = hh > 0.0f ? (yb + (x - W * 0.5f) * inc + ((i & 2) ? hh : -hh)) : ((i & 2) ? H : 0.0f);
		q[i] = MkV(x, y, cx + (x - W * 0.5f - dx) / (e * tw), cy + (y - H * 0.5f - dy) / (e * th), r, g, b, a);
	}
	DrawVerts(tex, q, 4, GL_TRIANGLE_STRIP, true);
}

// --- VS "Miradas" Async Loader & Renderer ---
static void CiJoin() { if (g_ci.ciThr.joinable()) g_ci.ciThr.join(); }
static bool CiIsBusy() {
	if (!g_ci.ciBusy.load(std::memory_order_acquire)) { CiJoin(); return false; }
	return true;
}
static void CiClear() {
	CiJoin();
	for (int i = 0; i < CI_N; ++i) DropSlot(g_ci.ci[i]);
	g_ci.ciIdle = true;
}

static int CiLoad(const int* ch, const int* alt, bool now) {
	bool busy = CiIsBusy(), ask = false, all = true;
	if (!busy) {
		for (int i = 0; i < CI_N; ++i) {
			CiSlot& s = g_ci.ci[i];
			const int p = i & 1;
			const int key = (i < CI_BUSTO1 || i == CI_CANAL) ? 1 : (ch[p] < 0 ? 0 : 100 + ch[p] * 2 + (alt[p] ? 1 : 0));
			if (!key || s.key == key) { ask |= (s.state.load(std::memory_order_acquire) == 1); continue; }
			DropSlot(s);
			s.key = key; s.mask[0] = 0;
			static const char* f[4] = { "choque.jpg", "rayos.jpg", "textos.png", "vs.png" };
			if (i < CI_BUSTO1) snprintf(s.file, sizeof(s.file), "sf2hd/versus/%s", f[i]);
			else if (i == CI_CANAL) snprintf(s.file, sizeof(s.file), "sf2hd/versus/canal-pt.png");
			else {
				const char* n = i < CI_OJOS1 ? "busto" : "ojos";
				snprintf(s.file, sizeof(s.file), "sf2hd/versus/%s-%02d-%c.jpg", n, ch[p], alt[p] ? 'a' : 'n');
				snprintf(s.mask, sizeof(s.mask), "sf2hd/versus/%s-%02d-m.png", n, ch[p]);
			}
			s.state.store(1, std::memory_order_release);
			ask = true; g_ci.ciIdle = false;
		}
	}
	if (ask && !busy) {
		CiJoin();
		g_ci.ciBusy.store(true, std::memory_order_release);
		g_ci.ciThr = std::thread([]() {
#ifdef __SWITCH__
			svcSetThreadCoreMask(CUR_THREAD_HANDLE, 2, (1u << 2));
#endif
			for (int i = 0; i < CI_N; ++i) {
				CiSlot& s = g_ci.ci[i];
				if (s.state.load(std::memory_order_acquire) != 1) continue;
				int w = 0, h = 0, c = 0;
				std::string rp = Sf2hdResolvePath(s.file);
				unsigned char* p = stbi_load(rp.c_str(), &w, &h, &c, 4);
				bool ok = p != nullptr;
				if (ok && s.mask[0]) {
					int mw = 0, mh = 0;
					std::string mp = Sf2hdResolvePath(s.mask);
					unsigned char* m = stbi_load(mp.c_str(), &mw, &mh, &c, 3);
					ok = m && mw == w && mh == h;
					if (ok) {
						for (int k = 0; k < w * h; ++k) p[k * 4 + 3] = m[k * 3];
						if (i == CI_BUSTO1 || i == CI_BUSTO2) {
							int rw = w / 2, rh = h / 2;
							s.aux = (unsigned char*)malloc((size_t)rw * rh);
							if (s.aux) {
								s.aw = rw; s.ah = rh;
								for (int y = 0; y < rh; ++y)
									for (int x = 0; x < rw; ++x)
										s.aux[y * rw + x] = m[(y * 2 * w + x * 2) * 3 + 1];
							}
						}
					}
					if (m) stbi_image_free(m);
				}
				if (!ok) { if (p) stbi_image_free(p); s.state.store(4, std::memory_order_release); continue; }
				s.px = p; s.w = w; s.h = h;
				s.state.store(2, std::memory_order_release);
			}
			g_ci.ciBusy.store(false, std::memory_order_release);
		});
	}
	for (int i = 0; i < CI_N; ++i) {
		CiSlot& s = g_ci.ci[i];
		const int st = s.state.load(std::memory_order_acquire);
		if (st == 4) return -1;
		if (st == 2) {
			s.tex = MakeTexRgbaOrA8(s.w, s.h, s.px, nullptr);
			if (s.aux) s.texAux = MakeTexRgbaOrA8(s.aw, s.ah, nullptr, s.aux);
			stbi_image_free(s.px); s.px = nullptr;
			if (s.aux) { free(s.aux); s.aux = nullptr; }
			s.state.store(s.tex ? 3 : 4, std::memory_order_release);
			if (!now) return 0;
		}
		const int p = i & 1;
		if (s.state.load(std::memory_order_acquire) != 3 ||
		    (i >= CI_BUSTO1 && i != CI_CANAL && s.key != 100 + ch[p] * 2 + (alt[p] ? 1 : 0))) all = false;
	}
	return all ? 1 : 0;
}

static void CiTexto(int i, float x, float y, bool right, float a) {
	const float* r = kCineTexto[i];
	if (right) x -= r[2];
	CiRectU(g_ci.ci[CI_TEXTOS].tex, x, y - r[3], x + r[2], y,
	        r[0] / kCineTextoW, r[1] / kCineTextoH, (r[0] + r[2]) / kCineTextoW, (r[1] + r[3]) / kCineTextoH,
	        a, 1, 1, 1);
}

static void CiBrasas(float t, float f) {
	static std::vector<CiVert> v;
	v.clear(); v.reserve(170 * 12);
	const float W = g_ci.W, H = 1080.0f;
	for (int i = 0; i < 170; ++i) {
		float q[6]; for (int k = 0; k < 6; ++k) q[k] = CiRnd((unsigned)(i * 6 + k + 1));
		const float z = 0.5f + q[2] * 1.6f, d = q[0] > 0.5f ? 1.0f : -1.0f;
		const float x = CiMod(q[0] * W * 1.2f - W * 0.1f + sinf(t * 0.03f * (1.0f + q[3]) + q[4] * 6.0f) * 30.0f * z + t * 1.6f * z * d, W * 1.1f);
		const float y = CiMod(q[1] * H * 1.2f - t * (1.4f + 3.0f * q[3]) * z, H * 1.1f);
		const bool blue = x < W * 0.5f + (H * 0.5f - y) * 0.45f;
		const float b = (0.6f + 0.4f * sinf(t * 0.4f + q[4] * 9.0f)) * f;
		const float s = std::max(1.0f, float(int(1.2f * z + q[5] * 2.0f)));
		const float ex = -d * 4.0f * z, ey = 7.0f * z, len = sqrtf(ex * ex + ey * ey);
		const float ux = ex / len, uy = ey / len, mx = x + ex * 0.5f, my = y + ey * 0.5f;
		for (int k = 0; k < 2; ++k) {
			const float L = k ? (len * 0.5f + 11.0f) : (len * 0.5f + 2.0f), R = k ? 11.0f : (s * 1.3f);
			const float al = k ? b * 0.30f : b;
			const float cr = blue ? 0.35f : 1.0f, cg = blue ? 0.72f : 0.5f, cb = blue ? 1.0f : 0.14f;
			CiVert p[4];
			for (int j = 0; j < 4; ++j) {
				float a = (j & 1) ? 1.0f : -1.0f, g = (j & 2) ? 1.0f : -1.0f;
				p[j] = MkV(mx + ux * L * a - uy * R * g, my + uy * L * a + ux * R * g, a * 0.5f + 0.5f, g * 0.5f + 0.5f, cr, cg, cb, al);
			}
			v.push_back(p[0]); v.push_back(p[1]); v.push_back(p[2]);
			v.push_back(p[2]); v.push_back(p[1]); v.push_back(p[3]);
		}
	}
	g_ci.addBlend = true;
	DrawVerts(g_ci.dot, v.data(), v.size(), GL_TRIANGLES);
	g_ci.addBlend = false;
}

static void DrawVersusScene(const Sf2hdCine* g, float t) {
	static const float kAparta[12] = { 0, 0, 125, 0, 0, 0, 0, 105, 0, 30, 0, 0 };
	const float W = g_ci.W, H = 1080.0f, imp = 96.0f;
	const float T = g->out > 10 ? (188.0f + g->out) : std::min(t, 197.0f);
	const float pic = std::min(t, 200.0f);
	const float k = t >= imp ? std::max(0.0f, 1.0f - (t - imp) / 16.0f) : 0.0f;
	const float jx = (CiRnd((unsigned)t * 2u + 5000u) - 0.5f) * 46.0f * k * k;
	const float jy = (CiRnd((unsigned)t * 2u + 5001u) - 0.5f) * 46.0f * k * k;
	const float fin = CiSm(T, 198, 216), emp = 1.0f + 0.05f * CiSm(t, imp, 200) + 0.9f * fin * fin;
	const float c = CiOut(t, 74, 86), av = 16.0f * CiSm(t, 16, 200);
	CiSlot* s = g_ci.ci;

	const float l = 0.93f * (1.0f + 0.10f * sinf(t * 0.9f) * sinf(t * 0.37f));
	CiCover(s[CI_CHOQUE].tex, s[CI_CHOQUE].w, s[CI_CHOQUE].h, 1.06f + 0.10f * pic / 224.0f + 0.7f * fin * fin, 0.5f, 0.5f, jx * 0.5f, jy * 0.5f, 1, l, l, l, 0, 0, 0);

	if (c >= 1.0f) {
		int q = int(CiRnd((unsigned)t / 3u + 900u) * 8.0f) & 7;
		float u = (q & 3) * 0.25f, v = (q >> 2) * 0.5f;
		float al = ((int)t % 7 < 3) ? 0.55f : 0.22f;
		g_ci.addBlend = true;
		CiRectU(s[CI_RAYOS].tex, W * 0.5f - 480.0f, 0, W * 0.5f + 480.0f, H, u + 0.001f, v + 0.002f, u + 0.249f, v + 0.498f, al, 1, 1, 1);
		g_ci.addBlend = false;
	}
	if (c > 0.0f) {
		for (int p = 0; p < 2; ++p) {
			const CiSlot& b = s[CI_BUSTO1 + p];
			const float* m = kCineBusto[g->ch[p]];
			const float d = p ? -1.0f : 1.0f;
			const float x = (p ? W + 20.0f : -20.0f) + d * (av - (W > 1500.0f ? kAparta[g->ch[p]] : 0.0f) - (1.0f - c) * W * 0.62f) + jx;
			const float y = H + 14.0f + jy, e = std::min(1.0f, W / 1720.0f) * emp;
			CiSprite(b.tex, m[0], m[1], m[2], m[3], x + d * 26.0f, y + 10.0f, e * 1.02f, p != 0, 0.45f, 0, 0, 0);
			if (c < 1.0f) for (int i = 5; i > 0; --i) CiSprite(b.tex, m[0], m[1], m[2], m[3], x - d * (1.0f - c) * 60.0f * i, y, e, p != 0, 0.22f, 1, 1, 1);
			CiSprite(b.tex, m[0], m[1], m[2], m[3], x, y, e, p != 0, c < 1.0f ? 0.8f : 1.0f, 1, 1, 1);
			if (b.texAux) {
				g_ci.addBlend = true;
				CiSprite(b.texAux, m[0], m[1], m[2], m[3], x, y, e, p != 0, 0.85f, p ? 1.0f : 0.35f, p ? 0.50f : 0.72f, p ? 0.14f : 1.0f);
				g_ci.addBlend = false;
			}
		}
	}
	CiRect(0, 0, H * 0.7f, W, H, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.61f * c);
	if (t >= imp - 9.0f) {
		const float vy = H * (W > 1500.0f ? 0.56f : 0.25f);
		const float z = (1.0f + 2.6f * (1.0f - CiOut(t, imp - 9.0f, imp))) * (1.0f + 0.015f * sinf(t * 0.12f)) * (W > 1500.0f ? 0.62f : 0.50f) * (1.0f + 0.8f * fin * fin);
		g_ci.addBlend = true;
		CiGlow(W * 0.5f, vy, W * 0.21f, H * 0.24f, 1.0f, 0.30f * (1.0f + k), 0.22f * (1.0f + k), 0.20f * (1.0f + k));
		g_ci.addBlend = false;
		CiSprite(s[CI_VS].tex, kCineVs[0], kCineVs[1], kCineVs[0] * 0.5f, kCineVs[1] * 0.5f, W * 0.5f + jx * 1.4f, vy + jy * 1.4f, z, false, std::min(1.0f, (t - imp + 10.0f) / 5.0f), 1, 1, 1);
	}
	const float a = CiOut(t, imp + 4.0f, imp + 18.0f);
	if (a > 0.0f) {
		for (int p = 0; p < 2; ++p) {
			const float d = p ? -1.0f : 1.0f, x = p ? (W - W * 0.035f - 16.0f) : (W * 0.035f + 16.0f);
			CiTexto(g->ch[p], x - d * (1.0f - a) * 500.0f + jx, H * 0.965f - 16.0f + jy, p != 0, a);
			CiTexto(12 + g->ch[p], x + d * 16.0f - d * (1.0f - a) * 640.0f + jx, H * 0.965f - 162.0f + jy, p != 0, a);
		}
	}
	if (t < 84.0f) {
		const float sal = CiSm(t, 70, 80);
		CiShade(1.0f - (1.0f - (1.0f - sal) * 0.93f) * (t < 70.0f ? 0.6f : 1.0f), 0, 0, 0);
		for (int p = 0; p < 2; ++p) {
			const float al = p ? CiOut(t, 22, 36) : CiOut(t, 4, 18), hh = H * 0.16f * al * (1.0f - sal);
			const float yb = H * (p ? 0.73f : 0.27f), inc = -0.055f, d = p ? -1.0f : 1.0f;
			if (hh < 3.0f) continue;
			CiCover(s[CI_CHOQUE].tex, s[CI_CHOQUE].w, s[CI_CHOQUE].h, 1.5f, p ? 0.8f : 0.25f, 0.5f, 0, 0, 1, 0.55f, 0.55f, 0.55f, yb, hh, inc);
			const float x0 = W * (p ? 0.53f : 0.47f) + d * (t * 1.1f - 40.0f) - d * (1.0f - al) * 700.0f;
			CiVert q[4];
			for (int i = 0; i < 4; ++i) {
				float x = (i & 1) ? W : 0.0f, y = yb + (x - W * 0.5f) * inc + ((i & 2) ? hh : -hh);
				q[i] = MkV(x, y, (kCineOjos[2] + (x - x0) * d) / kCineOjos[0], (kCineOjos[3] + y - yb) / kCineOjos[1], 1, 1, 1, 1);
			}
			DrawVerts(s[CI_OJOS1 + p].tex, q, 4, GL_TRIANGLE_STRIP);
			const float lr = p ? 1.0f : 0.35f, lg = p ? 0.50f : 0.72f, lb = p ? 0.14f : 1.0f;
			for (int e = -1; e <= 1; e += 2) {
				for (int i = 0; i < 4; ++i) {
					float x = (i & 1) ? W : 0.0f;
					q[i] = MkV(x, yb + (x - W * 0.5f) * inc + e * hh + ((i & 2) ? 7.0f : -7.0f), 0, 0, lr, lg, lb, 1.0f);
				}
				DrawVerts(0, q, 4, GL_TRIANGLE_STRIP);
			}
		}
	}
	CiBrasas(t, c >= 1.0f ? 0.9f : 0.25f);
	CiRectU(g_ci.vig, 0, 0, W, H, 0, 0, 1, 1, 1, 0, 0, 0);
	{
		const float q = CiSm(t, 6, 18) * (1.0f - fin), d = (1.0f - CiOut(t, 6, 24)) * 60.0f;
		CiRectU(s[CI_CANAL].tex, W * 0.5f - 680.0f, 8.0f - d, W * 0.5f + 680.0f, 72.0f - d, 0, 0, 1, 1, q, 1, 1, 1);
	}
	float fl = t >= imp ? std::max(0.0f, 1.0f - (t - imp) / 9.0f) : 0.0f;
	if (t >= 84.0f && t < 90.0f) fl = std::max(fl, 0.6f * (1.0f - (t - 84.0f) / 6.0f));
	const float w = fl * fl + CiSm(T, 206, 214) * (1.0f - CiSm(T, 214, 223));
	g_ci.addBlend = true; CiShade(w, 1, 0.97f, 0.92f); g_ci.addBlend = false;
	CiShade(t < 2.0f ? 1.0f : CiSm(T, 214, 223), 0, 0, 0);
}

// --- Defeat & Continue (sf2hd_final_draw.h) ---
static void FiJoin() { if (g_ci.fiThr.joinable()) g_ci.fiThr.join(); }
static bool FiIsBusy() {
	if (!g_ci.fiBusy.load(std::memory_order_acquire)) { FiJoin(); return false; }
	return true;
}
static void FiClear() {
	FiJoin();
	for (int i = 0; i < FI_N; ++i) DropSlot(g_ci.fi[i]);
	g_ci.fiIdle = true;
}

static void FiBoxBlur(unsigned char* p, int w, int h, int r, int pass) {
	std::vector<unsigned char> t((size_t)w * h);
	const int n = 2 * r + 1;
	for (int k = 0; k < pass; ++k) {
		for (int y = 0; y < h; ++y) {
			const unsigned char* a = p + (size_t)y * w;
			unsigned char* b = &t[(size_t)y * w];
			int s = 0; for (int i = -r; i <= r; ++i) s += a[std::clamp(i, 0, w - 1)];
			for (int x = 0; x < w; ++x) {
				b[x] = (unsigned char)((s + n / 2) / n);
				s += a[std::min(w - 1, x + r + 1)] - a[std::max(0, x - r)];
			}
		}
		std::vector<int> s(w, 0);
		for (int i = -r; i <= r; ++i) {
			const unsigned char* a = &t[(size_t)std::clamp(i, 0, h - 1) * w];
			for (int x = 0; x < w; ++x) s[x] += a[x];
		}
		for (int y = 0; y < h; ++y) {
			unsigned char* b = p + (size_t)y * w;
			const unsigned char* in = &t[(size_t)std::min(h - 1, y + r + 1) * w];
			const unsigned char* out = &t[(size_t)std::max(0, y - r) * w];
			for (int x = 0; x < w; ++x) { b[x] = (unsigned char)((s[x] + n / 2) / n); s[x] += in[x] - out[x]; }
		}
	}
}

static void FiPrepFigure(CiSlot& s, unsigned char* p, int w, int h) {
	const int M = 8, aw = w / 8 + 2 * M, ah = h / 8 + 2 * M;
	s.aux = (unsigned char*)calloc((size_t)aw * ah, 1);
	if (!s.aux) return;
	s.aw = aw; s.ah = ah;
	for (int y = 0; y < ah; ++y) {
		for (int x = M; x < aw - M; ++x) {
			const int yy = std::min(y - M, h / 8 - 1);
			if (yy < 0) continue;
			int t = 0;
			for (int j = 0; j < 8; j += 2)
				for (int i = 0; i < 8; i += 2)
					t += p[((size_t)(yy * 8 + j) * w + (x - M) * 8 + i) * 4 + 3];
			s.aux[(size_t)y * aw + x] = (unsigned char)(t / 16);
		}
	}
	FiBoxBlur(s.aux, aw, ah, 2, 3);
}

static void FiPrepBlurBg(CiSlot& s, const unsigned char* p, int w, int h) {
	const int aw = w / 4, ah = h / 4;
	std::vector<unsigned char> c((size_t)aw * ah);
	s.aux = (unsigned char*)malloc((size_t)aw * ah * 4u);
	if (!s.aux) return;
	s.aw = aw; s.ah = ah;
	for (int k = 0; k < 3; ++k) {
		for (int y = 0; y < ah; ++y)
			for (int x = 0; x < aw; ++x) {
				int t = 0;
				for (int j = 0; j < 4; ++j)
					for (int i = 0; i < 4; ++i)
						t += p[((size_t)(y * 4 + j) * w + x * 4 + i) * 4 + k];
				c[(size_t)y * aw + x] = (unsigned char)(t / 16);
			}
		FiBoxBlur(c.data(), aw, ah, 1, 2);
		for (int i = 0; i < aw * ah; ++i) { s.aux[i * 4 + k] = c[i]; s.aux[i * 4 + 3] = 255; }
	}
}

static unsigned char* FiStitchHealthy(unsigned char* b, int bw, int bh, int& w, int& h, int los) {
	int c = 0, mw = 0, mh = 0;
	std::string vp = Sf2hdResolvePath(g_ci.fi[FI_VENCIDO].file);
	std::string mp = Sf2hdResolvePath(g_ci.fi[FI_VENCIDO].mask);
	unsigned char* p = stbi_load(vp.c_str(), &w, &h, &c, 4);
	unsigned char* m = stbi_load(mp.c_str(), &mw, &mh, &c, 3);
	if (!p || !m || mw != w || mh != h) { if (p) stbi_image_free(p); if (m) stbi_image_free(m); return nullptr; }
	const float* n = kFinalSano[los];
	const int W = std::max(w, int(ceilf(n[1] + n[0] * bw)));
	if (W > w) {
		unsigned char* q = (unsigned char*)malloc((size_t)W * h * 4u);
		unsigned char* o = (unsigned char*)calloc((size_t)W * h, 3);
		if (!q || !o) { free(q); free(o); stbi_image_free(p); stbi_image_free(m); return nullptr; }
		for (int y = 0; y < h; ++y) {
			memset(q + (size_t)y * W * 4u, 0, (size_t)W * 4u);
			memcpy(q + (size_t)y * W * 4u, p + (size_t)y * w * 4u, (size_t)w * 4u);
			memcpy(o + (size_t)y * W * 3u, m + (size_t)y * w * 3u, (size_t)w * 3u);
		}
		stbi_image_free(p); stbi_image_free(m); p = q; m = o; w = W;
	}
	const float R = los == 7 ? 50.0f : 70.0f;
	const int under = los == 7 ? 60 : 0;
	for (int y = 0; y < h; ++y) {
		const float v = (y + 0.5f - n[2]) / n[0] - 0.5f;
		const int y0 = (int)floorf(v); const float fy = v - y0;
		for (int x = 0; x < w; ++x) {
			unsigned char* d = p + ((size_t)y * w + x) * 4u;
			int am = m[((size_t)y * w + x) * 3u];
			if (!los && x >= 270 && x < 385 && y >= 375 && y < 480) am = 0;
			const float u = (x + 0.5f - n[1]) / n[0] - 0.5f;
			const float q = CiSm(float(x), n[1] + 2.0f, n[1] + 2.0f + R);
			const float k = under ? (1.0f - CiSm(float(x), n[1] + 2.0f + under, n[1] + 2.0f + under + R)) : (1.0f - q);
			const int x0 = (int)floorf(u); const float fx = u - x0;
			float t[4] = {};
			if (q > 0.0f && x0 >= -1 && x0 < bw && y0 >= -1 && y0 < bh) {
				for (int j = 0; j < 2; ++j)
					for (int i = 0; i < 2; ++i) {
						const unsigned char* o = b + ((size_t)std::clamp(y0 + j, 0, bh - 1) * bw + std::clamp(x0 + i, 0, bw - 1)) * 4u;
						const float g = (i ? fx : 1.0f - fx) * (j ? fy : 1.0f - fy);
						for (int z = 0; z < 4; ++z) t[z] += o[z] * g;
					}
			}
			const float wh = t[3] / 255.0f * q, wv = std::min(1.0f - wh, am / 255.0f * k), a = wh + wv;
			if (a <= 0.0f) { d[3] = 0; continue; }
			for (int z = 0; z < 3; ++z) d[z] = (unsigned char)((t[z] * wh + d[z] * wv) / a + 0.5f);
			d[3] = (unsigned char)(a * 255.0f + 0.5f);
		}
	}
	stbi_image_free(m);
	return p;
}

static int FiLoad(const Sf2hdFinal* g) {
	const bool busy = FiIsBusy(), now = g->scene != 0;
	bool ask = false, all = true;
	const int first = g->scene == 2 ? FI_SANO : FI_GANADOR;
	const int last  = g->scene == 2 ? FI_ON   : FI_FRASE;
	auto fiKey = [g](int i) {
		if (i == FI_FONDO) return 1 + g->stage;
		if (i == FI_VENCIDO || i == FI_SANO) return 101 + g->los * 2 + g->losAlt;
		if (i == FI_GANADOR) return 201 + g->win * 2 + g->winAlt;
		if (i == FI_FRASE) return 301 + g->win;
		return 1;
	};
	if (!busy) {
		for (int i = 0; i < FI_N; ++i) {
			CiSlot& s = g_ci.fi[i];
			if (i >= FI_SANO && !g->both) continue;
			const int key = fiKey(i);
			if (s.key == key) { ask |= (s.state.load(std::memory_order_acquire) == 1); continue; }
			DropSlot(s);
			s.key = key; s.mask[0] = 0;
			const char v = g->losAlt ? 'a' : 'n';
			switch (i) {
				case FI_LETRAS:  strcpy(s.file, "sf2hd/final/letras.png"); break;
				case FI_FONDO:   snprintf(s.file, sizeof(s.file), "sf2hd/final/fondo-%02d.jpg", g->stage); break;
				case FI_VENCIDO: snprintf(s.file, sizeof(s.file), "sf2hd/final/vencido-%02d-%c.jpg", g->los, v); snprintf(s.mask, sizeof(s.mask), "sf2hd/final/vencido-%02d-m.png", g->los); break;
				case FI_GANADOR: snprintf(s.file, sizeof(s.file), "sf2hd/final/ganador-%02d-%c.jpg", g->win, g->winAlt ? 'a' : 'n'); snprintf(s.mask, sizeof(s.mask), "sf2hd/final/ganador-%02d-m.png", g->win); break;
				case FI_FRASE:   snprintf(s.file, sizeof(s.file), "sf2hd/final/frase-%02d.png", g->win); break;
				case FI_SANO:    snprintf(s.file, sizeof(s.file), "sf2hd/versus/busto-%02d-%c.jpg", g->los, v); snprintf(s.mask, sizeof(s.mask), "sf2hd/versus/busto-%02d-m.png", g->los); break;
				case FI_OFF:     strcpy(s.file, "sf2hd/final/panel-off.jpg"); strcpy(s.mask, "sf2hd/final/panel-m.png"); break;
				default:         strcpy(s.file, "sf2hd/final/panel-on.jpg"); break;
			}
			s.state.store(1, std::memory_order_release);
			ask = true; g_ci.fiIdle = false;
		}
	}
	if (ask && !busy) {
		FiJoin();
		g_ci.fiBusy.store(true, std::memory_order_release);
		g_ci.fiThr = std::thread([]() {
#ifdef __SWITCH__
			svcSetThreadCoreMask(CUR_THREAD_HANDLE, 2, (1u << 2));
#endif
			for (int i = 0; i < FI_N; ++i) {
				CiSlot& s = g_ci.fi[i];
				if (s.state.load(std::memory_order_acquire) != 1) continue;
				int w = 0, h = 0, c = 0;
				std::string rp = Sf2hdResolvePath(s.file);
				unsigned char* p = stbi_load(rp.c_str(), &w, &h, &c, 4);
				bool ok = p != nullptr;
				if (ok && s.mask[0]) {
					int mw = 0, mh = 0;
					std::string mp = Sf2hdResolvePath(s.mask);
					unsigned char* m = stbi_load(mp.c_str(), &mw, &mh, &c, 3);
					ok = m && mw == w && mh == h;
					if (ok) for (int k = 0; k < w * h; ++k) p[k * 4 + 3] = m[k * 3];
					if (m) stbi_image_free(m);
				}
				if (ok && i == FI_SANO) {
					unsigned char* b = p;
					p = FiStitchHealthy(b, w, h, w, h, (s.key - 101) / 2);
					stbi_image_free(b);
					ok = p != nullptr;
				}
				if (!ok) { if (p) stbi_image_free(p); s.state.store(4, std::memory_order_release); continue; }
				if (i == FI_VENCIDO || i == FI_SANO) FiPrepFigure(s, p, w, h);
				else if (i == FI_FONDO) FiPrepBlurBg(s, p, w, h);
				s.px = p; s.w = w; s.h = h;
				s.state.store(2, std::memory_order_release);
			}
			g_ci.fiBusy.store(false, std::memory_order_release);
		});
	}
	for (int i = 0; i < FI_N; ++i) {
		CiSlot& s = g_ci.fi[i];
		const bool need = (i < FI_GANADOR) || (i >= first && i <= last);
		if (!need && !(g->both && i >= FI_SANO)) continue;
		const int st = s.state.load(std::memory_order_acquire);
		if (st == 4) { if (need) return -1; continue; }
		if (st == 2) {
			s.tex = MakeTexRgbaOrA8(s.w, s.h, s.px, nullptr);
			if (s.aux) s.texAux = MakeTexRgbaOrA8(s.aw, s.ah, i == FI_FONDO ? s.aux : nullptr, i == FI_FONDO ? nullptr : s.aux);
			stbi_image_free(s.px); s.px = nullptr;
			if (s.aux) { free(s.aux); s.aux = nullptr; }
			s.state.store(s.tex ? 3 : 4, std::memory_order_release);
			if (!now || !need) return (now && all && i > last) ? 1 : 0;
		}
		if (need && (s.state.load(std::memory_order_acquire) != 3 || s.key != fiKey(i))) all = false;
	}
	return all ? 1 : 0;
}

static void FiVelo(float y0, float a0, float y1, float a1, float r, float g, float b) {
	const int N = 10;
	for (int i = 0; i < N; ++i) {
		const float p = i / float(N), q = (i + 1) / float(N);
		CiRect(0, 0, y0 + (y1 - y0) * p, g_ci.W, y0 + (y1 - y0) * q, 0, 0, 0, 0,
		       r, g, b, a0 + (a1 - a0) * CiSm(p, 0, 1),
		       r, g, b, a0 + (a1 - a0) * CiSm(q, 0, 1));
	}
}
static float FiLetra(int i, float x, float y, float h, float al, float a) {
	const float* r = kFinalLetra[i];
	const float w = r[2] * h / r[3];
	x -= w * al;
	CiRectU(g_ci.fi[FI_LETRAS].tex, x, y, x + w, y + h,
	        r[0] / kFinalHoja[0], r[1] / kFinalHoja[1], (r[0] + r[2]) / kFinalHoja[0], (r[1] + r[3]) / kFinalHoja[1],
	        a, 1, 1, 1);
	return w;
}
static void FiFigura(int los, bool sano, float cx, float by, float e, bool flip, float a, float halo, float hr, float hg, float hb, float gris = 0.0f) {
	const CiSlot& s = g_ci.fi[sano ? FI_SANO : FI_VENCIDO];
	const float* v = kFinalVencido[los], ax = v[2], ay = v[1];
	if (s.texAux && halo > 0.0f) {
		const float w = s.aw * 8.0f, h = s.ah * 8.0f;
		CiSprite(s.texAux, w, h, ax + 64, ay + 64, cx + 10, by + 10, e, flip, 0.6f * a, 0, 0, 0);
		CiSprite(s.texAux, w, h, ax + 64, ay + 64, cx, by, e, flip, halo * a, hr, hg, hb);
	}
	g_ci.gris = gris;
	const float l = 1.0f - gris * 0.28f;
	CiSprite(s.tex, float(s.w), float(s.h), ax, ay, cx, by, e, flip, a, l, l, l);
	g_ci.gris = 0.0f;
}

static void DrawFinalQuote(const Sf2hdFinal* g) {
	const float W = g_ci.W; const bool wide = W > 1500.0f;
	CiSlot* s = g_ci.fi;
	CiCover(s[FI_FONDO].tex, s[FI_FONDO].w, s[FI_FONDO].h, 1, 0.5f, 0.5f, 0, 0, 1, 1, 1, 1, 0, 0, 0);
	FiVelo(-1, 0.55f, 20, 0.55f, 8 / 255.f, 14 / 255.f, 40 / 255.f);
	FiVelo(20, 0.55f, 430, 0, 8 / 255.f, 14 / 255.f, 40 / 255.f);
	FiVelo(800, 0, 1080, 0.45f, 4 / 255.f, 6 / 255.f, 18 / 255.f);
	const float yn = wide ? 992.0f : 984.0f;
	const float* v = kFinalGanador[g->win];
	const float y = yn - 9.0f, e = kFinalGanaE * v[4], w = v[3] * e * (7.0f / 9.0f);
	const float x = std::max(wide ? 458.0f : 250.0f, v[2] * e * (7.0f / 9.0f) + 24.0f);
	CiGlow(x, y - 10.0f, w * 0.42f, 17.0f, 0.9f, 8 / 255.f, 6 / 255.f, 14 / 255.f);
	const float ax = v[2], x0 = x - ax * e * (7.0f / 9.0f), x1 = x + (v[0] - ax) * e * (7.0f / 9.0f);
	CiRectU(s[FI_GANADOR].tex, x0, y - v[1] * e, x1, y, 0, 0, 1, 1, 1, 1, 1, 1);
	FiFigura(g->los, false, wide ? 1480.0f : 1062.0f, 1084.0f, wide ? (1040.0f / 1024.0f) : 0.90f, true, 1, 0.35f, 1, 214 / 255.f, 150 / 255.f);
	FiLetra(FL_NOMBRE + g->win, x, yn, wide ? 62.0f : 56.0f, 0.5f, 1);
	{
		const float t = (s[FI_FRASE].w - kFinalFrasePad * 2 - 12) / kFinalFraseS + 90.0f;
		const float k = wide ? std::min(1.0f, (W - 120.0f) / t) : std::min(0.84f, W * 0.94f / t);
		const float fx = wide ? 60.0f : 43.0f, fy = 30.0f, q = 0.52f * k;
		FiLetra(FL_COMILLA, fx - 24.0f * q, fy - 6.0f * q, kFinalLetra[FL_COMILLA][3] * q, 0, 1);
		CiSprite(s[FI_FRASE].tex, float(s[FI_FRASE].w), float(s[FI_FRASE].h), kFinalFrasePad, kFinalFrasePad, fx + 90.0f * k, fy - 24.6f * k, k / kFinalFraseS, false, 1, 1, 1, 1);
	}
	FiLetra(FL_NOMBRE + g->los, W - 40.0f, 975.0f, wide ? 78.0f : 66.0f, 1, 1);
	if (g->digit >= 0) {
		const float h = wide ? 50.0f : 42.0f, dx = W - 40.0f - h * 1.05f, dy = 106.0f;
		FiLetra(FL_CIFRA + g->digit, W - 40.0f, dy, h, 1, 1);
		FiLetra(g->coin ? FL_START : FL_COIN, dx - FiLetra(FL_CONTINUE, dx, dy, h, 1, 1) - h * 0.5f, dy + h * 0.22f, h * 0.62f, 1, 1);
	}
	CiShade(1.0f - g->light / 15.0f, 0, 0, 0);
}

static void DrawFinalPanel(const Sf2hdFinal* g, float x, float y, float e) {
	static const char* const kCifra[10] = {
		".####.##..####..####..####..####..####..##.####.", "..##...###..####....##....##....##..############",
		".####.##..##....##...##...##...##...############", ".####.##..##....##..###.....##....####..##.####.",
		"...##...###..####.##.##.############...##....##.", "########....##....#####.....##....####..##.####.",
		".####.##..####....#####.##..####..####..##.####.", "############....##...##....##...##....##....##..",
		".####.##..####..##.####.##..####..####..##.####.", ".####.##..####..####..##.#####....####..##.####."
	};
	float v[48], sum[3] = {};
	const float t = (80 - g->count) / 60.0f, z = g->start / 60.0f;
	const bool last = !g->start && g->digit >= 1 && g->digit <= 3;
	int n = 0;
	for (int i = 0; i < 48; ++i) {
		const float late = CiRnd((unsigned)(i * 3 + 1)) * 0.045f, u = t - late;
		const bool on = g->digit >= 0 && g->digit <= 9 && kCifra[g->digit][i] == '#';
		const bool was = g->digit >= 0 && g->digit < 9 && kCifra[g->digit + 1][i] == '#';
		float a = on ? (was ? 1.0f : u > 0.0f ? (1.0f - expf(-u / 0.035f)) : 0.0f)
		             : (was ? (u > 0.0f ? expf(-u / 0.13f) : 1.0f) : 0.0f);
		if (last && on && (++n == 3 || n == 8)) {
			const float q = float(n), f = sinf(t * (31.0f + q)) + sinf(t * (47.0f + q * 0.6f));
			a *= 1.0f - 0.75f * CiSm(f, 0.75f, 1.05f);
		}
		if (g->start) { const float w = z - late * 1.5f; a = std::max(a, w > 0.0f ? (1.0f - expf(-w / 0.035f)) : 0.0f); }
		if (g->over > 1) { const float w = (g->over - 1) / 60.0f - late * 4.0f; if (w > 0.0f) a *= expf(-w / 0.13f); }
		v[i] = std::min(1.0f, a * (0.985f + 0.015f * sinf(t * (15.0f + CiRnd((unsigned)(i * 3 + 2)) * 18.0f) + CiRnd((unsigned)(i * 3 + 3)) * 6.28f)));
	}
	const float hot = (g->start || g->digit < 1 || g->digit > 3) ? 0.0f : (4 - g->digit) * 0.10f;
	unsigned char estPx[8 * 8 * 4];
	for (int r = 0; r < 8; ++r) {
		for (int c = 0; c < 8; ++c) {
			const float a = v[r * 6 + std::min(c, 5)];
			const float q[3] = { powf(a, 1.25f), powf(a, 2.7f + 2.0f * hot) * (1.0f - hot * 0.7f), powf(a, 5.0f + 4.0f * hot) * (1.0f - hot) };
			if (c < 6) for (int k = 0; k < 3; ++k) sum[k] += q[k] / 48.0f;
			unsigned char* dst = &estPx[(r * 8 + c) * 4];
			dst[0] = (unsigned char)(std::clamp(q[0], 0.0f, 1.0f) * 255.0f + 0.5f);
			dst[1] = (unsigned char)(std::clamp(q[1], 0.0f, 1.0f) * 255.0f + 0.5f);
			dst[2] = (unsigned char)(std::clamp(q[2], 0.0f, 1.0f) * 255.0f + 0.5f);
			dst[3] = 255;
		}
	}
	g_ci.gl.ActiveTexture(GL_TEXTURE2);
	g_ci.gl.BindTexture(GL_TEXTURE_2D, g_ci.est);
	g_ci.gl.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 8, 8, GL_RGBA, GL_UNSIGNED_BYTE, estPx);

	const float w = float(g_ci.fi[FI_OFF].w) * e, h = float(g_ci.fi[FI_OFF].h) * e;
	if (g_ci.progPanel) {
		float hk[16] = {};
		for (int i = 0; i < 9; ++i) hk[(i / 3) * 4 + (i % 3)] = kFinalPanel[i];
		for (int i = 0; i < 3; ++i) hk[12 + i] = sum[i];
		g_ci.gl.UseProgram(g_ci.progPanel);
		g_ci.gl.Uniform1i(g_ci.pOff, 0);
		g_ci.gl.Uniform1i(g_ci.pOn, 1);
		g_ci.gl.Uniform1i(g_ci.pEst, 2);
		g_ci.gl.Uniform4fv(g_ci.pH, 4, hk);
		g_ci.gl.ActiveTexture(GL_TEXTURE0); g_ci.gl.BindTexture(GL_TEXTURE_2D, g_ci.fi[FI_OFF].tex);
		g_ci.gl.ActiveTexture(GL_TEXTURE1); g_ci.gl.BindTexture(GL_TEXTURE_2D, g_ci.fi[FI_ON].tex);
		g_ci.gl.ActiveTexture(GL_TEXTURE2); g_ci.gl.BindTexture(GL_TEXTURE_2D, g_ci.est);
		g_ci.gl.BlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		CiVert q[4] = {
			MkV(x, y, 0, 0, 1, 1, 1, 1), MkV(x + w, y, 1, 0, 1, 1, 1, 1),
			MkV(x, y + h, 0, 1, 1, 1, 1, 1), MkV(x + w, y + h, 1, 1, 1, 1, 1, 1)
		};
		const int slot = g_ci.ringIdx;
		g_ci.gl.BindVertexArray(g_ci.vao[slot]);
		g_ci.gl.BindBuffer(GL_ARRAY_BUFFER, g_ci.vbo[slot]);
		if (g_ci.vboOff + 4 > kCiMaxVerts) g_ci.vboOff = 0;
		g_ci.gl.BufferSubData(GL_ARRAY_BUFFER, (ptrdiff_t)(g_ci.vboOff * sizeof(CiVert)), (ptrdiff_t)(4 * sizeof(CiVert)), q);
		g_ci.gl.DrawArrays(GL_TRIANGLE_STRIP, (GLint)g_ci.vboOff, 4);
		g_ci.vboOff += 4;
		g_ci.gl.ActiveTexture(GL_TEXTURE0);
	}
	g_ci.addBlend = true;
	for (int i = 0; i < 48; ++i) if (v[i] > 0.02f) {
		const float* q = kFinalFoco[i]; const float a = v[i] * v[i];
		CiGlow(x + q[0] * w, y + q[1] * h, 46.0f * e, 46.0f * e, 0.50f, a, a * 0.58f, a * 0.18f);
	}
	CiGlow(x + w * 0.48f, y + h * 0.44f, w * 0.42f, h * 0.34f, 0.30f, sum[0], sum[1] * 0.55f, sum[2] * 0.2f);
	g_ci.addBlend = false;
}

static void DrawFinalContinue(const Sf2hdFinal* g) {
	const float W = g_ci.W; const bool wide = W > 1500.0f;
	CiSlot* s = g_ci.fi;
	CiCover(s[FI_FONDO].texAux ? s[FI_FONDO].texAux : s[FI_FONDO].tex, s[FI_FONDO].w, s[FI_FONDO].h, 1.05f, 0.5f, 0.5f, 0, 0, 1, 0.30f, 0.30f, 0.30f, 0, 0, 0);
	CiShade(90 / 255.f, 6 / 255.f, 12 / 255.f, 44 / 255.f);
	const float cx = wide ? 590.0f : 400.0f;
	const float fin = g->over > 1 ? CiSm(float(g->over), 2, 40) : 0.0f;
	const float e = wide ? (940.0f / 1024.0f) : 0.82f;
	if (g_ci.cone) CiRectU(g_ci.cone, cx - 650.0f, 0, cx + 650.0f, 1080.0f, 0, 0, 1, 1, 0.36f - 0.22f * fin, 1.0f, 226 / 255.f, 170 / 255.f);
	const float pe = wide ? 0.735f : 0.60f, pw = s[FI_OFF].w * pe, ph = s[FI_OFF].h * pe;
	DrawFinalPanel(g, W - pw - (wide ? 24.0f : 4.0f), 1080.0f - ph, pe);
	const float mixv = g->start ? CiSm(float(g->start), 1, 12) : 0.0f;
	const float outv = g->start ? CiSm(float(g->start), 9, 18) : 0.0f;
	if (outv < 1.0f) FiFigura(g->los, false, cx, 1080.0f, e, false, 1.0f - outv, 0.35f * (1.0f - fin), 1, 214 / 255.f, 140 / 255.f, fin);
	if (mixv > 0.0f) FiFigura(g->los, true,  cx, 1080.0f, e, false, mixv, 0.35f * outv, 1, 214 / 255.f, 140 / 255.f);
	FiVelo(800, 0, 1080, 0.6f, 4 / 255.f, 6 / 255.f, 18 / 255.f);
	const float* c = kFinalLetra[FL_CONTINUE];
	const float cw = wide ? 760.0f : 600.0f, ch = cw * c[3] / c[2], go = g->over > 1 ? CiSm(float(g->over), 8, 22) : 0.0f;
	if (g->over < 10) FiLetra(FL_CONTINUE, wide ? 610.0f : 392.0f, wide ? 62.0f : 60.0f, ch, 0.5f, g->over > 1 ? (1.0f - CiSm(float(g->over), 2, 10)) : 1.0f);
	if (go > 0.0f)    FiLetra(FL_OVER,     wide ? 610.0f : 392.0f, wide ? 62.0f : 60.0f, ch, 0.5f, go);
	FiLetra(FL_NOMBRE + g->los, 40.0f, 975.0f, wide ? 78.0f : 66.0f, 0, 1);
	if (!g->start && !g->over) FiLetra(g->coin ? FL_START : FL_COIN, wide ? 990.0f : 700.0f, 985.0f, wide ? 60.0f : 52.0f, 0.5f, 1);
	if (g->over > 132) CiShade(CiSm(float(g->over), 132, 150), 0, 0, 0);
	if (g->start && g->start < 24) {
		const float k = 1.0f - CiSm(float(g->start), 2, 24);
		g_ci.addBlend = true; CiShade(0.34f * k, 1, 0.82f, 0.52f); g_ci.addBlend = false;
	}
	CiShade(1.0f - g->light / 15.0f, 0, 0, 0);
}

static bool BeginCanvas(bool wide, int screenW, int screenH) {
	if (screenW <= 0 || screenH <= 0 || !g_ci.prog) return false;
	const float bw = float(screenW), bh = float(screenH);
	const float asp = wide ? (16.0f / 9.0f) : (4.0f / 3.0f);
	float vw = bw, vh = vw / asp;
	if (vh > bh) { vh = bh; vw = vh * asp; }
	g_ci.bx = (bw - vw) * 0.5f;
	g_ci.by = (bh - vh) * 0.5f;
	g_ci.k = vh / 1080.0f;
	g_ci.W = vw / g_ci.k;
	g_ci.invW = 1.0f / bw;
	g_ci.invH = 1.0f / bh;
	g_ci.ringIdx = (g_ci.ringIdx + 1) & (kCiRing - 1);
	g_ci.vboOff = 0;
	g_ci.addBlend = false;
	g_ci.gris = 0.0f;

	g_ci.gl.Enable(GL_BLEND);
	g_ci.gl.Enable(GL_SCISSOR_TEST);
	const int sl = (int)(g_ci.bx + 0.5f), st = (int)(g_ci.by + 0.5f);
	const int sw = (int)(vw + 0.5f), sh = (int)(vh + 0.5f);
	g_ci.gl.Scissor(sl, screenH - (st + sh), sw, sh);
	return true;
}

static void EndCanvas() {
	g_ci.gl.Disable(GL_SCISSOR_TEST);
	g_ci.gl.Disable(GL_BLEND);
	g_ci.gl.BindVertexArray(0);
	g_ci.gl.UseProgram(0);
	g_ci.gl.ActiveTexture(GL_TEXTURE0);
}

static GLuint LinkCiProg(const char* vsSrc, const char* fsSrc) {
	GLuint vs = g_ci.gl.CreateShader(GL_VERTEX_SHADER);
	g_ci.gl.ShaderSource(vs, 1, &vsSrc, nullptr); g_ci.gl.CompileShader(vs);
	GLuint fs = g_ci.gl.CreateShader(GL_FRAGMENT_SHADER);
	g_ci.gl.ShaderSource(fs, 1, &fsSrc, nullptr); g_ci.gl.CompileShader(fs);
	GLuint p = g_ci.gl.CreateProgram();
	g_ci.gl.AttachShader(p, vs); g_ci.gl.AttachShader(p, fs); g_ci.gl.LinkProgram(p);
	g_ci.gl.DeleteShader(vs); g_ci.gl.DeleteShader(fs);
	GLint ok = 0; g_ci.gl.GetProgramiv(p, GL_LINK_STATUS, &ok);
	if (!ok) { g_ci.gl.DeleteProgram(p); return 0; }
	return p;
}

} // namespace

void Sf2hdCineV107Init() {
	if (g_ci.inited) return;
	if (!g_ci.gl.load()) return;

	g_ci.prog = LinkCiProg(kCiVs, kCiFs);
	g_ci.progPanel = LinkCiProg(kCiVs, kPanelFs);
	if (!g_ci.prog) return;
	g_ci.uTex = g_ci.gl.GetUniformLocation(g_ci.prog, "uTex");
	g_ci.uHasTex = g_ci.gl.GetUniformLocation(g_ci.prog, "uHasTex");
	g_ci.uGris = g_ci.gl.GetUniformLocation(g_ci.prog, "uGris");
	if (g_ci.progPanel) {
		g_ci.pOff = g_ci.gl.GetUniformLocation(g_ci.progPanel, "uOff");
		g_ci.pOn  = g_ci.gl.GetUniformLocation(g_ci.progPanel, "uOn");
		g_ci.pEst = g_ci.gl.GetUniformLocation(g_ci.progPanel, "uEst");
		g_ci.pH   = g_ci.gl.GetUniformLocation(g_ci.progPanel, "uH");
	}

	g_ci.gl.GenVertexArrays(kCiRing, g_ci.vao);
	g_ci.gl.GenBuffers(kCiRing, g_ci.vbo);
	for (int i = 0; i < kCiRing; ++i) {
		g_ci.gl.BindVertexArray(g_ci.vao[i]);
		g_ci.gl.BindBuffer(GL_ARRAY_BUFFER, g_ci.vbo[i]);
		g_ci.gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(kCiMaxVerts * sizeof(CiVert)), nullptr, GL_STREAM_DRAW);
		g_ci.gl.EnableVertexAttribArray(0); g_ci.gl.VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(CiVert), (const void*)offsetof(CiVert, x));
		g_ci.gl.EnableVertexAttribArray(1); g_ci.gl.VertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(CiVert), (const void*)offsetof(CiVert, u));
		g_ci.gl.EnableVertexAttribArray(2); g_ci.gl.VertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(CiVert), (const void*)offsetof(CiVert, r));
	}
	g_ci.gl.BindVertexArray(0);

	// Procedural glow dot, vignette, spotlight cone, and 8x8 Continue bulb state texture
	unsigned char q[64 * 64];
	for (int k = 0; k < 2; ++k) {
		for (int y = 0; y < 64; ++y)
			for (int x = 0; x < 64; ++x) {
				float u = (x - 31.5f) / 31.5f, v = (y - 31.5f) / 31.5f;
				float r = k ? (powf(std::min(1.0f, u * u * 0.65f + v * v * 0.482f), 1.5f) * 0.45f)
				            : ((u * u + v * v >= 1.0f) ? 0.0f : std::max(0.0f, expf(-(u * u + v * v) * 6.76f) - 0.0012f));
				q[y * 64 + x] = (unsigned char)(r * 255.0f + 0.5f);
			}
		(k ? g_ci.vig : g_ci.dot) = MakeTexRgbaOrA8(64, 64, nullptr, q);
	}
	for (int y = 0; y < 64; ++y)
		for (int x = 0; x < 64; ++x) {
			const float X = (x + 0.5f) / 64.0f * 1300.0f, Y = (y + 0.5f) / 64.0f * 1080.0f;
			const float kk = (Y + 60.0f) / 1200.0f, l = 520.0f - 440.0f * kk, r = 820.0f + 400.0f * kk;
			q[y * 64 + x] = (unsigned char)(CiSm(X, l - 80.0f, l + 80.0f) * CiSm(-X, -r - 80.0f, -r + 80.0f) * 255.0f + 0.5f);
		}
	g_ci.cone = MakeTexRgbaOrA8(64, 64, nullptr, q);
	unsigned char estZero[8 * 8 * 4] = {};
	g_ci.est = MakeTexRgbaOrA8(8, 8, estZero, nullptr);

	g_ci.inited = true;
	printf("[CINE107] OpenGL 4.5 VS/Defeat/Continue cinematics initialized!\n");
}

void Sf2hdCineV107Shutdown() {
	if (!g_ci.inited) return;
	CiClear();
	FiClear();
	if (g_ci.dot)       { g_ci.gl.DeleteTextures(1, &g_ci.dot); g_ci.dot = 0; }
	if (g_ci.vig)       { g_ci.gl.DeleteTextures(1, &g_ci.vig); g_ci.vig = 0; }
	if (g_ci.cone)      { g_ci.gl.DeleteTextures(1, &g_ci.cone); g_ci.cone = 0; }
	if (g_ci.est)       { g_ci.gl.DeleteTextures(1, &g_ci.est); g_ci.est = 0; }
	if (g_ci.vao[0])    { g_ci.gl.DeleteVertexArrays(kCiRing, g_ci.vao); memset(g_ci.vao, 0, sizeof(g_ci.vao)); }
	if (g_ci.vbo[0])    { g_ci.gl.DeleteBuffers(kCiRing, g_ci.vbo); memset(g_ci.vbo, 0, sizeof(g_ci.vbo)); }
	if (g_ci.prog)      { g_ci.gl.DeleteProgram(g_ci.prog); g_ci.prog = 0; }
	if (g_ci.progPanel) { g_ci.gl.DeleteProgram(g_ci.progPanel); g_ci.progPanel = 0; }
	g_ci.inited = false;
}

bool Sf2hdCineV107Draw(int screenW, int screenH) {
	if (!g_ci.inited) Sf2hdCineV107Init();
	if (!g_ci.inited) return false;

	bool drew = false;

	// 1) Defeat Quote & Continue (sf2hd_final_draw.h)
	const Sf2hdFinal* fg = Sf2hdFinalGet();
	if (!fg) {
		if (!g_ci.fiIdle && !FiIsBusy()) FiClear();
	} else {
		const int ready = FiLoad(fg);
		if (fg->scene && ready >= 0 && BeginCanvas(fg->wide != 0, screenW, screenH)) {
			if (!ready) CiShade(1, 0, 0, 0);
			else if (fg->scene == 1) DrawFinalQuote(fg);
			else DrawFinalContinue(fg);
			EndCanvas();
			drew = true;
		}
	}

	// 2) VS "Miradas" (sf2hd_cine_draw.h)
	const Sf2hdCine* cg = Sf2hdCineGet();
	if (!cg || (!cg->scene && cg->warm[0] < 0 && cg->warm[1] < 0)) {
		if (!g_ci.ciIdle && !CiIsBusy()) CiClear();
		g_ci.ciWait = 0;
	} else if (!cg->scene) {
		CiLoad(cg->warm, cg->alt, false);
		g_ci.ciWait = 0;
	} else {
		const int ready = CiLoad(cg->ch, cg->alt, true);
		if (ready >= 0) {
			if (cg->t < g_ci.ciLast) g_ci.ciWait = 0;
			g_ci.ciLast = cg->t;
			if (!ready) g_ci.ciWait = cg->t;
			if (BeginCanvas(cg->wide != 0, screenW, screenH)) {
				if (ready) DrawVersusScene(cg, float(cg->t - g_ci.ciWait));
				else CiShade(1, 0, 0, 0);
				EndCanvas();
				drew = true;
			}
		}
	}

	return drew;
}

void Sf2hdConsejoV107DrawImGui(int screenW, int screenH, bool menuOpen, void* smallFont) {
	if (menuOpen || Sf2hdTrainingAsked()) return;
	const Sf2hdConsejo* c = Sf2hdConsejoGet();
	if (!c) return;
	float a = std::min(1.0f, c->t / 0.5f);
	if (c->fin > 0.0f) a = std::min(a, 1.0f - c->fin);
	if (a <= 0.005f) return;
	a = a * a * (3.0f - 2.0f * a);

	static const char* const kTips[4] = {
		"Pressione L3 + R3 a qualquer momento para abrir o Menu SF2HD",
		"Alterne 4:3 / 16:9, Iluminação e Cenários 3D na aba Gráficos",
		"Ajuste a Velocidade da Luta (100% a 150%) em Jogar & Modos",
		"SF2HD v1.0.7 por Alex Cruz  ·  Port Nintendo Switch por Breno"
	};
	const char* txt = kTips[(c->cual >= 0 && c->cual < 4) ? c->cual : 0];
	ImDrawList* dl = ImGui::GetForegroundDrawList();
	ImFont* font = smallFont ? (ImFont*)smallFont : ImGui::GetFont();
	const float sz = std::max(18.0f, (float)screenH * 0.028f);
	ImVec2 tsz = font->CalcTextSizeA(sz, (float)screenW, 0.0f, txt);
	const float x = ((float)screenW - tsz.x) * 0.5f;
	const float y = (float)screenH - tsz.y - (float)screenH * 0.028f;
	const ImU32 sh = IM_COL32(6, 8, 14, (int)(a * 170.0f));
	const ImU32 fg = IM_COL32(236, 231, 220, (int)(a * 235.0f));
	dl->AddText(font, sz, ImVec2(x + 2.0f, y + 2.0f), sh, txt);
	dl->AddText(font, sz, ImVec2(x, y), fg, txt);
}
