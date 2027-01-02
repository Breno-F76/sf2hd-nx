// SF2HD v1.0.7 — Native OpenGL 4.5 3D Stages Renderer (stage3d) for Nintendo Switch.
// Complete Bloco 1A + 1B + 1C port (OpenGL 4.5 Core, joinable Core-2 thread — NEVER detach()!).
#include "switch_stage3d.h"
#include "sf2hd_stage3d.h"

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
#include <cstring>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#ifndef GL_COMPRESSED_RGBA_S3TC_DXT1_EXT
#define GL_COMPRESSED_RGBA_S3TC_DXT1_EXT 0x83F1
#endif
#ifndef GL_COMPRESSED_RGBA_S3TC_DXT5_EXT
#define GL_COMPRESSED_RGBA_S3TC_DXT5_EXT 0x83F3
#endif
#ifndef GL_BGRA
#define GL_BGRA 0x80E1
#endif
#ifndef GL_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_TEXTURE_MAX_ANISOTROPY_EXT 0x84FE
#endif
#ifndef GL_TEXTURE_LOD_BIAS
#define GL_TEXTURE_LOD_BIAS 0x8501
#endif
#ifndef GL_DEPTH_COMPONENT24
#define GL_DEPTH_COMPONENT24 0x81A6
#endif

namespace {

static constexpr int S3D_W = 1536;
static constexpr int S3D_H = 896;
static constexpr int S3D_FAST_W = 1024;
static constexpr int S3D_FAST_H = 597;
static constexpr int S3D_MIR_W = 768;
static constexpr int S3D_MIR_H = 448;
static constexpr int S3D_MIR_TW = 1024;
static constexpr int S3D_MIR_TH = 512;
static constexpr int S3D_MAX_LIGHTS = 8;
static constexpr int SFFO_KNOTS = 160;

struct S3dGl {
	using PFN_CreateShader = GLuint (*)(GLenum);
	using PFN_ShaderSource = void (*)(GLuint, GLsizei, const char* const*, const GLint*);
	using PFN_CompileShader = void (*)(GLuint);
	using PFN_GetShaderiv = void (*)(GLuint, GLenum, GLint*);
	using PFN_GetShaderInfoLog = void (*)(GLuint, GLsizei, GLsizei*, char*);
	using PFN_DeleteShader = void (*)(GLuint);
	using PFN_CreateProgram = GLuint (*)();
	using PFN_AttachShader = void (*)(GLuint, GLuint);
	using PFN_LinkProgram = void (*)(GLuint);
	using PFN_GetProgramiv = void (*)(GLuint, GLenum, GLint*);
	using PFN_GetProgramInfoLog = void (*)(GLuint, GLsizei, GLsizei*, char*);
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
	using PFN_GenFramebuffers = void (*)(GLsizei, GLuint*);
	using PFN_DeleteFramebuffers = void (*)(GLsizei, const GLuint*);
	using PFN_BindFramebuffer = void (*)(GLenum, GLuint);
	using PFN_FramebufferTexture2D = void (*)(GLenum, GLenum, GLenum, GLuint, GLint);
	using PFN_FramebufferRenderbuffer = void (*)(GLenum, GLenum, GLenum, GLuint);
	using PFN_GenRenderbuffers = void (*)(GLsizei, GLuint*);
	using PFN_DeleteRenderbuffers = void (*)(GLsizei, const GLuint*);
	using PFN_BindRenderbuffer = void (*)(GLenum, GLuint);
	using PFN_RenderbufferStorage = void (*)(GLenum, GLenum, GLsizei, GLsizei);
	using PFN_GenTextures = void (*)(GLsizei, GLuint*);
	using PFN_DeleteTextures = void (*)(GLsizei, const GLuint*);
	using PFN_ActiveTexture = void (*)(GLenum);
	using PFN_BindTexture = void (*)(GLenum, GLuint);
	using PFN_TexParameteri = void (*)(GLenum, GLenum, GLint);
	using PFN_TexParameterf = void (*)(GLenum, GLenum, GLfloat);
	using PFN_TexImage2D = void (*)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
	using PFN_CompressedTexImage2D = void (*)(GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, const void*);
	using PFN_Viewport = void (*)(GLint, GLint, GLsizei, GLsizei);
	using PFN_ClearColor = void (*)(GLfloat, GLfloat, GLfloat, GLfloat);
	using PFN_ClearDepth = void (*)(GLdouble);
	using PFN_Clear = void (*)(GLbitfield);
	using PFN_Enable = void (*)(GLenum);
	using PFN_Disable = void (*)(GLenum);
	using PFN_DepthMask = void (*)(GLboolean);
	using PFN_DepthFunc = void (*)(GLenum);
	using PFN_ColorMask = void (*)(GLboolean, GLboolean, GLboolean, GLboolean);
	using PFN_BlendFunc = void (*)(GLenum, GLenum);
	using PFN_BlendFuncSeparate = void (*)(GLenum, GLenum, GLenum, GLenum);
	using PFN_PolygonOffset = void (*)(GLfloat, GLfloat);
	using PFN_DrawArrays = void (*)(GLenum, GLint, GLsizei);
	using PFN_DrawElements = void (*)(GLenum, GLsizei, GLenum, const void*);

	PFN_CreateShader CreateShader = nullptr;
	PFN_ShaderSource ShaderSource = nullptr;
	PFN_CompileShader CompileShader = nullptr;
	PFN_GetShaderiv GetShaderiv = nullptr;
	PFN_GetShaderInfoLog GetShaderInfoLog = nullptr;
	PFN_DeleteShader DeleteShader = nullptr;
	PFN_CreateProgram CreateProgram = nullptr;
	PFN_AttachShader AttachShader = nullptr;
	PFN_LinkProgram LinkProgram = nullptr;
	PFN_GetProgramiv GetProgramiv = nullptr;
	PFN_GetProgramInfoLog GetProgramInfoLog = nullptr;
	PFN_DeleteProgram DeleteProgram = nullptr;
	PFN_UseProgram UseProgram = nullptr;
	PFN_GetUniformLocation GetUniformLocation = nullptr;
	PFN_Uniform1i Uniform1i = nullptr;
	PFN_Uniform1f Uniform1f = nullptr;
	PFN_Uniform4fv Uniform4fv = nullptr;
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
	PFN_GenFramebuffers GenFramebuffers = nullptr;
	PFN_DeleteFramebuffers DeleteFramebuffers = nullptr;
	PFN_BindFramebuffer BindFramebuffer = nullptr;
	PFN_FramebufferTexture2D FramebufferTexture2D = nullptr;
	PFN_FramebufferRenderbuffer FramebufferRenderbuffer = nullptr;
	PFN_GenRenderbuffers GenRenderbuffers = nullptr;
	PFN_DeleteRenderbuffers DeleteRenderbuffers = nullptr;
	PFN_BindRenderbuffer BindRenderbuffer = nullptr;
	PFN_RenderbufferStorage RenderbufferStorage = nullptr;
	PFN_GenTextures GenTextures = nullptr;
	PFN_DeleteTextures DeleteTextures = nullptr;
	PFN_ActiveTexture ActiveTexture = nullptr;
	PFN_BindTexture BindTexture = nullptr;
	PFN_TexParameteri TexParameteri = nullptr;
	PFN_TexParameterf TexParameterf = nullptr;
	PFN_TexImage2D TexImage2D = nullptr;
	PFN_CompressedTexImage2D CompressedTexImage2D = nullptr;
	PFN_Viewport Viewport = nullptr;
	PFN_ClearColor ClearColor = nullptr;
	PFN_ClearDepth ClearDepth = nullptr;
	PFN_Clear Clear = nullptr;
	PFN_Enable Enable = nullptr;
	PFN_Disable Disable = nullptr;
	PFN_DepthMask DepthMask = nullptr;
	PFN_DepthFunc DepthFunc = nullptr;
	PFN_ColorMask ColorMask = nullptr;
	PFN_BlendFunc BlendFunc = nullptr;
	PFN_BlendFuncSeparate BlendFuncSeparate = nullptr;
	PFN_PolygonOffset PolygonOffset = nullptr;
	PFN_DrawArrays DrawArrays = nullptr;
	PFN_DrawElements DrawElements = nullptr;

	bool load() {
#ifdef __SWITCH__
#define S3LOAD(fn) fn = (PFN_##fn)eglGetProcAddress("gl" #fn); if (!fn) { printf("[STAGE3D] Missing gl%s\n", #fn); return false; }
		S3LOAD(CreateShader); S3LOAD(ShaderSource); S3LOAD(CompileShader); S3LOAD(GetShaderiv); S3LOAD(GetShaderInfoLog); S3LOAD(DeleteShader);
		S3LOAD(CreateProgram); S3LOAD(AttachShader); S3LOAD(LinkProgram); S3LOAD(GetProgramiv); S3LOAD(GetProgramInfoLog); S3LOAD(DeleteProgram);
		S3LOAD(UseProgram); S3LOAD(GetUniformLocation); S3LOAD(Uniform1i); S3LOAD(Uniform1f); S3LOAD(Uniform4fv);
		S3LOAD(GenVertexArrays); S3LOAD(DeleteVertexArrays); S3LOAD(BindVertexArray);
		S3LOAD(GenBuffers); S3LOAD(DeleteBuffers); S3LOAD(BindBuffer); S3LOAD(BufferData); S3LOAD(BufferSubData);
		S3LOAD(EnableVertexAttribArray); S3LOAD(VertexAttribPointer);
		S3LOAD(GenFramebuffers); S3LOAD(DeleteFramebuffers); S3LOAD(BindFramebuffer);
		S3LOAD(FramebufferTexture2D); S3LOAD(FramebufferRenderbuffer);
		S3LOAD(GenRenderbuffers); S3LOAD(DeleteRenderbuffers); S3LOAD(BindRenderbuffer); S3LOAD(RenderbufferStorage);
		S3LOAD(GenTextures); S3LOAD(DeleteTextures); S3LOAD(ActiveTexture); S3LOAD(BindTexture);
		S3LOAD(TexParameteri); S3LOAD(TexParameterf); S3LOAD(TexImage2D); S3LOAD(CompressedTexImage2D);
		S3LOAD(Viewport); S3LOAD(ClearColor); S3LOAD(ClearDepth); S3LOAD(Clear);
		S3LOAD(Enable); S3LOAD(Disable); S3LOAD(DepthMask); S3LOAD(DepthFunc); S3LOAD(ColorMask);
		S3LOAD(BlendFunc); S3LOAD(BlendFuncSeparate); S3LOAD(PolygonOffset); S3LOAD(DrawArrays); S3LOAD(DrawElements);
#undef S3LOAD
		return true;
#else
		return false;
#endif
	}
};

// --- Blanka's 3D Snake (sf2hd_stage3d_follow.h) ---
struct FollowV { float x, y, z; };
static inline FollowV operator+(FollowV a, FollowV b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
static inline FollowV operator-(FollowV a, FollowV b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
static inline FollowV operator*(FollowV a, float k)   { return { a.x * k, a.y * k, a.z * k }; }
static inline float FollowDot(FollowV a, FollowV b)   { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline FollowV FollowCross(FollowV a, FollowV b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
static inline FollowV FollowUnit(FollowV a) { return a * (1.0f / sqrtf(std::max(1e-12f, FollowDot(a, a)))); }
struct FollowKnot { FollowV c, t, d, s, n, p, b; float r, k; };
struct FollowRest { float p[3]; unsigned char n[4]; float uv[4]; unsigned char c[4]; int part; };
struct FollowState {
	std::vector<FollowRest> rest;
	std::vector<FollowV> p, n, d;
	std::vector<float> light;
	std::vector<int> first;
	std::vector<unsigned char> dynVerts;
	int nlight = 0, nang = 0;
	float length = 0.0f, time = -1e9f;
	GLuint vao = 0, vb = 0, ib = 0;
	FollowKnot k[SFFO_KNOTS];
};

// --- Dhalsim's Boned 3D Elephants (sf2hd_stage3d_manada.h) ---
struct HerdState {
	std::shared_ptr<sf2hd::manada> data;
	GLuint vao = 0, vb = 0, ib = 0;
	GLuint spotVao = 0, spotVb = 0;
};

struct S3dAsyncLoad {
	Sf2hdStage3dData data;
	std::atomic<bool> done{false};
};

struct S3dState {
	S3dGl gl;
	bool inited = false;
	bool enabled = true;

	// Main unified 3D shader (geometry + lightmap + relief + tone + water + pool + mojado + rain tint + 0..8 lights)
	GLuint prog = 0;
	GLint uCam = -1, uPrj = -1, uGiro = -1, uMed = -1, uSitio = -1, uDia = -1;
	GLint uPar = -1, uOjo = -1, uLp = -1, uLc = -1, uGr = -1, uCercaLejos = -1;
	GLint uNumLights = -1, uHasMap = -1, uHasRel = -1, uHasTone = -1, uColorPoder = -1;
	GLint uTex = -1, uMapa = -1, uRel = -1, uEspejo = -1;
	GLint uMojado = -1, uMo = -1;
	GLint uAgua = -1, uReflejo = -1, uPulido = -1, uEstelas = -1;
	GLint uAg = -1, uAc = -1, uAt = -1, uAn = -1, uPu = -1, uEs = -1;
	GLint uPoolMode = -1, uPz = -1;
	GLint uRainTint = -1;

	// Elephants boned skinning shader + shadow spot shader
	GLuint progHerd = 0, progSpot = 0;
	GLint hCam = -1, hPrj = -1, hGiro = -1, hMed = -1, hHue = -1, hGesto = -1;
	GLint hPar = -1, hOjo = -1, hLp = -1, hLc = -1, hPl = -1, hTone = -1, hCercaLejos = -1, hNumLights = -1, hTex = -1;
	GLint sCam = -1, sPrj = -1, sGiro = -1, sMed = -1, sSitio = -1, sDia = -1;

	// Ken's Living Sea + Splashes shaders
	GLuint progMar = 0, progDrop = 0;
	GLint mCam = -1, mPrj = -1, mHora = -1, mMed = -1, mOla = -1, mLej = -1;
	GLint mPar = -1, mOjo = -1, mRe = -1, mLe = -1, mLp = -1, mLc = -1, mCercaLejos = -1, mNumLights = -1;
	GLint mDi = -1, mPa = -1, mHo = -1, mTi = -1, mTr = -1, mOp = -1, mTex = -1;
	GLint dCam = -1, dPrj = -1, dHora = -1, dMed = -1, dOla = -1, dLej = -1;
	GLint dPar = -1, dRe = -1, dLe = -1, dTex = -1;

	// Fullscreen overlay shader for Sun/Rays & Round 2 Rain streaks
	GLuint progOv = 0, ovVao = 0, ovVb = 0;
	GLint ovMode = -1, ovA = -1, ovB = -1, ovC = -1;

	// FBOs: main 1536x896, foreground 1536x896, mirror 1024x512 (768x448 used)
	GLuint fbo = 0, colorTex = 0, depthRb = 0;
	GLuint frontFbo = 0, frontTex = 0;
	GLuint mirFbo = 0, mirTex = 0, mirDepthRb = 0;
	bool hasFrontPainted = false;
	int lastRenderW = S3D_W, lastRenderH = S3D_H;

	// Active loaded stage
	int stage = -1;
	int state = 0; // 0=idle, 1=loading on Core 2, 2=uploading, 3=ready, 4=failed
	int step = 0;
	const Sf2hdStage3d* def = nullptr;
	std::shared_ptr<S3dAsyncLoad> load;
	std::thread loaderThr;

	GLuint vao = 0, vb = 0, ib = 0;
	int nvert = 0, nindex = 0;
	std::vector<GLuint> tex;

	FollowState follow;
	HerdState herd;
};

static S3dState g_s3;

// ============================================================================
// GLSL 330 Core Shaders
// ============================================================================
static const char* const kS3dVs = R"GLSL(
#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec4 aNorm;
layout(location=2) in vec2 aUv0;
layout(location=3) in vec2 aUv1;
layout(location=4) in vec4 aCol;

uniform vec4 uCam;
uniform vec4 uPrj;
uniform vec4 uGiro;
uniform vec4 uMed;
uniform vec4 uSitio[3];
uniform vec4 uDia[2];

out vec4 vT;
out vec4 vN;
out vec3 vW;
out vec4 vC;

void main() {
	vec4 q = vec4(aPos, 1.0);
	vec3 p = vec3(dot(uSitio[0], q), dot(uSitio[1], q), dot(uSitio[2], q));
	vec3 n = aNorm.xyz - 0.50196;
	vec3 nw = vec3(dot(uSitio[0].xyz, n), dot(uSitio[1].xyz, n), dot(uSitio[2].xyz, n)) + 0.50196;

	vec4 col = aCol;
	col.rgb *= 1.0 + uDia[1].rgb * clamp(2.0 * dot(nw - 0.50196, uDia[0].xyz), 0.0, 1.0);
	col.a *= 1.0 - uMed.w;

	float w = uCam.y + p.y;
	float x_ndc = (p.x - uCam.x) * uPrj.x + uMed.x * w;
	float y_d3d = (w * (1.0 - uCam.w / 112.0) -
		(uGiro.w == 0.0 ? (uCam.z - p.z * (1.0 - 2.0 * uGiro.z)) : (p.z - uCam.z + uGiro.w * w)) * uCam.y / 112.0)
		* (1.0 + uMed.z) + uMed.y * w;
	float z_d3d = w * uPrj.y + uPrj.z;

	gl_Position = vec4(x_ndc, -y_d3d, 2.0 * z_d3d - w, w);
	vT = vec4(aUv0 + uGiro.xy, aUv1);
	vN = vec4(nw, aNorm.w);
	vW = p;
	vC = col;
}
)GLSL";

static const char* const kS3dFs = R"GLSL(
#version 330 core
in vec4 vT;
in vec4 vN;
in vec3 vW;
in vec4 vC;

uniform sampler2D uTex;
uniform sampler2D uMapa;
uniform sampler2D uRel;
uniform sampler2D uEspejo;

uniform vec4 uPar; // bright, map_max, force, sheet (or -clear)
uniform vec4 uOjo; // cx, -D, HC, depth
uniform vec4 uLp[8];
uniform vec4 uLc[8];
uniform vec4 uGr[5];
uniform vec4 uCercaLejos;
uniform int uNumLights;
uniform int uHasMap;
uniform int uHasRel;
uniform int uHasTone;
uniform int uColorPoder;

// Wet skin (Blanka snake)
uniform int uMojado;
uniform vec4 uMo[5];

// Water floor / reflections / ripples / streaks
uniform int uAgua;
uniform int uReflejo;
uniform int uPulido;
uniform int uEstelas;
uniform vec4 uAg;
uniform vec4 uAc;
uniform vec4 uAt;
uniform vec4 uAn[6];
uniform vec4 uPu[2];
uniform vec4 uEs[6];

// Honda Bathhouse Pool (1..5)
uniform int uPoolMode;
uniform vec4 uPz[5];

// Round 2 Rain tint + lightning flash
uniform vec4 uRainTint; // rgb = tint, a = wet/flash boost

out vec4 fragColor;

vec3 toLin(vec3 c) { return c * (c * (c * 0.305306011 + 0.682171111) + 0.012522878); }
vec3 toSrgb(vec3 c) { return max(1.055 * pow(max(c, vec3(1e-6)), vec3(0.416666667)) - 0.055, vec3(0.0)); }
float sq(float x) { return x * x; }

void main() {
	vec4 t = vT;
	vec4 n = vN;
	vec4 a = texture(uTex, t.xy) * vC;

	if (uMojado != 0) {
		float h = vC.a > 0.004 ? (a.a / max(vC.a, 0.004)) : 0.5;
		float hu = texture(uTex, t.xy + vec2(uMo[3].w, 0.0)).a - h;
		float hv = texture(uTex, t.xy + vec2(0.0, uMo[4].w)).a - h;
		float an = t.z / max(t.w, 1e-4);
		float fu = t.w > 1e-3 ? length(t.zw) : 0.0;
		vec4 x = vec4(an + hv * uMo[0].x, an + hv * uMo[0].x * 1.6, an + uMo[2].x + hv * uMo[0].x, 0.0) / vec4(uMo[0].z, uMo[1].x, uMo[2].y, 1.0);
		x = exp(-x * x);
		float pu = clamp(1.0 - hu * uMo[0].y, 0.0, 1.7);
		vec3 pi = normalize(n.xyz * 2.0 - 1.0039216);
		float bo = pow(1.0 - min(abs(dot(pi, normalize(uOjo.xyz - vW))), 1.0), 2.6) * max(dot(pi, vec3(0.62, 0.10, 0.78)), 0.0) * uMo[1].z * vC.a;
		float br = min(fu * ((x.x * uMo[0].w + x.z * uMo[2].z) * pu + x.y * uMo[1].y * (0.4 * h + 1.7 * smoothstep(0.60, 0.84, h))) + bo, 0.92);
		a.rgb = 1.0 - (1.0 - a.rgb) * (1.0 - br * mix(uMo[3].rgb, uMo[4].rgb, br * br));
		a.a = 1.0;
	}

	float sEye = 1.0, alto = 0.0, prof = 0.0, agua = 0.0;
	vec4 qAgua = vec4(0.0);
	if (uAgua != 0) {
		sEye = uOjo.y / (uOjo.y - vW.y);
		t.zw = vec2(vW.x * uAc.x + uAc.y, (sEye - uAc.z) * uAc.w);
		qAgua = texture(uRel, t.zw);
		alto = a.a * 1.1 - 0.75;
		prof = uAg.x - (qAgua.r * 3.2 - 2.2) - alto;
		if (uPulido != 0) {
			agua = a.a; a.a = 1.0; n.w = mix(n.w, 0.75, agua);
		} else {
			agua = smoothstep(0.0, 0.28, prof) * qAgua.g;
			float hum = smoothstep(-0.62, 0.05, prof) * qAgua.g;
			vec3 seca = a.rgb * (0.9 + 0.2 * qAgua.a);
			a.rgb = mix(seca, pow(max(seca, vec3(1e-4)), vec3(1.25)) * vec3(0.62, 0.64, 0.66), 0.8 * hum) * (1.0 - 0.22 * agua);
			a.a = 1.0;
			n.w = mix(n.w, 0.75, agua);
		}
	}

	if (uHasMap != 0) {
		a.rgb *= texture(uMapa, t.zw).rgb * uPar.y;
	}

	// Honda Bathhouse Pool (1=water, 2=lip, 3=foam, 4=glazed tiles, 5=steam)
	if (uPoolMode == 1) {
		float T = uPz[0].x;
		float w1 = sin(vW.x * 0.14 + T * 2.1 + vW.y * 0.09);
		float w2 = cos(vW.x * 0.21 - T * 1.7 + vW.y * 0.15);
		float caust = smoothstep(0.15, 0.95, 0.5 + 0.28 * w1 + 0.22 * w2) * uPz[0].z;
		a.rgb = mix(a.rgb, vec3(0.22, 0.52, 0.58) * uPz[3].rgb, 0.28) + vec3(0.28, 0.42, 0.48) * caust * 0.35;
		n.w = 0.82;
	} else if (uPoolMode == 2 || uPoolMode == 3) {
		float T = uPz[0].x;
		float flow = 0.5 + 0.5 * sin(vW.x * 0.08 - T * 4.2 + vW.z * 0.12);
		a.rgb = mix(a.rgb, vec3(0.76, 0.94, 1.0) * uPz[3].rgb, 0.25 * flow * uPz[0].w);
		n.w = 0.82;
	} else if (uPoolMode == 4) {
		vec3 V = normalize(vW - uOjo.xyz);
		vec3 N1 = normalize(n.xyz * 2.0 - 1.0039216);
		vec3 r = reflect(V, N1);
		float u = (r.x + 0.35 * r.z) / max(abs(r.y), 0.2);
		float vi = exp(-sq((u + 0.34) / 0.045)) + 0.75 * exp(-sq((u + 0.20) / 0.030)) + 0.55 * exp(-sq((u + 0.09) / 0.022));
		a.rgb = 1.0 - (1.0 - a.rgb) * (1.0 - clamp(vi * uPz[2].y, 0.0, 1.0) * vec3(1.0, 0.97, 0.90));
	} else if (uPoolMode == 5) {
		float T = uPz[0].x;
		float q1 = texture(uTex, vec2(vW.x / 330.0 + T * 0.030, vW.z / 170.0 - T * 0.130)).a;
		float q2 = texture(uTex, vec2(vW.x / 210.0 - T * 0.024, vW.z / 130.0 - T * 0.200)).a;
		float al = smoothstep(0.72, 1.62, q1 + q2) * uPz[2].z * clamp(t.x * 7.0, 0.0, 1.0) * clamp((1.0 - t.x) * 7.0, 0.0, 1.0) * clamp(t.y * 6.0, 0.0, 1.0) * pow(max(1.0 - t.y, 0.0), 1.5) * vC.a;
		a = vec4(uPz[3].rgb, al);
		n.w = 0.0;
	}

	if (uHasTone != 0) {
		vec4 g1 = vec4(a.rgb, 1.0);
		a.rgb = clamp(vec3(dot(uGr[0], g1), dot(uGr[1], g1), dot(uGr[2], g1)), 0.0, 1.0);
		float airT = uGr[3].w * clamp((vW.y - uGr[4].x) * uGr[4].y, 0.0, 1.0) * clamp((uGr[4].z - vW.z) * uGr[4].w, 0.0, 1.0);
		a.rgb = mix(a.rgb, uGr[3].rgb, airT);
	}

	// Round 2 Rain storm tint & wet darkening
	a.rgb *= uRainTint.rgb;
	if (uRainTint.a > 0.001) {
		n.w = max(n.w, 0.55 * uRainTint.a);
	}

	if (uNumLights > 0) {
		vec3 N = n.xyz * 2.0 - 1.0039216;
		float len = dot(N, N);
		float plana = step(len, 0.1);
		N /= sqrt(max(len, 0.01));
		if (uHasRel != 0 && uAgua == 0) {
			N = normalize(texture(uRel, t.xy).rgb * 2.0 - 1.0039216);
		}
		vec3 V = normalize(uOjo.xyz - vW);
		vec3 dif = vec3(0.0), spe = vec3(0.0);
		float g = n.w;
		float ex = 6.0 + 90.0 * g * g;
		float lamina = (uColorPoder != 0) ? max(uPar.w, 0.0) : uPar.w;
		float focoK = clamp(-uPar.w, 0.0, 1.0);
		for (int k = 0; k < 8; ++k) {
			if (k >= uNumLights) break;
			vec3 d = uLp[k].xyz - vW;
			d.y *= uOjo.w;
			float r2 = dot(d, d) + 1.0;
			vec3 L = d / sqrt(r2);
			float v = clamp(1.0 - r2 * uLp[k].w, 0.0, 1.0);
			v *= v;
			float at = v * (0.55 / (1.0 + r2 * uCercaLejos.x) + 0.95 / (1.0 + r2 * uCercaLejos.y));
			float nl = mix(clamp((dot(N, L) + 0.12) / 1.12, 0.0, 1.0), lamina, plana);
			if (uColorPoder != 0) nl *= mix(1.0, nl, focoK);
			dif += uLc[k].rgb * (at * nl);
			spe += uLc[k].rgb * (v / (1.0 + r2 * uCercaLejos.y) * pow(clamp(dot(N, normalize(L + V)), 0.0, 1.0), ex) * (1.0 - plana));
		}
		vec3 al = toLin(a.rgb);
		if (uColorPoder != 0) {
			float lum = dot(al, vec3(0.30, 0.59, 0.11));
			vec3 am = mix(al, vec3(lum), focoK);
			dif -= min(dif.r, min(dif.g, dif.b)) * 0.85 * focoK;
			vec3 mas = (am + 0.012) * dif * uPar.z + spe * (g * g * 0.5 * uPar.z);
			a.rgb = toSrgb(al + max(1.0 - al, 0.0) * (1.0 - exp(-mas)));
		} else {
			vec3 mas = (al + 0.012) * dif * uPar.z + spe * (g * g * 0.5 * uPar.z);
			a.rgb = toSrgb(al + max(1.0 - al, 0.0) * (1.0 - exp(-mas)));
		}
	}
	a.rgb *= uPar.x;

	if (uAgua != 0) {
		vec2 o = vec2(qAgua.b - 0.5, texture(uRel, t.zw + uAg.zw).b - 0.5) * 7.4 + vec2(alto * 4.0, 0.0);
		float brillo = 0.0;
		if (uAt.w > 0.0) {
			for (int j = 0; j < 6; ++j) {
				vec2 d = vW.xy - uAn[j].xy;
				float r = length(d) + 0.01;
				float e = (r - uAn[j].z) / 3.2;
				float f = uAn[j].w * exp(-e * e) * cos(e * 2.6);
				o += (d / r) * f * 9.0;
				brillo += f;
			}
		}
		float lejos = clamp((uAc.z + 1.0 / uAc.w - sEye) * uAc.w, 0.0, 1.0);
		float kr = agua * (0.46 + 0.28 * lejos) * (0.55 + 0.45 * smoothstep(0.1, 0.7, prof)) * uAg.y;
		vec3 r3;
		if (uReflejo != 0) {
			// Mirror FBO is 768x448 inside 1024x512 (half of 1536x896)
			vec2 p = (gl_FragCoord.xy + o) / vec2(2048.0, 1024.0);
			p.x = clamp(p.x, 0.0006, 0.7494);
			p.y = clamp(p.y, 0.001, 0.873);
			vec2 h = vec2(0.0007, 0.0);
			r3 = textureLod(uEspejo, vec2(p.x - h.x, max(p.y - 6.0 / 1024.0, 0.001)), 0.0).rgb * 0.2 +
			     textureLod(uEspejo, vec2(p.x + h.x, max(p.y - 2.0 / 1024.0, 0.001)), 0.0).rgb * 0.3 +
			     textureLod(uEspejo, vec2(p.x - h.x, min(p.y + 2.0 / 1024.0, 0.873)), 0.0).rgb * 0.3 +
			     textureLod(uEspejo, vec2(p.x + h.x, min(p.y + 6.0 / 1024.0, 0.873)), 0.0).rgb * 0.2;
		} else {
			r3 = uAt.rgb * uPar.x * (0.8 + 0.4 * lejos + o.y * 0.02);
		}
		if (uPulido != 0) {
			if (uReflejo != 0) {
				a.rgb = toSrgb(toLin(a.rgb) + toLin(r3) * (uPu[0].y * agua * 0.55));
			}
		} else {
			a.rgb = a.rgb * (1.0 - kr) + (r3 + 0.02 * uPar.x) * kr + clamp(brillo, 0.0, 1.0) * agua * 0.50 * uPar.x * vec3(0.9, 0.97, 1.0);
		}
		if (uEstelas != 0) {
			float fi = uEs[5].x + (uOjo.z - vW.z) * sEye;
			float suma = 0.0;
			for (int k = 0; k < 4; ++k) {
				vec2 d = ((vW.x - uOjo.x) * sEye - (uEs[k].xz - uOjo.x) * uEs[k].yw) * uEs[4].w;
				suma += dot(exp(-d * d), vec2(1.0));
			}
			a.rgb = toSrgb(toLin(a.rgb) + uEs[4].rgb * (suma * clamp((fi - uEs[5].y) * uEs[5].z, 0.0, 1.0) * exp(-max(fi - uEs[5].y, 0.0) * uEs[5].w) * agua * uPar.x));
		}
	}

	fragColor = a;
}
)GLSL";

// --- Dhalsim's Boned 3D Elephants (manada_vs + piel + mancha_ps) ---
static const char* const kHerdVs = R"GLSL(
#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec4 aNorm;
layout(location=2) in vec2 aUv;
layout(location=3) in vec4 aIdx;
layout(location=4) in vec4 aW;
layout(location=5) in vec4 aK;
layout(location=6) in vec4 aA;

uniform vec4 uCam;
uniform vec4 uPrj;
uniform vec4 uGiro;
uniform vec4 uMed;
uniform vec4 uHue[90];
uniform vec4 uGesto;

out vec4 vT;
out vec4 vN;
out vec3 vW;
out vec4 vC;

void main() {
	vec4 q = vec4(aPos, 1.0);
	ivec4 b = ivec4(aIdx * 255.0 + 0.5) * 3;
	vec3 p = vec3(0.0), n = vec3(0.0), m = aNorm.xyz - 0.50196;
	for (int h = 0; h < 4; ++h) {
		int e = clamp(b[h], 0, 87);
		float wh = aW[h];
		p += wh * vec3(dot(uHue[e], q), dot(uHue[e + 1], q), dot(uHue[e + 2], q));
		n += wh * vec3(dot(uHue[e].xyz, m), dot(uHue[e + 1].xyz, m), dot(uHue[e + 2].xyz, m));
	}
	float w = uCam.y + p.y;
	float o1 = aPos.y < 0.0 ? uGesto.x : uGesto.y;
	float o2 = uGesto.z;
	float x_ndc = (p.x - uCam.x) * uPrj.x + uMed.x * w;
	float y_d3d = (w * (1.0 - uCam.w / 112.0) - (uCam.z - p.z * (1.0 - 2.0 * uGiro.z)) * uCam.y / 112.0) * (1.0 + uMed.z) + uMed.y * w;
	float z_d3d = w * uPrj.y + uPrj.z;
	gl_Position = vec4(x_ndc, -y_d3d, 2.0 * z_d3d - w, w);
	vT = vec4(aUv, clamp(aK.x + (aK.y - aK.x) * o1 + (aK.z - aK.x) * o2, 0.0, 1.0), clamp(aA.x + (aA.y - aA.x) * o1 + (aA.z - aA.x) * o2, 0.0, 1.0));
	vN = vec4(normalize(n) * 0.5 + 0.50196, aNorm.w);
	vW = p;
	vC = vec4(mix(aK.w, aA.w, o2), 0.0, 0.0, 1.0);
}
)GLSL";

static const char* const kHerdFs = R"GLSL(
#version 330 core
in vec4 vT;
in vec4 vN;
in vec3 vW;
in vec4 vC;

uniform sampler2D uTex;
uniform vec4 uPar;
uniform vec4 uOjo;
uniform vec4 uLp[8];
uniform vec4 uLc[8];
uniform vec4 uPl[9];
uniform vec4 uTone[2];
uniform vec4 uCercaLejos;
uniform int uNumLights;

out vec4 fragColor;

vec3 toLin(vec3 c) { return c * (c * (c * 0.305306011 + 0.682171111) + 0.012522878); }
vec3 toSrgb(vec3 c) { return max(1.055 * pow(max(c, vec3(1e-6)), vec3(0.416666667)) - 0.055, vec3(0.0)); }

void main() {
	vec3 a = texture(uTex, vT.xy).rgb;
	vec3 N = normalize(vN.xyz * 2.0 - 1.0039216);
	vec3 V = normalize(uOjo.xyz - vW);
	float g = vN.w;
	float te = step(0.45, g);
	vec3 K = normalize(uPl[0].xyz + vec3(1e-5));
	float nl0 = clamp((dot(N, K) + 0.35) / 1.35, 0.0, 1.0);
	float ao = mix(0.65, 1.0, vT.z) * mix(0.75, 1.0, vT.w);
	a = pow(max(a, vec3(1e-4)), vec3(max(uPl[6].y, 0.5)));
	a *= (0.48 + 0.52 * nl0) * ao;
	a = mix(a * uTone[0].rgb, uTone[1].rgb, clamp(uTone[0].w, 0.0, 1.0));

	if (uNumLights > 0) {
		vec3 dif = vec3(0.0), spe = vec3(0.0);
		float ex = 6.0 + 90.0 * g * g;
		for (int k = 0; k < 8; ++k) {
			if (k >= uNumLights) break;
			vec3 d = uLp[k].xyz - vW;
			d.y *= uOjo.w;
			float r2 = dot(d, d) + 1.0;
			vec3 L = d / sqrt(r2);
			float v = clamp(1.0 - r2 * uLp[k].w, 0.0, 1.0);
			v *= v;
			float at = v * (0.55 / (1.0 + r2 * uCercaLejos.x) + 0.95 / (1.0 + r2 * uCercaLejos.y));
			dif += uLc[k].rgb * (at * clamp((dot(N, L) + 0.12) / 1.12, 0.0, 1.0));
			spe += uLc[k].rgb * (v / (1.0 + r2 * uCercaLejos.y) * pow(clamp(dot(N, normalize(L + V)), 0.0, 1.0), ex));
		}
		vec3 al = toLin(a);
		vec3 mas = (al + 0.012) * dif * uPar.z + spe * (g * g * 0.5 * uPar.z);
		a = toSrgb(al + max(1.0 - al, 0.0) * (1.0 - exp(-mas)));
	}
	fragColor = vec4(a * uPar.x, 1.0);
}
)GLSL";

static const char* const kSpotFs = R"GLSL(
#version 330 core
in vec4 vT;
in vec4 vC;
out vec4 fragColor;
void main() {
	float d = clamp(1.0 - length(vT.xy), 0.0, 1.0);
	fragColor = vec4(0.10, 0.07, 0.06, vC.a * d * d * (3.0 - 2.0 * d));
}
)GLSL";

// --- Ken's Living Sea & Splashes (sf2hd_stage3d_mar_gpu.h exact GLSL port) ---
static const char* const kMarVs = R"GLSL(
#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec4 aNorm;
layout(location=2) in vec2 aUv0;
layout(location=3) in vec2 aUv1;
layout(location=4) in vec4 aCol;

uniform vec4 uCam;
uniform vec4 uPrj;
uniform vec4 uHora;
uniform vec4 uMed;
uniform vec4 uOla[6];
uniform vec4 uLej;

out vec4 vT;
out vec3 vW;
out vec4 vC;

vec4 pon(vec3 p) {
	float w = uCam.y + p.y;
	float x_ndc = (p.x - uCam.x) * uPrj.x + uMed.x * w;
	float y_d3d = (w * (1.0 - uCam.w / 112.0) - (uCam.z - p.z) * uCam.y / 112.0) * (1.0 + uMed.z) + uMed.y * w;
	float z_d3d = w * uPrj.y + uPrj.z;
	return vec4(x_ndc, -y_d3d, 2.0 * z_d3d - w, w);
}
float apaga(vec2 k, float y) { float a = length(k) * max(y, 0.0) / uLej.x; return inversesqrt(1.0 + a * a); }
float alza(vec2 p) {
	float z = 0.0;
	for (int k = 0; k < 6; ++k) z += uOla[k].w * sin(dot(uOla[k].xy, p) + uOla[k].z) * apaga(uOla[k].xy, p.y);
	return z;
}
void main() {
	vec3 p = aPos;
	float z = alza(p.xy);
	vT = vec4(p.z, z, 0.0, 0.0);
	p.z += z;
	gl_Position = pon(p);
	vW = p;
	vC = aCol;
}
)GLSL";

static const char* const kMarFs = R"GLSL(
#version 330 core
in vec4 vT;
in vec3 vW;
in vec4 vC;

uniform sampler2D uTex;
uniform vec4 uPar;
uniform vec4 uOjo;
uniform vec4 uRe;
uniform vec4 uLe;
uniform vec4 uLp[8];
uniform vec4 uLc[8];
uniform vec4 uCercaLejos;
uniform int uNumLights;
uniform vec4 uDi;
uniform vec4 uPa;
uniform vec4 uHo;
uniform vec4 uTi;
uniform vec4 uTr;
uniform vec4 uOp[6];

out vec4 fragColor;

vec3 toLin(vec3 c) { return c * (c * (c * 0.305306011 + 0.682171111) + 0.012522878); }
vec3 toSrgb(vec3 c) { return max(1.055 * pow(max(c, vec3(1e-6)), vec3(0.416666667)) - 0.055, vec3(0.0)); }
vec3 trozo(float u, float y, float f, vec2 sg) {
	float x = fract((u - uPa.x * f * sg.x) * uTr.x + sg.y) * 2.0;
	float k = floor(x);
	return textureLod(uTex, vec2(x, (clamp(y * (uHo.w - uPa.y * f), 0.5, 255.5) + k * 256.0) / 1024.0), 0.0).rgb;
}
void main() {
	float D = -uOjo.y, s = D / (vW.y + D), d = 4.0 * (uOjo.z - vT.x - 0.65 * vT.y) * s, T = uRe.y;
	float sx = (vW.x - uOjo.x) * s * 5.142857, cx = uOjo.x * 5.142857, ut = sx + cx * s;
	vec2 H = vec2(textureLod(uTex, vec2(ut / 1024.0 + 0.05 * T, 0.10 + 0.05 * T), 0.0).a,
	              textureLod(uTex, vec2(ut / 1700.0 - 0.04 * T, 0.33 - 0.04 * T), 0.0).a);
	if (d - uHo.x - uHo.y * dot(H, vec2(0.6, 0.4)) < 0.0) discard;
	float per = d / 268.0 + 0.2, q = log2(max(per, 1e-4));
	vec4 a = ut * vec4(1.0 / 900.0, -1.0 / 520.0, 1.0 / 1070.0, 1.0 / 1460.0) + q * vec4(2.59, 3.07, 0.10, -0.16) - T * vec4(2.0, 3.0, 0.0, 0.0);
	a = fract(a) * 2.0 - 1.0; a = 4.0 * a * (1.0 - abs(a));
	vec2 g = vec2(0.0); float h = 0.0, y0 = max(vW.y, 0.0) / uLe.x;
	for (int k = 0; k < 6; ++k) {
		float f = dot(uOp[k].xy, vW.xy) + uOp[k].z;
		float z = length(uOp[k].xy) * y0;
		float b = uOp[k].w * inversesqrt(1.0 + z * z);
		h += b * sin(f); g += b * cos(f) * uOp[k].xy;
	}
	float o = dot(a.xy, vec2(0.65, 0.35)) * clamp(d / 3.0, 0.0, 1.0);
	float z = dot(a.zw, vec2(0.25, 0.20)) + 2.0 * T;
	vec2 f = fract(vec2(z, z + 0.5)), W = 1.0 - abs(2.0 * f - 1.0);
	float ux = per * uPa.z * a.y + 768.0;
	float y = d + 12.0 * (1.0 - exp(-d / 40.0)) + uPa.z * per * o;
	float b = sqrt(max(s, 0.0)) * uHo.z, n1 = floor(b), n2 = floor(b + 0.5);
	float v = clamp((1.0 - abs(2.0 * (b - n1) - 1.0) - 0.5) * 4.0 + 0.5, 0.0, 1.0);
	float r1 = (n1 + 0.5) / uHo.z, r2 = n2 / uHo.z;
	float u1 = (sx + cx * r1 * r1) * (1.0 + uTr.w * clamp(1.0 - 3.0 * r1 * r1, 0.0, 1.0)) + ux;
	float u2 = (sx + cx * r2 * r2) * (1.0 + uTr.w * clamp(1.0 - 3.0 * r2 * r2, 0.0, 1.0)) + ux;
	vec2 A = vec2(1.0, uTr.y), B = vec2(-0.5, uTr.z);
	vec3 c1 = trozo(u1, y, f.x, A), c2 = trozo(u1, y, f.y, B), c3 = trozo(u2, y, f.x, A), c4 = trozo(u2, y, f.y, B);
	vec4 m = vec4(c1.g, c2.g, c3.g, c4.g);
	m = (m * m + 0.05) * vec4(W, W) * vec4(v, v, 1.0 - v, 1.0 - v);
	vec3 col = (c1 * m.x + c2 * m.y + c3 * m.z + c4 * m.w) / dot(m, vec4(1.0));
	col *= uDi.x + uDi.y * o + 0.035 * h;
	float br = textureLod(uTex, vec2(ut / 1024.0, fract(q * 0.25) * 0.5), 0.0).a;
	float ca = clamp(vC.a * 2.0 - 1.0, 0.0, 1.0);
	col += uDi.z * (0.25 + clamp(1.0 - 8.0 * abs(fract(br + uPa.w * T) - 0.5), 0.0, 1.0)) * clamp(col.r * 4.0 + 0.5 * o - uDi.w + ca * uTi.w * (0.35 + br), 0.0, 1.0);
	col *= uTi.rgb * vC.rgb * 2.0;
	if (uNumLights > 0) {
		vec3 N = normalize(vec3(-g + (br - 0.5) * 0.35, 1.0));
		vec3 V = normalize(uOjo.xyz - vW);
		vec3 dif = vec3(0.0), spe = vec3(0.0);
		for (int j = 0; j < 8; ++j) {
			if (j >= uNumLights) break;
			vec3 e = uLp[j].xyz - vW; e.y *= uOjo.w;
			float r2 = dot(e, e) + 1.0; vec3 L = e / sqrt(r2);
			float x = clamp(1.0 - r2 * uLp[j].w, 0.0, 1.0); x *= x;
			dif += uLc[j].rgb * (x * (0.55 / (1.0 + r2 * uCercaLejos.x) + 0.95 / (1.0 + r2 * uCercaLejos.y)) * clamp((dot(N, L) + 0.3) / 1.3, 0.0, 1.0));
			spe += uLc[j].rgb * (x / (1.0 + r2 * uCercaLejos.y) * pow(clamp(dot(N, normalize(L + V)), 0.0, 1.0), 60.0));
		}
		vec3 ll = toLin(clamp(col, 0.0, 1.0));
		col = toSrgb(ll + (1.0 - ll) * (1.0 - exp(-((ll + 0.03) * dif + spe * 0.5) * uPar.z)));
	}
	fragColor = vec4(clamp(col, 0.0, 1.0) * uPar.x, 1.0);
}
)GLSL";

static const char* const kDropVs = R"GLSL(
#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec4 aNorm;
layout(location=2) in vec2 aUv0;
layout(location=3) in vec2 aUv1;
layout(location=4) in vec4 aCol;

uniform vec4 uCam;
uniform vec4 uPrj;
uniform vec4 uHora;
uniform vec4 uMed;
uniform vec4 uOla[6];
uniform vec4 uLej;

out vec4 vT;
out vec3 vW;
out vec4 vC;

vec4 pon(vec3 p) {
	float w = uCam.y + p.y;
	float x_ndc = (p.x - uCam.x) * uPrj.x + uMed.x * w;
	float y_d3d = (w * (1.0 - uCam.w / 112.0) - (uCam.z - p.z) * uCam.y / 112.0) * (1.0 + uMed.z) + uMed.y * w;
	float z_d3d = w * uPrj.y + uPrj.z;
	return vec4(x_ndc, -y_d3d, 2.0 * z_d3d - w, w);
}
float apaga(vec2 k, float y) { float a = length(k) * max(y, 0.0) / uLej.x; return inversesqrt(1.0 + a * a); }
float alza(vec2 p) {
	float z = 0.0;
	for (int k = 0; k < 6; ++k) z += uOla[k].w * sin(dot(uOla[k].xy, p) + uOla[k].z) * apaga(uOla[k].xy, p.y);
	return z;
}
void main() {
	vec3 p = aPos;
	vec3 ojo = vec3(uCam.x, -uCam.y, uCam.z);
	float ac = aNorm.x;
	if (aNorm.y < 0.02) {
		p.z += alza(p.xy);
		vT = vec4(aUv0, aUv1.x, 2.0);
	} else {
		float e = fract(uHora.y * floor(aNorm.z * 255.0 / 16.0 + 0.5) + aNorm.x) / max(aNorm.y, 1e-4);
		float a = clamp(e, 0.0, 1.0);
		p.x += aUv1.x * (1.0 - (1.0 - a) * (1.0 - a) * (1.0 - a));
		p.z += aUv1.y * a - uLej.y * a * a;
		vT = vec4(aUv0, a, e < 1.0 ? 1.0 : 0.0);
		ac = 0.06;
	}
	gl_Position = vT.w < 0.5 ? vec4(8.0, 8.0, 0.0, 4.0) : pon(mix(p, ojo, ac));
	vW = p;
	vC = aCol;
}
)GLSL";

static const char* const kDropFs = R"GLSL(
#version 330 core
in vec4 vT;
in vec3 vW;
in vec4 vC;

uniform sampler2D uTex;
uniform vec4 uPar;
uniform vec4 uRe;
uniform vec4 uLe;

out vec4 fragColor;

void main() {
	vec4 m = texture(uTex, vT.xy);
	float a = vT.z * vT.z;
	a = clamp((m.a - a) * 3.0 + 0.5 * m.a * (1.0 - a), 0.0, 1.0) * clamp(vT.z * 12.0, 0.0, 1.0) * clamp((vW.z - uLe.y) * 0.1 + 0.15, 0.0, 1.0);
	if (vT.w > 1.5) {
		vec2 f = fract(uRe.y * 1.5 + vT.z + vec2(0.0, 0.5));
		vec2 p = vT.xy;
		p.y += 0.0035 * sin(p.x * 19.0 - uRe.y * 12.566) + 0.002 * sin(p.x * 47.0 + uRe.y * 18.85);
		vec4 e1 = texture(uTex, p + vec2(0.03 * f.x, 0.0));
		vec4 e2 = texture(uTex, p + vec2(0.37 - 0.02 * f.y, 0.0));
		f = clamp((1.0 - abs(2.0 * f - 1.0)) * 2.6 - 1.2 + texture(uTex, vec2(p.x * 0.9, p.y * 3.0 - 0.2)).a, 0.0, 1.0);
		e1.a *= f.x; e2.a *= f.y;
		m = vec4(mix(e1.rgb, e2.rgb, clamp(e2.a - e1.a + 0.5, 0.0, 1.0)), max(e1.a, e2.a));
		a = m.a;
	}
	fragColor = vec4(clamp(m.rgb * vC.rgb, 0.0, 1.0) * uPar.x, clamp(a * vC.a, 0.0, 1.0));
}
)GLSL";

// --- Procedural Sun/Rays & Round 2 Rain Overlay ---
static const char* const kOvVs = R"GLSL(
#version 330 core
layout(location=0) in vec2 aPos;
out vec2 vUv;
void main() {
	gl_Position = vec4(aPos, 0.0, 1.0);
	vUv = aPos * 0.5 + 0.5; // vUv.y = 0 at top row of our top-down FBO
}
)GLSL";

static const char* const kOvFs = R"GLSL(
#version 330 core
in vec2 vUv;
uniform int uMode; // 0 = Sun/Rays, 1 = Rain streaks
uniform vec4 uA;   // Sun: sx, sy, radius, force | Rain: time, slant, amount, flash
uniform vec4 uB;   // Sun: color.rgb, beams       | Rain: dropColor.rgb, bright
uniform vec4 uC;   // Sun: bright, time, halo, 0 | Rain: camX, 0, 0, 0
out vec4 fragColor;

float hash12(vec2 p) {
	vec3 p3 = fract(vec3(p.xyx) * 0.1031);
	p3 += dot(p3, p3.yzx + 33.33);
	return fract((p3.x + p3.y) * p3.z);
}

void main() {
	if (uMode == 0) {
		// Additive Sun Halo + Radial Rays
		vec2 d = (vUv - uA.xy) * vec2(1536.0 / 896.0, 1.0);
		float r = length(d);
		float ang = atan(d.y, d.x);
		float halo = exp(-r * 3.2) * uC.z + exp(-r * 14.0) * 0.7;
		float ray = pow(0.5 + 0.5 * sin(ang * 10.0 + uC.y * 0.35), 3.0) * exp(-r * 2.2) * uB.w;
		vec3 col = uB.rgb * (halo + ray * 0.45) * uA.w * uC.x * 0.42;
		fragColor = vec4(col, 1.0);
	} else {
		// Animated Round 2 Rain Streaks (3 depth layers)
		float T = uA.x, slant = uA.y, amt = uA.z, flash = uA.w;
		float sum = 0.0;
		for (int layer = 0; layer < 3; ++layer) {
			float sc = (layer == 0) ? 46.0 : (layer == 1) ? 72.0 : 108.0;
			float sp = (layer == 0) ? 2.6  : (layer == 1) ? 3.5  : 4.6;
			vec2 p = vec2(vUv.x + vUv.y * slant + uC.x * (0.00018 * float(layer + 1)), vUv.y);
			vec2 g = vec2(p.x * sc, p.y * (sc * 0.16) - T * sp);
			vec2 id = floor(g), f = fract(g);
			float h = hash12(id + float(layer) * 19.3);
			if (h < clamp(amt * 0.42, 0.05, 0.85)) {
				float x0 = 0.2 + 0.6 * fract(h * 43.17);
				float dx = abs(f.x - x0);
				float streak = smoothstep(0.065, 0.0, dx) * smoothstep(0.0, 0.25, f.y) * smoothstep(1.0, 0.35, f.y);
				sum += streak * (layer == 0 ? 0.55 : layer == 1 ? 0.38 : 0.24);
			}
		}
		vec3 col = uB.rgb * (sum * uB.w * 0.72 + flash * 0.18);
		fragColor = vec4(col, clamp(sum * 0.65 + flash * 0.18, 0.0, 0.85));
	}
}
)GLSL";

// ============================================================================
// Helpers: Snake (Follow), Elephants (Herd), DDS & .s3d Loaders
// ============================================================================
static float FollowRamp(float x, const float* xs, const float* ys, int n) {
	if (x <= xs[0]) return ys[0];
	for (int i = 1; i < n; ++i) if (x < xs[i]) return ys[i - 1] + (ys[i] - ys[i - 1]) * (x - xs[i - 1]) / (xs[i] - xs[i - 1]);
	return ys[n - 1];
}
static float FollowEase(float x) { x = std::clamp(x, 0.0f, 1.0f); return x * x * (3.0f - 2.0f * x); }
static FollowV FollowAt(const std::vector<FollowV>& a, float s, float whole) {
	const int n = (int)a.size();
	float x = s / whole; x = (x - floorf(x)) * n;
	int i = ((int)x) % n; if (i < 0) i += n;
	const float f = x - floorf(x);
	return a[i] * (1.0f - f) + a[(i + 1) % n] * f;
}
static float FollowRadius(const Sf2hdStage3dBody& b, float back) {
	return b.radius * FollowRamp(back / b.length, b.thick_at, b.thick, b.nthick);
}

static void FollowFree() {
	auto& o = g_s3.follow;
	if (o.vao) { g_s3.gl.DeleteVertexArrays(1, &o.vao); o.vao = 0; }
	if (o.vb)  { g_s3.gl.DeleteBuffers(1, &o.vb); o.vb = 0; }
	if (o.ib)  { g_s3.gl.DeleteBuffers(1, &o.ib); o.ib = 0; }
	o.rest.clear(); o.p.clear(); o.n.clear(); o.d.clear();
	o.light.clear(); o.first.clear(); o.dynVerts.clear();
	o.time = -1e9f;
}

static void SetupMeshAttribs40() {
	g_s3.gl.EnableVertexAttribArray(0); g_s3.gl.VertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 40, (const void*)0);
	g_s3.gl.EnableVertexAttribArray(1); g_s3.gl.VertexAttribPointer(1, GL_BGRA, GL_UNSIGNED_BYTE, GL_TRUE, 40, (const void*)12);
	g_s3.gl.EnableVertexAttribArray(2); g_s3.gl.VertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 40, (const void*)16);
	g_s3.gl.EnableVertexAttribArray(3); g_s3.gl.VertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 40, (const void*)24);
	g_s3.gl.EnableVertexAttribArray(4); g_s3.gl.VertexAttribPointer(4, GL_BGRA, GL_UNSIGNED_BYTE, GL_TRUE, 40, (const void*)32);
}

static bool FollowInit(const Sf2hdStage3d& def, const std::vector<unsigned char>& mesh, const std::vector<unsigned char>& path) {
	FollowFree();
	auto& o = g_s3.follow;
	if (!def.body.on || path.size() < 20 || mesh.size() < 32) return false;
	uint32_t hd[4]; memcpy(hd, path.data(), 16); memcpy(&o.length, &path[16], 4);
	const size_t np = hd[1], nl = hd[2], na = hd[3];
	if (hd[0] != 0x47495353u || np < 16 || np > 4096 || nl < 2 || nl > 1024 || na < 4 || na > 64 ||
	    !(o.length > def.body.length) || path.size() < 20 + np * 36 + nl * na * 12) return false;
	const float* f = (const float*)&path[20];
	for (size_t i = 0; i < np; ++i) {
		const FollowV* v = (const FollowV*)(f + i * 9);
		o.p.push_back(v[0]); o.n.push_back(v[1]); o.d.push_back(v[2]);
	}
	o.light.assign(f + np * 9, f + np * 9 + nl * na * 3);
	o.nlight = (int)nl; o.nang = (int)na;

	uint32_t mh[8]; memcpy(mh, mesh.data(), 32);
	const unsigned char* v0 = &mesh[32];
	const uint16_t* i0 = (const uint16_t*)&mesh[32 + (size_t)mh[2] * 40];
	std::vector<int> to(mh[2], -1);
	std::vector<uint16_t> idx;
	for (const auto& q : def.groups) {
		o.first.push_back((int)idx.size());
		if (q.part) {
			for (unsigned k = 0; k < q.count; ++k) {
				const unsigned v = i0[q.first + k];
				if (to[v] < 0) {
					FollowRest r; memcpy(&r, v0 + (size_t)v * 40, 40); r.part = q.part;
					to[v] = (int)o.rest.size(); o.rest.push_back(r);
				}
				idx.push_back((uint16_t)to[v]);
			}
		}
	}
	if (o.rest.empty() || idx.empty()) { FollowFree(); return false; }
	o.dynVerts.resize(o.rest.size() * 40);
	g_s3.gl.GenVertexArrays(1, &o.vao);
	g_s3.gl.GenBuffers(1, &o.vb);
	g_s3.gl.GenBuffers(1, &o.ib);
	g_s3.gl.BindVertexArray(o.vao);
	g_s3.gl.BindBuffer(GL_ARRAY_BUFFER, o.vb);
	g_s3.gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)o.dynVerts.size(), nullptr, GL_STREAM_DRAW);
	g_s3.gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, o.ib);
	g_s3.gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, (ptrdiff_t)(idx.size() * 2), idx.data(), GL_STATIC_DRAW);
	SetupMeshAttribs40();
	g_s3.gl.BindVertexArray(0);
	return true;
}

static void FollowStateCalc(const Sf2hdStage3dBody& b, float t, float whole, float* head, float* lift, float* sway, float* tongue) {
	float total = 0.0f, go = 0.0f;
	for (const auto& l : b.legs) { total += l.secs; go += l.go; }
	t = fmodf(t + b.offset, total); if (t < 0.0f) t += total;
	float s = b.start * whole; *lift = *sway = *tongue = 0.0f;
	for (const auto& l : b.legs) {
		const float step = go > 0.0f ? (l.go * whole / go) : 0.0f;
		if (t >= l.secs && &l != &b.legs.back()) { t -= l.secs; s += step; continue; }
		if (l.go > 0.0f) {
			const float a = std::min(1.6f, l.secs * 0.5f) / l.secs, v = 1.0f / (1.0f - a), u = std::min(1.0f, t / l.secs);
			auto edge = [&](float q) { q = std::min(1.0f, q / a); return v * a * q * q * q * (1.0f - q * 0.5f); };
			s += step * (u < a ? edge(u) : u > 1.0f - a ? (1.0f - edge(1.0f - u)) : v * (u - a * 0.5f));
		} else {
			const float h = FollowEase(t / 1.3f) * FollowEase((l.secs - t) / 1.3f);
			*lift = l.lift * h;
			*sway = l.sway * h * sinf((t - 0.6f) * 6.2831853f / 3.4f);
			for (float x : l.tongue) *tongue = std::max(*tongue, FollowEase((t - x) / 0.09f) * FollowEase((x + 0.46f - t) / 0.09f));
		}
		break;
	}
	*head = s;
}

static float FollowLook(const Sf2hdStage3dBody& b, float t) {
	float total = 0.0f; for (const auto& l : b.legs) total += l.secs;
	t = fmodf(t + b.offset, total); if (t < 0.0f) t += total;
	for (const auto& l : b.legs) {
		if (t < l.secs) return l.look[1] > 0.0f ? FollowEase((t - l.look[0]) / b.look_turn) * FollowEase((l.look[0] + 2.0f * b.look_turn + l.look[1] - t) / b.look_turn) : 0.0f;
		t -= l.secs;
	}
	return 0.0f;
}

static void FollowBend(const Sf2hdStage3d& def, float time) {
	auto& o = g_s3.follow;
	const auto& b = def.body;
	float head, lift, sway, tongue;
	FollowStateCalc(b, time, o.length, &head, &lift, &sway, &tongue);
	const float puff = 0.022f * sinf(time * 6.2831853f / 4.4f), flat = b.flat, step = (b.length + b.stiff) / (SFFO_KNOTS - 1);
	const int K = SFFO_KNOTS;
	static const float px[5] = { 0, 0.15f, 0.4f, 0.7f, 1 }, py[5] = { 0, 0.6f, 1, 0.5f, 0 };
	static const float ux[3] = { 0, 14, 45 }, uy[3] = { 2.6f, 1.6f, 0 };
	for (int i = 0; i < K; ++i) {
		auto& k = o.k[i]; const float x = -b.length + i * step, back = std::max(0.0f, -x);
		k.p = FollowAt(o.p, head + x, o.length);
		k.n = FollowUnit(FollowAt(o.n, head + x, o.length));
		k.d = FollowAt(o.d, head + x, o.length);
		k.k = 1.0f + puff * FollowRamp(-x / b.length, px, py, 5);
		k.r = FollowRadius(b, back) * k.k;
	}
	auto along = [&](auto get, int i) { return FollowUnit(get(o.k[std::min(K - 1, i + 1)]) - get(o.k[std::max(0, i - 1)])); };
	for (int i = 0; i < K; ++i) o.k[i].b = FollowCross(along([](const FollowKnot& q) { return q.p; }, i), o.k[i].n);
	for (int i = 0; i < K; ++i) {
		auto& k = o.k[i]; const float x = -b.length + i * step;
		const float up = FollowRamp(-x, ux, uy, 3), u = std::max(0.0f, 1.0f + x / b.neck);
		const float g = u * u * (1.6f - 0.6f * std::min(u, 1.4f));
		const float rise = FollowEase((x + b.neck) / (b.neck * 0.72f)) * (1.0f - 0.55f * FollowEase((x + b.neck * 0.30f) / (b.neck * 0.45f)));
		k.p = k.p + k.b * (b.wave[0] * sinf(6.2831853f * (x / b.wave[1] + fmodf(time / b.wave[2], 1.0f))) * FollowEase((-x - 10.0f) / 80.0f) * (1.0f - 0.5f * FollowEase((-x / b.length - 0.7f) / 0.3f)));
		k.c = k.p + k.n * (k.r * flat * 0.90f + up + lift * g) + k.b * (sway * g);
		k.c.z += lift * b.arch * rise;
	}
	for (int i = 0; i < K; ++i) {
		auto& k = o.k[i];
		k.t = along([](const FollowKnot& q) { return q.c; }, i);
		k.d = FollowUnit(k.d - k.t * FollowDot(k.d, k.t));
		k.s = FollowCross(k.t, k.d);
	}
	unsigned char* w = o.dynVerts.data();
	const float whole = o.length;
	const int L = o.nlight, A = o.nang;
	FollowV wet = FollowUnit({ b.wet[0], b.wet[1], b.wet[2] });
	for (const auto& r : o.rest) {
		float x = r.p[0], y = r.p[1], z = r.p[2];
		if (r.part == 2) {
			x -= 11.0f * (1.0f - tongue);
			const float d = std::max(0.0f, x - b.head);
			z -= FollowLook(b, time) * 0.045f * d * d;
			if (tongue > 0.5f) z += sinf(time * 21.0f) * 0.10f * d;
		}
		const float xx = std::min(x, b.stiff);
		const float u = std::clamp((xx + b.length) / step, 0.0f, float(K) - 1.001f);
		const int i = (int)u; const float f = u - i;
		const auto &ka = o.k[i], &kc = o.k[i + 1];
		auto mixV = [&](const FollowV& p, const FollowV& q) { return p * (1.0f - f) + q * f; };
		const FollowV n = FollowUnit(mixV(ka.n, kc.n));
		FollowV pos, nn;
		float col[3] = { 1, 1, 1 }, shine[2] = { r.uv[2], r.uv[3] }, seen = 1.0f;
		if (r.part == 3) {
			const FollowV bb = mixV(ka.b, kc.b);
			pos = mixV(ka.p, kc.p) + bb * ((y * b.shade[0] - bb.z * b.shade[1]) * FollowRadius(b, std::max(0.0f, -xx))) + n * (1.2f + 0.8f * (1.0f - fabsf(y)));
			memcpy(w, &pos, 12); memcpy(w + 12, r.n, 4);
		} else {
			const FollowV t = FollowUnit(mixV(ka.t, kc.t)), d = FollowUnit(mixV(ka.d, kc.d)), s = FollowUnit(mixV(ka.s, kc.s));
			FollowV q = (d * z + s * y) * (ka.k * (1.0f - f) + kc.k * f);
			const float fl = x <= 0.0f ? flat : x >= 8.0f ? 1.0f : (flat + (1.0f - flat) * x / 8.0f);
			q = q - n * (FollowDot(q, n) * (1.0f - fl));
			pos = mixV(ka.c, kc.c) + t * (x - xx) + q;
			nn = FollowUnit(t * (r.n[2] / 127.5f - 1.0f) + s * (r.n[1] / 127.5f - 1.0f) + d * (r.n[0] / 127.5f - 1.0f));
			const FollowV bb = mixV(ka.b, kc.b);
			float la = atan2f(FollowDot(nn, bb), FollowDot(nn, n)) / 6.2831853f, lp = (head + xx) / whole;
			la = (la - floorf(la)) * A; lp = (lp - floorf(lp)) * L;
			const int j = ((int)la) % A, m = ((int)lp) % L;
			const float fa = la - floorf(la), fp = lp - floorf(lp);
			const float *q0 = &o.light[((size_t)m * A + j) * 3], *q1 = &o.light[((size_t)m * A + (j + 1) % A) * 3];
			const float *q2 = &o.light[((size_t)((m + 1) % L) * A + j) * 3], *q3 = &o.light[((size_t)((m + 1) % L) * A + (j + 1) % A) * 3];
			float light = 0.0f;
			for (int e = 0; e < 3; ++e) {
				const float v = (q0[e] * (1.0f - fa) + q1[e] * fa) * (1.0f - fp) + (q2[e] * (1.0f - fa) + q3[e] * fa) * fp;
				light = std::max(light, v);
				col[e] = std::clamp(v * (0.86f + 0.14f * nn.z), 0.0f, 1.0f);
			}
			seen = std::clamp((std::max(col[0], std::max(col[1], col[2])) - 0.15f) / 0.6f, 0.0f, 1.0f);
			if (b.shiny) {
				FollowV h = wet - t * FollowDot(t, wet);
				const float l = sqrtf(FollowDot(h, h)), w3 = l * l * FollowEase((light - 0.36f) / 0.42f) * (r.c[3] / 255.0f);
				h = h * (1.0f / std::max(1e-6f, l));
				FollowV side = FollowCross(t, h); if (side.y < 0.0f) side = side * -1.0f;
				shine[0] = FollowDot(nn, side) * w3; shine[1] = FollowDot(nn, h) * w3;
			}
			const unsigned char en[4] = {
				(unsigned char)((nn.z + 1.0f) * 127.5f + 0.5f),
				(unsigned char)((nn.y + 1.0f) * 127.5f + 0.5f),
				(unsigned char)((nn.x + 1.0f) * 127.5f + 0.5f),
				r.n[3]
			};
			memcpy(w, &pos, 12); memcpy(w + 12, en, 4);
		}
		memcpy(w + 16, r.uv, 8); memcpy(w + 24, shine, 8);
		const unsigned char ec[4] = {
			(unsigned char)(col[2] * 255.0f + 0.5f),
			(unsigned char)(col[1] * 255.0f + 0.5f),
			(unsigned char)(col[0] * 255.0f + 0.5f),
			(unsigned char)(r.c[3] * seen + 0.5f)
		};
		memcpy(w + 32, ec, 4); memset(w + 36, 0, 4);
		w += 40;
	}
	g_s3.gl.BindBuffer(GL_ARRAY_BUFFER, o.vb);
	g_s3.gl.BufferSubData(GL_ARRAY_BUFFER, 0, (ptrdiff_t)o.dynVerts.size(), o.dynVerts.data());
	o.time = time;
}

static void HerdFree() {
	auto& h = g_s3.herd;
	if (h.vao)     { g_s3.gl.DeleteVertexArrays(1, &h.vao); h.vao = 0; }
	if (h.vb)      { g_s3.gl.DeleteBuffers(1, &h.vb); h.vb = 0; }
	if (h.ib)      { g_s3.gl.DeleteBuffers(1, &h.ib); h.ib = 0; }
	if (h.spotVao) { g_s3.gl.DeleteVertexArrays(1, &h.spotVao); h.spotVao = 0; }
	if (h.spotVb)  { g_s3.gl.DeleteBuffers(1, &h.spotVb); h.spotVb = 0; }
	if (h.data) { Sf2hdStage3dHerdUse(nullptr); h.data.reset(); }
}

static bool HerdInit(const std::shared_ptr<sf2hd::manada>& m) {
	HerdFree();
	if (!m || m->verts.empty() || m->idx.empty()) return true;
	auto& h = g_s3.herd;
	g_s3.gl.GenVertexArrays(1, &h.vao);
	g_s3.gl.GenBuffers(1, &h.vb);
	g_s3.gl.GenBuffers(1, &h.ib);
	g_s3.gl.BindVertexArray(h.vao);
	g_s3.gl.BindBuffer(GL_ARRAY_BUFFER, h.vb);
	g_s3.gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)m->verts.size(), m->verts.data(), GL_STATIC_DRAW);
	g_s3.gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, h.ib);
	g_s3.gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, (ptrdiff_t)(m->idx.size() * 2), m->idx.data(), GL_STATIC_DRAW);
	g_s3.gl.EnableVertexAttribArray(0); g_s3.gl.VertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 40, (const void*)0);
	g_s3.gl.EnableVertexAttribArray(1); g_s3.gl.VertexAttribPointer(1, GL_BGRA, GL_UNSIGNED_BYTE, GL_TRUE, 40, (const void*)12);
	g_s3.gl.EnableVertexAttribArray(2); g_s3.gl.VertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 40, (const void*)16);
	g_s3.gl.EnableVertexAttribArray(3); g_s3.gl.VertexAttribPointer(3, GL_BGRA, GL_UNSIGNED_BYTE, GL_TRUE, 40, (const void*)24);
	g_s3.gl.EnableVertexAttribArray(4); g_s3.gl.VertexAttribPointer(4, GL_BGRA, GL_UNSIGNED_BYTE, GL_TRUE, 40, (const void*)28);
	g_s3.gl.EnableVertexAttribArray(5); g_s3.gl.VertexAttribPointer(5, GL_BGRA, GL_UNSIGNED_BYTE, GL_TRUE, 40, (const void*)32);
	g_s3.gl.EnableVertexAttribArray(6); g_s3.gl.VertexAttribPointer(6, GL_BGRA, GL_UNSIGNED_BYTE, GL_TRUE, 40, (const void*)36);

	g_s3.gl.GenVertexArrays(1, &h.spotVao);
	g_s3.gl.GenBuffers(1, &h.spotVb);
	g_s3.gl.BindVertexArray(h.spotVao);
	g_s3.gl.BindBuffer(GL_ARRAY_BUFFER, h.spotVb);
	g_s3.gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(64 * 6 * 40), nullptr, GL_STREAM_DRAW);
	SetupMeshAttribs40();
	g_s3.gl.BindVertexArray(0);

	h.data = m;
	Sf2hdStage3dHerdUse(m);
	return true;
}

static void JoinLoaderThread() {
	if (g_s3.loaderThr.joinable()) g_s3.loaderThr.join();
}

static void FreeStageGpu() {
	JoinLoaderThread();
	FollowFree();
	HerdFree();
	if (!g_s3.tex.empty()) {
		g_s3.gl.DeleteTextures((GLsizei)g_s3.tex.size(), g_s3.tex.data());
		g_s3.tex.clear();
	}
	if (g_s3.vao) { g_s3.gl.DeleteVertexArrays(1, &g_s3.vao); g_s3.vao = 0; }
	if (g_s3.vb)  { g_s3.gl.DeleteBuffers(1, &g_s3.vb); g_s3.vb = 0; }
	if (g_s3.ib)  { g_s3.gl.DeleteBuffers(1, &g_s3.ib); g_s3.ib = 0; }
	g_s3.nvert = 0; g_s3.nindex = 0;
	g_s3.hasFrontPainted = false;
	g_s3.load.reset();
	g_s3.def = nullptr;
	g_s3.state = 0;
	g_s3.step = 0;
}

static void FailStage(const std::string& why) {
	printf("[STAGE3D] Fallback to 2D (stage=%d): %s\n", g_s3.stage, why.c_str());
	fflush(stdout);
	Sf2hdStage3dState(g_s3.stage, -1, why.c_str());
	FreeStageGpu();
	g_s3.state = 4;
}

static GLuint UploadDdsTex(const std::vector<unsigned char>& f, std::string& why) {
	auto u32 = [&f](size_t at) -> uint32_t { uint32_t v = 0; memcpy(&v, &f[at], 4); return v; };
	if (f.size() < 128 || u32(0) != 0x20534444u || u32(4) != 124u) { why = "not a DDS"; return 0; }
	const uint32_t h = u32(12), w = u32(16);
	uint32_t levels = std::max(1u, u32(28));
	const uint32_t pfFlags = u32(80), four = u32(84), bits = u32(88);
	GLenum compFmt = 0; uint32_t block = 0; bool isBgra = false;
	if (pfFlags & 4u) {
		if (four == 0x31545844u) { compFmt = GL_COMPRESSED_RGBA_S3TC_DXT1_EXT; block = 8; }
		else if (four == 0x35545844u) { compFmt = GL_COMPRESSED_RGBA_S3TC_DXT5_EXT; block = 16; }
	} else if (bits == 32 && u32(92) == 0x00ff0000u) {
		isBgra = true;
	}
	if ((!compFmt && !isBgra) || !w || !h || w > 2048 || h > 2048 || (w & (w - 1)) || (h & (h - 1))) {
		why = "unsupported DDS format/size"; return 0;
	}
	GLuint t = 0;
	g_s3.gl.GenTextures(1, &t);
	g_s3.gl.ActiveTexture(GL_TEXTURE0);
	g_s3.gl.BindTexture(GL_TEXTURE_2D, t);
	g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, levels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
	size_t at = 128; uint32_t uploaded = 0;
	for (uint32_t l = 0; l < levels; ++l) {
		const uint32_t lw = std::max(1u, w >> l), lh = std::max(1u, h >> l);
		const size_t bytes = block ? ((size_t)std::max(1u, (lw + 3) / 4) * std::max(1u, (lh + 3) / 4) * block) : ((size_t)lw * lh * 4u);
		if (at + bytes > f.size()) break;
		if (compFmt) g_s3.gl.CompressedTexImage2D(GL_TEXTURE_2D, (GLint)l, compFmt, (GLsizei)lw, (GLsizei)lh, 0, (GLsizei)bytes, &f[at]);
		else         g_s3.gl.TexImage2D(GL_TEXTURE_2D, (GLint)l, GL_RGBA8, (GLsizei)lw, (GLsizei)lh, 0, GL_BGRA, GL_UNSIGNED_BYTE, &f[at]);
		at += bytes; ++uploaded;
	}
	g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, (GLint)(uploaded > 0 ? uploaded - 1 : 0));
	g_s3.gl.BindTexture(GL_TEXTURE_2D, 0);
	if (uploaded == 0) { g_s3.gl.DeleteTextures(1, &t); why = "truncated DDS"; return 0; }
	return t;
}

static bool UploadMesh(const Sf2hdStage3d& def, const std::vector<unsigned char>& f, std::string& why) {
	if (f.size() < 32) { why = "mesh too small"; return false; }
	uint32_t hd[8]; memcpy(hd, f.data(), 32);
	const size_t nv = hd[2], ni = hd[3];
	if (hd[0] != 0x44334653u || hd[1] != 1u || hd[4] != 40u || !nv || nv > 65535 || !ni || f.size() < 32 + nv * 40 + ni * 2) {
		why = "invalid .s3d header"; return false;
	}
	const uint16_t* idx = (const uint16_t*)&f[32 + nv * 40];
	for (size_t i = 0; i < ni; ++i) if (idx[i] >= nv) { why = "index out of bounds"; return false; }
	for (const auto& q : def.groups) if ((size_t)q.first + q.count > ni) { why = "group out of bounds"; return false; }

	g_s3.gl.GenVertexArrays(1, &g_s3.vao);
	g_s3.gl.GenBuffers(1, &g_s3.vb);
	g_s3.gl.GenBuffers(1, &g_s3.ib);
	g_s3.gl.BindVertexArray(g_s3.vao);
	g_s3.gl.BindBuffer(GL_ARRAY_BUFFER, g_s3.vb);
	g_s3.gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(nv * 40), &f[32], GL_STATIC_DRAW);
	g_s3.gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_s3.ib);
	g_s3.gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, (ptrdiff_t)(ni * 2), idx, GL_STATIC_DRAW);
	SetupMeshAttribs40();
	g_s3.gl.BindVertexArray(0);
	g_s3.gl.BindBuffer(GL_ARRAY_BUFFER, 0);
	g_s3.gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	g_s3.nvert = (int)nv; g_s3.nindex = (int)ni;
	return true;
}

static GLuint LinkProgram(const char* vsSrc, const char* fsSrc, const char* tag) {
	auto comp = [&](GLenum type, const char* src) -> GLuint {
		GLuint sh = g_s3.gl.CreateShader(type);
		g_s3.gl.ShaderSource(sh, 1, &src, nullptr);
		g_s3.gl.CompileShader(sh);
		GLint ok = 0; g_s3.gl.GetShaderiv(sh, GL_COMPILE_STATUS, &ok);
		if (!ok) {
			char log[512]; g_s3.gl.GetShaderInfoLog(sh, sizeof(log), nullptr, log);
			printf("[STAGE3D] %s shader err: %s\n", tag, log);
			g_s3.gl.DeleteShader(sh); return 0;
		}
		return sh;
	};
	GLuint vs = comp(GL_VERTEX_SHADER, vsSrc);
	GLuint fs = comp(GL_FRAGMENT_SHADER, fsSrc);
	if (!vs || !fs) { if (vs) g_s3.gl.DeleteShader(vs); if (fs) g_s3.gl.DeleteShader(fs); return 0; }
	GLuint p = g_s3.gl.CreateProgram();
	g_s3.gl.AttachShader(p, vs); g_s3.gl.AttachShader(p, fs); g_s3.gl.LinkProgram(p);
	g_s3.gl.DeleteShader(vs); g_s3.gl.DeleteShader(fs);
	GLint ok = 0; g_s3.gl.GetProgramiv(p, GL_LINK_STATUS, &ok);
	if (!ok) {
		char log[512]; g_s3.gl.GetProgramInfoLog(p, sizeof(log), nullptr, log);
		printf("[STAGE3D] %s link err: %s\n", tag, log);
		g_s3.gl.DeleteProgram(p); return 0;
	}
	return p;
}

static int GatherLights(const Sf2hdStage3d& d, const sf2hd::stage3d_frame& f, float cx, bool mir,
                        float lp[S3D_MAX_LIGHTS][4], float lc[S3D_MAX_LIGHTS][4]) {
	if (mir) return 0;
	float li[16] = {}, lx[16] = {}, lz[16] = {}, lr[16][3] = {}, la[16] = {};
	int n = 0;
	for (int k = 0; k < f.nlights; ++k) {
		const auto& l = f.lights[k]; if (l.i <= 0.0f) continue;
		const float x = cx + (l.x * 0.25f - 192.0f) * (7.0f / 9.0f);
		const float z = d.HC - (l.y * 0.25f - d.H - f.dy);
		int q = 0; while (q < n && (fabsf(lx[q] - x) > 26.0f || fabsf(lz[q] - z) > 26.0f)) ++q;
		if (q == n) { if (n == 16) continue; ++n; lx[q] = x; lz[q] = z; }
		la[q] = std::max(la[q], l.reach > 0.0f ? l.reach : 1.0f);
		const float t = li[q] + l.i, s = l.i / t;
		lx[q] += (x - lx[q]) * s; lz[q] += (z - lz[q]) * s;
		for (int c = 0; c < 3; ++c) lr[q][c] += ((&l.r)[c] - lr[q][c]) * s;
		li[q] = t;
	}
	while (n > S3D_MAX_LIGHTS) {
		int w = 0; for (int q = 1; q < n; ++q) if (li[q] < li[w]) w = q;
		--n; li[w] = li[n]; lx[w] = lx[n]; lz[w] = lz[n]; la[w] = la[n];
		for (int c = 0; c < 3; ++c) lr[w][c] = lr[n][c];
	}
	if (d.peak > 0.0f) for (int q = 0; q < n; ++q) li[q] = d.peak * (1.0f - expf(-li[q] / d.peak));
	const float R = 200.0f * d.reach;
	for (int q = 0; q < n; ++q) {
		lp[q][0] = lx[q]; lp[q][1] = 0.0f; lp[q][2] = lz[q];
		lp[q][3] = 1.0f / (R * R * la[q] * la[q]);
		for (int c = 0; c < 3; ++c) lc[q][c] = li[q] * (lr[q][c] * 0.85f + 0.15f);
		lc[q][3] = 0.0f;
	}
	return n;
}

static bool CarAny(const Sf2hdStage3dGroup& q) {
	auto o = Sf2hdStage3dCarNow();
	for (int k = 0; o && k < o->n; ++k) if (o->bits[k].mesh == q.piece && o->bits[k].front == q.front) return true;
	return false;
}

static bool EnAny(const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f) {
	if (q.at.fixed) return true;
	for (int k = 0; k < f.spots.n; ++k) if (f.spots.at[k].kinds & q.at.kinds) return true;
	return false;
}

static bool PlaceGroup(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f) {
	if ((q.nots & f.conds) || (q.piece >= 0 && !CarAny(q))) return false;
	if ((q.round && q.round != (f.second ? 2 : 1)) ||
	    (!q.show.empty() && !q.show[(size_t)(std::max(0.0f, f.time) / q.show_step) % q.show.size()])) return false;

	float c[20] = {};
	if (!Sf2hdStage3dMatrix(q.path, f.time, c)) return false;
	if (q.stuck > 0 && q.stuck <= 4) {
		const int k = q.stuck - 1;
		if (!((f.slid >> k) & 1)) return false;
		c[3] += f.slide[k][0] * (7.0f / 9.0f); c[11] -= f.slide[k][1];
	}
	if (q.faced) {
		const float X = q.face[0], Y = q.face[1];
		const float t = (X - (f.cam - g_s3.def->center + f.look) * (7.0f / 9.0f)) / (g_s3.def->D + Y);
		const float k = sqrtf(1.0f + t * t);
		for (int i = 0; i < 4; ++i) {
			const float x = c[i] - (i == 3 ? X : 0.0f), y = c[4 + i] - (i == 3 ? Y : 0.0f);
			c[i] = x * k + (i == 3 ? X : 0.0f); c[4 + i] = (x * t + y) / k + (i == 3 ? Y : 0.0f);
		}
	}
	if (q.lean > 0.0f && Sf2hdStage3dCarNow()) {
		Sf2hdStage3dCarLean(g_s3.def->car, *Sf2hdStage3dCarNow(), q.lean, c);
	}
	if (q.sign >= 0) {
		const auto& sg = Sf2hdStage3dSignsNow();
		const float t = sg.hit[q.sign] < 0.0f ? -1.0f : (f.time - sg.hit[q.sign] - q.sign_wait);
		if ((q.sign_part == 0) != (t < 0.0f) || (q.sign_part == 2 && q.fly[10] > 0.0f && t >= q.fly[10])) return false;
		if (q.sign_part >= 2) Sf2hdStage3dFly(q.fly, t, sg.dir[q.sign], c);
		if (q.sign_part == 3) {
			float p[3];
			for (int i = 0; i < 3; ++i) p[i] = c[i * 4] * q.fly[0] + c[i * 4 + 1] * q.fly[1] + c[i * 4 + 2] * q.fly[2] + c[i * 4 + 3];
			const float h = p[2] - q.fly[9], k = 1.0f / (1.0f + (h > 0.0f ? h : 0.0f) / 60.0f), dir = sg.dir[q.sign] * k;
			memset(c, 0, 12 * sizeof(float));
			c[0] = dir; c[3] = p[0] - dir * q.fly[0]; c[5] = k; c[7] = p[1] - k * q.fly[1]; c[10] = 1.0f;
		}
	}
	const float* sun = d.sun.pos;
	float dir[3] = {}, l2 = 0.0f;
	for (int i = 0; i < 3; ++i) { dir[i] = sun[i] - c[i * 4 + 3]; l2 += dir[i] * dir[i]; }
	const float invL = l2 > 0.0f ? (1.0f / sqrtf(l2)) : 0.0f;
	for (int i = 0; i < 4; ++i) {
		c[12 + i] = (i < 3) ? (dir[i] * invL) : 0.0f;
		c[16 + i] = (i < 3) ? q.day[i] : 0.0f;
	}
	g_s3.gl.Uniform4fv(g_s3.uSitio, 3, &c[0]);
	g_s3.gl.Uniform4fv(g_s3.uDia, 2, &c[12]);
	return true;
}

static void DrawCarGroup(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f, float cx0, float cx) {
	auto o = Sf2hdStage3dCarNow();
	for (int k = 0; o && k < o->n; ++k) {
		const auto& p = o->bits[k];
		if (p.mesh != q.piece || p.front != q.front) continue;
		if (p.parts) {
			float m[12] = { p.r[0], 0, 0, p.col, 0, p.r[4], 0, p.row, 0, 0, p.r[8], p.y };
			if (q.lean > 0.0f) Sf2hdStage3dCarLean(g_s3.def->car, *o, q.lean, m);
			const int one = (int)q.count / p.parts;
			const int some = one / std::max(1, p.ages) * p.upto;
			g_s3.gl.Uniform4fv(g_s3.uSitio, 3, m);
			if (some >= 3) g_s3.gl.DrawElements(GL_TRIANGLES, some, GL_UNSIGNED_SHORT, (const void*)(uintptr_t)((q.first + one * p.part) * sizeof(uint16_t)));
			continue;
		}
		const float s = d.D / (d.D + p.y);
		const float X = cx0 + (p.col - 192.0f) * (7.0f / 9.0f) / s + (cx - cx0) * (1.0f - 1.0f / s);
		const float Z = d.HC - (p.row - d.H - f.dy) / s;
		const float m[12] = { p.r[0], p.r[1], p.r[2], X, p.r[3], p.r[4], p.r[5], p.y, p.r[6], p.r[7], p.r[8], Z };
		g_s3.gl.Uniform4fv(g_s3.uSitio, 3, m);
		g_s3.gl.DrawElements(GL_TRIANGLES, (GLsizei)q.count, GL_UNSIGNED_SHORT, (const void*)(uintptr_t)(q.first * sizeof(uint16_t)));
	}
}

static void DrawEnGroup(const Sf2hdStage3d& d, const Sf2hdStage3dGroup& q, const sf2hd::stage3d_frame& f,
                        float cx0, float cx, const float med[4]) {
	const auto& a = q.at;
	const float s = d.D / (d.D + a.y);
	bool faded = false;
	const int total = a.fixed ? 1 : f.spots.n;
	for (int k = 0; k < total; ++k) {
		sf2hd::stage3d_spot p = {};
		if (a.fixed) { p.x = a.col; p.foot = a.row + f.dy; }
		else { p = f.spots.at[k]; if (!(p.kinds & a.kinds) || p.x < a.from || p.x >= a.to) continue; }
		const float X = cx0 + (p.x - 192.0f) * (7.0f / 9.0f) / s + (cx - cx0) * (1.0f - 1.0f / s);
		const float Z = d.HC - (p.foot - a.up - d.H - f.dy) / s;
		const float turn = a.wheel > 0.0f ? ((cx0 + (p.x - 192.0f) * (7.0f / 9.0f) / s) / a.wheel + a.step * 0.0174533f) : 0.0f;
		const float c = cosf(turn), n = sinf(turn);
		const float h = (a.floor && Z > 0.0f) ? (1.0f / (1.0f + (Z / a.half) * (Z / a.half))) : 1.0f;
		const float m = (a.mirror && p.flip) ? -1.0f : 1.0f;
		const float w = 0.55f + 0.45f * h;
		float r[12] = { c, 0, n, 0, 0, 1, 0, 0, -n, 0, c, a.floor ? 0.0f : Z };
		if (a.wheel > 0.0f) { r[3] -= n * a.wheel; r[11] += a.wheel - c * a.wheel; }
		if (a.mirror == 1 && a.wheel <= 0.0f) { r[0] *= m; r[2] *= m; r[3] *= m; }
		if (a.turn != 0.0f) {
			const float v = a.turn * m * 0.0174533f, cv = cosf(v), sv = sinf(v);
			for (int j = 0; j < 4; ++j) {
				const float x = r[j], y = r[4 + j];
				r[j] = cv * x - sv * y; r[4 + j] = sv * x + cv * y;
			}
		}
		r[3] += X; r[7] += a.y;
		if (a.floor) { r[0] *= w; r[5] *= w; }
		if (!a.floor) {
			const float e = 1.0f / (1.0f + a.before + a.layer * p.front);
			const float eye[3] = { cx, -d.D, d.HC };
			for (int i = 0; i < 3; ++i) {
				for (int j = 0; j < 4; ++j) r[i * 4 + j] *= e;
				r[i * 4 + 3] += eye[i] * (1.0f - e);
			}
		}
		if (a.floor) {
			const float v[4] = { med[0], med[1], med[2], 1.0f - h };
			g_s3.gl.Uniform4fv(g_s3.uMed, 1, v);
			faded = true;
		}
		g_s3.gl.Uniform4fv(g_s3.uSitio, 3, r);
		g_s3.gl.DrawElements(GL_TRIANGLES, (GLsizei)q.count, GL_UNSIGNED_SHORT, (const void*)(uintptr_t)(q.first * sizeof(uint16_t)));
	}
	if (faded) g_s3.gl.Uniform4fv(g_s3.uMed, 1, med);
}

static bool DrawPass(const Sf2hdStage3d& d, const sf2hd::stage3d_frame& f,
                     GLuint targetFbo, int vpW, int vpH, bool mir, bool front, bool hasMirror) {
	g_s3.gl.BindFramebuffer(GL_FRAMEBUFFER, targetFbo);
	g_s3.gl.Viewport(0, 0, vpW, vpH);
	g_s3.gl.Disable(GL_SCISSOR_TEST);
	g_s3.gl.Disable(GL_STENCIL_TEST);
	g_s3.gl.Disable(GL_CULL_FACE);
	g_s3.gl.Enable(GL_DEPTH_TEST);
	g_s3.gl.DepthFunc(GL_LEQUAL);
	g_s3.gl.DepthMask(GL_TRUE);
	g_s3.gl.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

	const float bright = float(15 + 2 * f.level) / 45.0f;
	if (front) {
		g_s3.gl.ClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	} else if (mir) {
		g_s3.gl.ClearColor(std::clamp(d.sky[0] * bright, 0.0f, 1.0f),
		                   std::clamp(d.sky[1] * bright, 0.0f, 1.0f),
		                   std::clamp(d.sky[2] * bright, 0.0f, 1.0f),
		                   d.polish ? 0.0f : 1.0f);
	} else {
		g_s3.gl.ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	}
	g_s3.gl.ClearDepth(1.0);
	g_s3.gl.Clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	if (mir && d.polish) g_s3.gl.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);

	const float cx0 = (f.cam - d.center) * (7.0f / 9.0f);
	const float look = f.look * (7.0f / 9.0f);
	const float cx = cx0 + look;
	const float zn = 100.0f, zf = d.zfar, a = zf / (zf - zn);

	const float cam[4] = { cx, d.D, d.HC, d.H + f.dy };
	const float prj[4] = { d.D * (9.0f / 7.0f) / 192.0f, a, -zn * a, 0.0f };
	const float med[4] = { look * (9.0f / 7.0f) / 192.0f, 0.0f, 0.0f, 0.0f };
	const float kSpread = 1.0f / (d.spread * d.spread);
	const float cercaLejos[4] = { 0.0048f * kSpread, 0.00034f * kSpread, 0.0f, 0.0f };

	float lp[S3D_MAX_LIGHTS][4] = {}, lc[S3D_MAX_LIGHTS][4] = {};
	const int nLights = GatherLights(d, f, cx0, mir, lp, lc);
	const float eye[4] = { cx, -d.D, d.HC, d.depth };

	// Round 2 rain check + lightning flash
	const bool rain = d.rain.on && f.lit && !mir && !front;
	float flashAmt = 0.0f;
	if (rain && d.rain.flash > 0.0f) {
		const int rn = f.time > 0.0f ? int(f.time / 14.0f) : 0;
		const float dt = f.time - Sf2hdRainFlashAt(rn);
		if (dt >= 0.0f && dt < 0.35f) {
			flashAmt = d.rain.flash * (expf(-dt * 14.0f) + 0.55f * expf(-fabsf(dt - 0.14f) * 28.0f));
		}
	}

	auto bindMainProg = [&]() {
		g_s3.gl.UseProgram(g_s3.prog);
		g_s3.gl.Uniform1i(g_s3.uTex, 0);
		g_s3.gl.Uniform1i(g_s3.uMapa, 1);
		g_s3.gl.Uniform1i(g_s3.uRel, 2);
		g_s3.gl.Uniform1i(g_s3.uEspejo, 3);
		g_s3.gl.Uniform4fv(g_s3.uCam, 1, cam);
		g_s3.gl.Uniform4fv(g_s3.uPrj, 1, prj);
		g_s3.gl.Uniform4fv(g_s3.uMed, 1, med);
		g_s3.gl.Uniform4fv(g_s3.uCercaLejos, 1, cercaLejos);
		g_s3.gl.Uniform4fv(g_s3.uOjo, 1, eye);
		if (nLights > 0) {
			g_s3.gl.Uniform4fv(g_s3.uLp, nLights, &lp[0][0]);
			g_s3.gl.Uniform4fv(g_s3.uLc, nLights, &lc[0][0]);
		}
		g_s3.gl.Uniform1i(g_s3.uHasTone, d.toned ? 1 : 0);
		g_s3.gl.BindVertexArray(g_s3.vao);
	};
	bindMainProg();

	int curMode = -1;
	bool drewAny = false;

	for (size_t gi = 0; gi < d.groups.size(); ++gi) {
		const auto& q = d.groups[gi];
		if (q.front != front) continue;
		if (q.conds && !(q.conds & f.conds)) continue;
		if (mir && (q.water || q.sea || q.dull)) continue;
		if (q.at.kinds && !EnAny(q, f)) continue;
		if (q.count == 0 && q.herd.empty() && !q.herd_spots) continue;
		if (!PlaceGroup(d, q, f)) continue;

		if (q.mode != curMode) {
			curMode = q.mode;
			g_s3.gl.DepthMask(curMode == 0 ? GL_TRUE : GL_FALSE);
			if (curMode >= 2) {
				g_s3.gl.Enable(GL_BLEND);
				if (curMode == 3) g_s3.gl.BlendFuncSeparate(GL_DST_COLOR, GL_ONE, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
				else              g_s3.gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
			} else {
				g_s3.gl.Disable(GL_BLEND);
			}
		}

		const int lights = (curMode == 1 || q.powers <= 0.0f) ? 0 : nLights;
		const float du = (q.counter >= 0 && q.counter < 8) ? (f.counter[q.counter] * q.spin) : 0.0f;
		const float spin[4] = { q.spin_v ? 0.0f : du, q.spin_v ? du : 0.0f, mir ? 1.0f : 0.0f, mir && q.mrow > 0.0f ? (2.0f * (q.mrow - d.H) / d.D) : 0.0f };
		const float par[4] = { bright, q.map_max, d.force * q.powers, q.clear > 0.0f ? -q.clear : d.sheet };

		// --- Dhalsim's Boned Elephants (manada / manada_sombra) ---
		if (!q.herd.empty() || q.herd_spots) {
			const auto* now = Sf2hdStage3dHerdNow();
			if (g_s3.herd.data && now) {
				if (q.herd_spots && g_s3.progSpot) {
					static unsigned char sv[64 * 6][40];
					int nv = 0;
					for (int k = 0; k < now->nspots; ++k) {
						const float* sp = now->spots[k];
						if (sp[3] < 0.01f) continue;
						static const int ci[6] = { 0, 1, 2, 2, 1, 3 };
						for (int c : ci) {
							const float u = (c & 1) ? 1.0f : -1.0f, tv = (c & 2) ? 1.0f : -1.0f;
							const float pos[3] = { sp[0] + u * sp[2], sp[1] + tv * sp[2], 0.3f };
							const float uv[2] = { u, tv };
							unsigned char* dst = sv[nv++];
							memset(dst, 0, 40);
							memcpy(dst, pos, 12);
							memcpy(dst + 16, uv, 8);
							dst[35] = (unsigned char)(std::clamp(sp[3], 0.0f, 1.0f) * 255.0f + 0.5f);
						}
					}
					if (nv > 0) {
						g_s3.gl.UseProgram(g_s3.progSpot);
						static const float idM[12] = { 1,0,0,0, 0,1,0,0, 0,0,1,0 };
						static const float zeroDia[8] = {};
						g_s3.gl.Uniform4fv(g_s3.sCam, 1, cam);
						g_s3.gl.Uniform4fv(g_s3.sPrj, 1, prj);
						g_s3.gl.Uniform4fv(g_s3.sGiro, 1, spin);
						g_s3.gl.Uniform4fv(g_s3.sMed, 1, med);
						g_s3.gl.Uniform4fv(g_s3.sSitio, 3, idM);
						g_s3.gl.Uniform4fv(g_s3.sDia, 2, zeroDia);
						g_s3.gl.BindVertexArray(g_s3.herd.spotVao);
						g_s3.gl.BindBuffer(GL_ARRAY_BUFFER, g_s3.herd.spotVb);
						g_s3.gl.BufferSubData(GL_ARRAY_BUFFER, 0, (ptrdiff_t)(nv * 40), sv);
						g_s3.gl.DrawArrays(GL_TRIANGLES, 0, nv);
						drewAny = true;
					}
				} else if (!q.herd.empty() && g_s3.progHerd && q.tex >= 0 && q.tex < (int)g_s3.tex.size()) {
					g_s3.gl.UseProgram(g_s3.progHerd);
					g_s3.gl.Uniform1i(g_s3.hTex, 0);
					g_s3.gl.ActiveTexture(GL_TEXTURE0);
					g_s3.gl.BindTexture(GL_TEXTURE_2D, g_s3.tex[q.tex]);
					g_s3.gl.Uniform4fv(g_s3.hCam, 1, cam);
					g_s3.gl.Uniform4fv(g_s3.hPrj, 1, prj);
					g_s3.gl.Uniform4fv(g_s3.hGiro, 1, spin);
					g_s3.gl.Uniform4fv(g_s3.hMed, 1, med);
					g_s3.gl.Uniform4fv(g_s3.hPar, 1, par);
					g_s3.gl.Uniform4fv(g_s3.hOjo, 1, eye);
					g_s3.gl.Uniform4fv(g_s3.hPl, 9, &d.herd.light[0][0]);
					g_s3.gl.Uniform4fv(g_s3.hCercaLejos, 1, cercaLejos);
					g_s3.gl.Uniform1i(g_s3.hNumLights, lights);
					if (lights > 0) {
						g_s3.gl.Uniform4fv(g_s3.hLp, lights, &lp[0][0]);
						g_s3.gl.Uniform4fv(g_s3.hLc, lights, &lc[0][0]);
					}
					g_s3.gl.BindVertexArray(g_s3.herd.vao);
					for (int e : q.herd) {
						if (e < 0 || e >= now->n || e >= (int)d.herd.who.size()) continue;
						const auto& an = g_s3.herd.data->who[e];
						g_s3.gl.Uniform4fv(g_s3.hHue, std::min(90, g_s3.herd.data->nb * 3), &now->bones[e][0][0]);
						g_s3.gl.Uniform4fv(g_s3.hGesto, 1, now->gesture[e]);
						g_s3.gl.Uniform4fv(g_s3.hTone, 2, &d.herd.who[e].tone[0]);
						g_s3.gl.DrawElements(GL_TRIANGLES, an.ni, GL_UNSIGNED_SHORT, (const void*)(uintptr_t)(an.i0 * sizeof(uint16_t)));
						drewAny = true;
					}
				}
				bindMainProg();
			}
			continue;
		}

		// --- Ken's Living Sea & Splashes (mar: 1=sea, 2=splashes) ---
		if (q.sea && d.mar.on && q.tex >= 0 && q.tex < (int)g_s3.tex.size()) {
			const auto& m = d.mar;
			const float at = f.time * 59.6374f / 256.0f;
			float ola[6][4] = {};
			for (int k = 0; k < m.nwaves && k < 6; ++k) {
				ola[k][0] = m.wave[k][0]; ola[k][1] = m.wave[k][1];
				ola[k][2] = m.wave[k][4] - 6.2831853f * fmodf(m.wave[k][2] * at, 1.0f);
				ola[k][3] = m.wave[k][3];
			}
			const float hour[4] = { 0.0f, at, f.time, 0.0f };
			const float lej[4] = { m.fade, q.sea == 2 ? m.drop[0] : m.level, 0.0f, 0.0f };
			const float plej[4] = { m.fade, m.level, 0.0f, 0.0f };

			g_s3.gl.ActiveTexture(GL_TEXTURE0);
			g_s3.gl.BindTexture(GL_TEXTURE_2D, g_s3.tex[q.tex]);
			if (q.sea == 2 && g_s3.progDrop) {
				g_s3.gl.UseProgram(g_s3.progDrop);
				g_s3.gl.Uniform1i(g_s3.dTex, 0);
				g_s3.gl.Uniform4fv(g_s3.dCam, 1, cam);
				g_s3.gl.Uniform4fv(g_s3.dPrj, 1, prj);
				g_s3.gl.Uniform4fv(g_s3.dHora, 1, hour);
				g_s3.gl.Uniform4fv(g_s3.dMed, 1, med);
				g_s3.gl.Uniform4fv(g_s3.dOla, 6, &ola[0][0]);
				g_s3.gl.Uniform4fv(g_s3.dLej, 1, lej);
				g_s3.gl.Uniform4fv(g_s3.dPar, 1, par);
				g_s3.gl.Uniform4fv(g_s3.dRe, 1, hour);
				g_s3.gl.Uniform4fv(g_s3.dLe, 1, plej);
				g_s3.gl.DrawElements(GL_TRIANGLES, (GLsizei)q.count, GL_UNSIGNED_SHORT, (const void*)(uintptr_t)(q.first * sizeof(uint16_t)));
				drewAny = true;
			} else if (q.sea == 1 && g_s3.progMar) {
				g_s3.gl.UseProgram(g_s3.progMar);
				g_s3.gl.Uniform1i(g_s3.mTex, 0);
				g_s3.gl.Uniform4fv(g_s3.mCam, 1, cam);
				g_s3.gl.Uniform4fv(g_s3.mPrj, 1, prj);
				g_s3.gl.Uniform4fv(g_s3.mHora, 1, hour);
				g_s3.gl.Uniform4fv(g_s3.mMed, 1, med);
				g_s3.gl.Uniform4fv(g_s3.mOla, 6, &ola[0][0]);
				g_s3.gl.Uniform4fv(g_s3.mLej, 1, lej);
				g_s3.gl.Uniform4fv(g_s3.mPar, 1, par);
				g_s3.gl.Uniform4fv(g_s3.mOjo, 1, eye);
				g_s3.gl.Uniform4fv(g_s3.mRe, 1, hour);
				g_s3.gl.Uniform4fv(g_s3.mLe, 1, plej);
				g_s3.gl.Uniform4fv(g_s3.mCercaLejos, 1, cercaLejos);
				g_s3.gl.Uniform1i(g_s3.mNumLights, lights);
				if (lights > 0) {
					g_s3.gl.Uniform4fv(g_s3.mLp, lights, &lp[0][0]);
					g_s3.gl.Uniform4fv(g_s3.mLc, lights, &lc[0][0]);
				}
				g_s3.gl.Uniform4fv(g_s3.mDi, 1, m.drawn);
				g_s3.gl.Uniform4fv(g_s3.mPa, 1, m.pace);
				g_s3.gl.Uniform4fv(g_s3.mHo, 1, m.edge);
				g_s3.gl.Uniform4fv(g_s3.mTi, 1, m.tint);
				const float strip[4] = { 1.0f / std::max(1e-4f, m.strip[0]), m.strip[1], m.strip[2], m.strip[3] };
				g_s3.gl.Uniform4fv(g_s3.mTr, 1, strip);
				g_s3.gl.Uniform4fv(g_s3.mOp, 6, &ola[0][0]);
				g_s3.gl.DrawElements(GL_TRIANGLES, (GLsizei)q.count, GL_UNSIGNED_SHORT, (const void*)(uintptr_t)(q.first * sizeof(uint16_t)));
				drewAny = true;
			}
			bindMainProg();
			continue;
		}

		if (q.tex < 0 || q.tex >= (int)g_s3.tex.size()) continue;

		// Standard + Water + Pool + Wet-Snake + Rain-tinted group
		const bool hasMap = (q.map >= 0 && q.map < (int)g_s3.tex.size());
		const bool hasRel = (lights > 0 && q.relief >= 0 && q.relief < (int)g_s3.tex.size() && !q.water);
		g_s3.gl.Uniform4fv(g_s3.uGiro, 1, spin);
		g_s3.gl.Uniform4fv(g_s3.uPar, 1, par);
		g_s3.gl.Uniform1i(g_s3.uNumLights, lights);
		g_s3.gl.Uniform1i(g_s3.uHasMap, hasMap ? 1 : 0);
		g_s3.gl.Uniform1i(g_s3.uHasRel, hasRel ? 1 : 0);
		g_s3.gl.Uniform1i(g_s3.uColorPoder, q.clear > 0.0f ? 1 : 0);
		if (d.toned) g_s3.gl.Uniform4fv(g_s3.uGr, 5, &q.tone.gain[0][0]);

		// Round 2 rain tint per surface category
		float rTint[4] = { 1.0f, 1.0f, 1.0f, 0.0f };
		if (rain && q.rain) {
			const float* rt = (q.rain == 1) ? d.rain.solid : (q.rain == 2) ? d.rain.floor : (q.rain == 3) ? d.rain.sky : d.rain.cloud;
			rTint[0] = rt[0] + flashAmt * d.rain.flash_color[0] * 0.45f;
			rTint[1] = rt[1] + flashAmt * d.rain.flash_color[1] * 0.45f;
			rTint[2] = rt[2] + flashAmt * d.rain.flash_color[2] * 0.45f;
			rTint[3] = (q.rain == 1 || q.rain == 2) ? d.rain.wet : 0.0f;
		}
		g_s3.gl.Uniform4fv(g_s3.uRainTint, 1, rTint);

		// Wet snake skin
		const bool mojado = (q.part == 1 && d.body.shiny);
		g_s3.gl.Uniform1i(g_s3.uMojado, mojado ? 1 : 0);
		if (mojado) g_s3.gl.Uniform4fv(g_s3.uMo, 5, d.body.gloss);

		// Honda Bathhouse Pool
		g_s3.gl.Uniform1i(g_s3.uPoolMode, q.pool);
		if (q.pool) {
			const float* k = d.pool_c, *b = d.pool_box;
			const float z[5][4] = {
				{ f.time, k[0], k[1], k[2] },
				{ b[0], 1.0f / std::max(1e-4f, b[1]), b[2], 1.0f / std::max(1e-4f, b[3]) },
				{ b[4], q.glaze, k[3], k[4] },
				{ k[5], k[6], k[7], 0.0f },
				{ q.tile[0], q.tile[1], q.tile[2], q.tile[3] }
			};
			g_s3.gl.Uniform4fv(g_s3.uPz, 5, &z[0][0]);
		}

		// Water floor + reflections + ripples + streaks
		const bool isWater = q.water && d.water_map >= 0 && d.water_map < (int)g_s3.tex.size();
		g_s3.gl.Uniform1i(g_s3.uAgua, isWater ? 1 : 0);
		if (isWater) {
			const float tw = d.water_clock >= 0 ? (f.counter[d.water_clock] * 6.2831853f / 256.0f) : 0.0f;
			const float ag[4] = { d.core.level, d.reflect, 0.0016f * sinf(tw), 0.012f * cosf(tw) };
			const float ac[4] = { 1.0f / std::max(1e-4f, d.box[1] - d.box[0]), -d.box[0] / std::max(1e-4f, d.box[1] - d.box[0]), d.box[2], 1.0f / std::max(1e-4f, d.box[3] - d.box[2]) };
			const float atv[4] = { d.tone[0], d.tone[1], d.tone[2], float(f.nrings) };
			float ring[6][4] = {};
			for (int k = 0; k < f.nrings && k < 6; ++k) {
				ring[k][0] = f.rings[k].x; ring[k][1] = f.rings[k].y; ring[k][2] = f.rings[k].r; ring[k][3] = f.rings[k].f;
			}
			g_s3.gl.Uniform1i(g_s3.uReflejo, hasMirror ? 1 : 0);
			g_s3.gl.Uniform1i(g_s3.uPulido, d.polish ? 1 : 0);
			g_s3.gl.Uniform1i(g_s3.uEstelas, d.streaks ? 1 : 0);
			g_s3.gl.Uniform4fv(g_s3.uAg, 1, ag);
			g_s3.gl.Uniform4fv(g_s3.uAc, 1, ac);
			g_s3.gl.Uniform4fv(g_s3.uAt, 1, atv);
			g_s3.gl.Uniform4fv(g_s3.uAn, 6, &ring[0][0]);
			if (d.polish) g_s3.gl.Uniform4fv(g_s3.uPu, 2, d.shine);
			if (d.streaks) g_s3.gl.Uniform4fv(g_s3.uEs, 6, &d.streak[0][0]);
			g_s3.gl.ActiveTexture(GL_TEXTURE2);
			g_s3.gl.BindTexture(GL_TEXTURE_2D, g_s3.tex[d.water_map]);
			g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
			if (hasMirror) {
				g_s3.gl.ActiveTexture(GL_TEXTURE3);
				g_s3.gl.BindTexture(GL_TEXTURE_2D, g_s3.mirTex);
			}
		}

		g_s3.gl.ActiveTexture(GL_TEXTURE0);
		g_s3.gl.BindTexture(GL_TEXTURE_2D, g_s3.tex[q.tex]);
		const bool highQ = (vpW >= S3D_W);
		g_s3.gl.TexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, (highQ && curMode == 0) ? 4.0f : 1.0f);
		if (d.sharp > 0.0f && !mir) g_s3.gl.TexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, -d.sharp);
		if (hasMap) {
			g_s3.gl.ActiveTexture(GL_TEXTURE1);
			g_s3.gl.BindTexture(GL_TEXTURE_2D, g_s3.tex[q.map]);
			g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		}
		if (hasRel) {
			g_s3.gl.ActiveTexture(GL_TEXTURE2);
			g_s3.gl.BindTexture(GL_TEXTURE_2D, g_s3.tex[q.relief]);
		}

		if (q.piece >= 0) {
			DrawCarGroup(d, q, f, cx0, cx);
			drewAny = true;
		} else if (q.at.kinds || q.at.fixed) {
			DrawEnGroup(d, q, f, cx0, cx, med);
			drewAny = true;
		} else if (q.part && g_s3.follow.vao && gi < g_s3.follow.first.size()) {
			// Bloco 4 perf: deform Blanka's slow slithering tree snake at 30 Hz (cuts CPU spline cost in half!)
			if (fabsf(f.time - g_s3.follow.time) >= (1.0f / 30.0f)) FollowBend(d, f.time);
			const bool shade = (q.part == 3);
			if (shade) { g_s3.gl.Enable(GL_POLYGON_OFFSET_FILL); g_s3.gl.PolygonOffset(-1.0f, -2.0f); }
			g_s3.gl.BindVertexArray(g_s3.follow.vao);
			g_s3.gl.DrawElements(GL_TRIANGLES, (GLsizei)q.count, GL_UNSIGNED_SHORT, (const void*)(uintptr_t)(g_s3.follow.first[gi] * sizeof(uint16_t)));
			if (shade) g_s3.gl.Disable(GL_POLYGON_OFFSET_FILL);
			g_s3.gl.BindVertexArray(g_s3.vao);
			drewAny = true;
		} else {
			g_s3.gl.DrawElements(GL_TRIANGLES, (GLsizei)q.count, GL_UNSIGNED_SHORT, (const void*)(uintptr_t)(q.first * sizeof(uint16_t)));
			drewAny = true;
		}
	}

	// Post-3D Overlays on main pass: Sun Halo/Rays & Round 2 Rain Streaks
	if (!mir && !front && g_s3.progOv && g_s3.ovVao) {
		g_s3.gl.Disable(GL_DEPTH_TEST);
		g_s3.gl.DepthMask(GL_FALSE);
		g_s3.gl.Enable(GL_BLEND);
		g_s3.gl.UseProgram(g_s3.progOv);
		g_s3.gl.BindVertexArray(g_s3.ovVao);

		if (d.sun.on && f.lit && d.sun.force > 0.0f) {
			// Project sun world position to screen UV [0,1] (matching vs_main)
			const float sw = d.D + d.sun.pos[1];
			if (sw > 1.0f) {
				const float sxNdc = ((d.sun.pos[0] - cx) * prj[0] + med[0] * sw) / sw;
				const float syD3d = (sw * (1.0f - cam[3] / 112.0f) - (cam[2] - d.sun.pos[2]) * d.D / 112.0f) / sw;
				const float su = sxNdc * 0.5f + 0.5f;
				const float sv = (-syD3d) * 0.5f + 0.5f;
				const float uA[4] = { su, sv, d.sun.radius, d.sun.force };
				const float uB[4] = { d.sun.color[0], d.sun.color[1], d.sun.color[2], std::max(d.sun.beams, d.sun.fan) };
				const float uC[4] = { bright, f.time, d.sun.halo, 0.0f };
				g_s3.gl.BlendFunc(GL_ONE, GL_ONE);
				g_s3.gl.Uniform1i(g_s3.ovMode, 0);
				g_s3.gl.Uniform4fv(g_s3.ovA, 1, uA);
				g_s3.gl.Uniform4fv(g_s3.ovB, 1, uB);
				g_s3.gl.Uniform4fv(g_s3.ovC, 1, uC);
				g_s3.gl.DrawArrays(GL_TRIANGLE_STRIP, 0, 4);
			}
		}

		if (rain && d.rain.amount > 0.0f) {
			const float uA[4] = { f.time * d.rain.speed, d.rain.slant, d.rain.amount, flashAmt };
			const float uB[4] = { d.rain.drop[0], d.rain.drop[1], d.rain.drop[2], bright };
			const float uC[4] = { f.cam, 0.0f, 0.0f, 0.0f };
			g_s3.gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
			g_s3.gl.Uniform1i(g_s3.ovMode, 1);
			g_s3.gl.Uniform4fv(g_s3.ovA, 1, uA);
			g_s3.gl.Uniform4fv(g_s3.ovB, 1, uB);
			g_s3.gl.Uniform4fv(g_s3.ovC, 1, uC);
			g_s3.gl.DrawArrays(GL_TRIANGLE_STRIP, 0, 4);
		}
	}

	g_s3.gl.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	g_s3.gl.DepthMask(GL_TRUE);
	g_s3.gl.Disable(GL_DEPTH_TEST);
	g_s3.gl.Disable(GL_BLEND);
	g_s3.gl.BindVertexArray(0);
	g_s3.gl.UseProgram(0);
	g_s3.gl.ActiveTexture(GL_TEXTURE0);
	g_s3.gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
	return drewAny;
}

} // namespace

bool Sf2hdStage3dInit() {
	if (g_s3.inited) return true;
	if (!g_s3.gl.load()) return false;

	g_s3.prog = LinkProgram(kS3dVs, kS3dFs, "main");
	if (!g_s3.prog) return false;
	g_s3.uCam = g_s3.gl.GetUniformLocation(g_s3.prog, "uCam");
	g_s3.uPrj = g_s3.gl.GetUniformLocation(g_s3.prog, "uPrj");
	g_s3.uGiro = g_s3.gl.GetUniformLocation(g_s3.prog, "uGiro");
	g_s3.uMed = g_s3.gl.GetUniformLocation(g_s3.prog, "uMed");
	g_s3.uSitio = g_s3.gl.GetUniformLocation(g_s3.prog, "uSitio");
	g_s3.uDia = g_s3.gl.GetUniformLocation(g_s3.prog, "uDia");
	g_s3.uPar = g_s3.gl.GetUniformLocation(g_s3.prog, "uPar");
	g_s3.uOjo = g_s3.gl.GetUniformLocation(g_s3.prog, "uOjo");
	g_s3.uLp = g_s3.gl.GetUniformLocation(g_s3.prog, "uLp");
	g_s3.uLc = g_s3.gl.GetUniformLocation(g_s3.prog, "uLc");
	g_s3.uGr = g_s3.gl.GetUniformLocation(g_s3.prog, "uGr");
	g_s3.uCercaLejos = g_s3.gl.GetUniformLocation(g_s3.prog, "uCercaLejos");
	g_s3.uNumLights = g_s3.gl.GetUniformLocation(g_s3.prog, "uNumLights");
	g_s3.uHasMap = g_s3.gl.GetUniformLocation(g_s3.prog, "uHasMap");
	g_s3.uHasRel = g_s3.gl.GetUniformLocation(g_s3.prog, "uHasRel");
	g_s3.uHasTone = g_s3.gl.GetUniformLocation(g_s3.prog, "uHasTone");
	g_s3.uColorPoder = g_s3.gl.GetUniformLocation(g_s3.prog, "uColorPoder");
	g_s3.uTex = g_s3.gl.GetUniformLocation(g_s3.prog, "uTex");
	g_s3.uMapa = g_s3.gl.GetUniformLocation(g_s3.prog, "uMapa");
	g_s3.uRel = g_s3.gl.GetUniformLocation(g_s3.prog, "uRel");
	g_s3.uEspejo = g_s3.gl.GetUniformLocation(g_s3.prog, "uEspejo");
	g_s3.uMojado = g_s3.gl.GetUniformLocation(g_s3.prog, "uMojado");
	g_s3.uMo = g_s3.gl.GetUniformLocation(g_s3.prog, "uMo");
	g_s3.uAgua = g_s3.gl.GetUniformLocation(g_s3.prog, "uAgua");
	g_s3.uReflejo = g_s3.gl.GetUniformLocation(g_s3.prog, "uReflejo");
	g_s3.uPulido = g_s3.gl.GetUniformLocation(g_s3.prog, "uPulido");
	g_s3.uEstelas = g_s3.gl.GetUniformLocation(g_s3.prog, "uEstelas");
	g_s3.uAg = g_s3.gl.GetUniformLocation(g_s3.prog, "uAg");
	g_s3.uAc = g_s3.gl.GetUniformLocation(g_s3.prog, "uAc");
	g_s3.uAt = g_s3.gl.GetUniformLocation(g_s3.prog, "uAt");
	g_s3.uAn = g_s3.gl.GetUniformLocation(g_s3.prog, "uAn");
	g_s3.uPu = g_s3.gl.GetUniformLocation(g_s3.prog, "uPu");
	g_s3.uEs = g_s3.gl.GetUniformLocation(g_s3.prog, "uEs");
	g_s3.uPoolMode = g_s3.gl.GetUniformLocation(g_s3.prog, "uPoolMode");
	g_s3.uPz = g_s3.gl.GetUniformLocation(g_s3.prog, "uPz");
	g_s3.uRainTint = g_s3.gl.GetUniformLocation(g_s3.prog, "uRainTint");

	// Elephants boned shader + shadow spot shader
	g_s3.progHerd = LinkProgram(kHerdVs, kHerdFs, "herd");
	if (g_s3.progHerd) {
		g_s3.hCam = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uCam");
		g_s3.hPrj = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uPrj");
		g_s3.hGiro = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uGiro");
		g_s3.hMed = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uMed");
		g_s3.hHue = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uHue");
		g_s3.hGesto = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uGesto");
		g_s3.hPar = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uPar");
		g_s3.hOjo = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uOjo");
		g_s3.hLp = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uLp");
		g_s3.hLc = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uLc");
		g_s3.hPl = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uPl");
		g_s3.hTone = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uTone");
		g_s3.hCercaLejos = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uCercaLejos");
		g_s3.hNumLights = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uNumLights");
		g_s3.hTex = g_s3.gl.GetUniformLocation(g_s3.progHerd, "uTex");
	}
	g_s3.progSpot = LinkProgram(kS3dVs, kSpotFs, "spot");
	if (g_s3.progSpot) {
		g_s3.sCam = g_s3.gl.GetUniformLocation(g_s3.progSpot, "uCam");
		g_s3.sPrj = g_s3.gl.GetUniformLocation(g_s3.progSpot, "uPrj");
		g_s3.sGiro = g_s3.gl.GetUniformLocation(g_s3.progSpot, "uGiro");
		g_s3.sMed = g_s3.gl.GetUniformLocation(g_s3.progSpot, "uMed");
		g_s3.sSitio = g_s3.gl.GetUniformLocation(g_s3.progSpot, "uSitio");
		g_s3.sDia = g_s3.gl.GetUniformLocation(g_s3.progSpot, "uDia");
	}

	// Ken's Sea + Splashes
	g_s3.progMar = LinkProgram(kMarVs, kMarFs, "mar");
	if (g_s3.progMar) {
		g_s3.mCam = g_s3.gl.GetUniformLocation(g_s3.progMar, "uCam");
		g_s3.mPrj = g_s3.gl.GetUniformLocation(g_s3.progMar, "uPrj");
		g_s3.mHora = g_s3.gl.GetUniformLocation(g_s3.progMar, "uHora");
		g_s3.mMed = g_s3.gl.GetUniformLocation(g_s3.progMar, "uMed");
		g_s3.mOla = g_s3.gl.GetUniformLocation(g_s3.progMar, "uOla");
		g_s3.mLej = g_s3.gl.GetUniformLocation(g_s3.progMar, "uLej");
		g_s3.mPar = g_s3.gl.GetUniformLocation(g_s3.progMar, "uPar");
		g_s3.mOjo = g_s3.gl.GetUniformLocation(g_s3.progMar, "uOjo");
		g_s3.mRe = g_s3.gl.GetUniformLocation(g_s3.progMar, "uRe");
		g_s3.mLe = g_s3.gl.GetUniformLocation(g_s3.progMar, "uLe");
		g_s3.mLp = g_s3.gl.GetUniformLocation(g_s3.progMar, "uLp");
		g_s3.mLc = g_s3.gl.GetUniformLocation(g_s3.progMar, "uLc");
		g_s3.mCercaLejos = g_s3.gl.GetUniformLocation(g_s3.progMar, "uCercaLejos");
		g_s3.mNumLights = g_s3.gl.GetUniformLocation(g_s3.progMar, "uNumLights");
		g_s3.mDi = g_s3.gl.GetUniformLocation(g_s3.progMar, "uDi");
		g_s3.mPa = g_s3.gl.GetUniformLocation(g_s3.progMar, "uPa");
		g_s3.mHo = g_s3.gl.GetUniformLocation(g_s3.progMar, "uHo");
		g_s3.mTi = g_s3.gl.GetUniformLocation(g_s3.progMar, "uTi");
		g_s3.mTr = g_s3.gl.GetUniformLocation(g_s3.progMar, "uTr");
		g_s3.mOp = g_s3.gl.GetUniformLocation(g_s3.progMar, "uOp");
		g_s3.mTex = g_s3.gl.GetUniformLocation(g_s3.progMar, "uTex");
	}
	g_s3.progDrop = LinkProgram(kDropVs, kDropFs, "drop");
	if (g_s3.progDrop) {
		g_s3.dCam = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uCam");
		g_s3.dPrj = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uPrj");
		g_s3.dHora = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uHora");
		g_s3.dMed = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uMed");
		g_s3.dOla = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uOla");
		g_s3.dLej = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uLej");
		g_s3.dPar = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uPar");
		g_s3.dRe = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uRe");
		g_s3.dLe = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uLe");
		g_s3.dTex = g_s3.gl.GetUniformLocation(g_s3.progDrop, "uTex");
	}

	// Sun/Rain fullscreen overlay
	g_s3.progOv = LinkProgram(kOvVs, kOvFs, "overlay");
	if (g_s3.progOv) {
		g_s3.ovMode = g_s3.gl.GetUniformLocation(g_s3.progOv, "uMode");
		g_s3.ovA = g_s3.gl.GetUniformLocation(g_s3.progOv, "uA");
		g_s3.ovB = g_s3.gl.GetUniformLocation(g_s3.progOv, "uB");
		g_s3.ovC = g_s3.gl.GetUniformLocation(g_s3.progOv, "uC");
		static const float quad[8] = { -1, -1, 1, -1, -1, 1, 1, 1 };
		g_s3.gl.GenVertexArrays(1, &g_s3.ovVao);
		g_s3.gl.GenBuffers(1, &g_s3.ovVb);
		g_s3.gl.BindVertexArray(g_s3.ovVao);
		g_s3.gl.BindBuffer(GL_ARRAY_BUFFER, g_s3.ovVb);
		g_s3.gl.BufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
		g_s3.gl.EnableVertexAttribArray(0);
		g_s3.gl.VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, (const void*)0);
		g_s3.gl.BindVertexArray(0);
	}

	// Main FBO (1536x896 + Depth24)
	auto mkTex = [](GLuint& t, int w, int h, GLenum filt) {
		g_s3.gl.GenTextures(1, &t);
		g_s3.gl.ActiveTexture(GL_TEXTURE0);
		g_s3.gl.BindTexture(GL_TEXTURE_2D, t);
		g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt);
		g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filt);
		g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		g_s3.gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		g_s3.gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
	};

	g_s3.gl.GenFramebuffers(1, &g_s3.fbo);
	mkTex(g_s3.colorTex, S3D_W, S3D_H, GL_NEAREST);
	g_s3.gl.GenRenderbuffers(1, &g_s3.depthRb);
	g_s3.gl.BindRenderbuffer(GL_RENDERBUFFER, g_s3.depthRb);
	g_s3.gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, S3D_W, S3D_H);
	g_s3.gl.BindFramebuffer(GL_FRAMEBUFFER, g_s3.fbo);
	g_s3.gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_s3.colorTex, 0);
	g_s3.gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, g_s3.depthRb);

	// Foreground FBO (1536x896 RGBA8, shares depthRb)
	g_s3.gl.GenFramebuffers(1, &g_s3.frontFbo);
	mkTex(g_s3.frontTex, S3D_W, S3D_H, GL_LINEAR);
	g_s3.gl.BindFramebuffer(GL_FRAMEBUFFER, g_s3.frontFbo);
	g_s3.gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_s3.frontTex, 0);
	g_s3.gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, g_s3.depthRb);

	// Mirror FBO (1024x512, 768x448 viewport + Depth24)
	g_s3.gl.GenFramebuffers(1, &g_s3.mirFbo);
	mkTex(g_s3.mirTex, S3D_MIR_TW, S3D_MIR_TH, GL_LINEAR);
	g_s3.gl.GenRenderbuffers(1, &g_s3.mirDepthRb);
	g_s3.gl.BindRenderbuffer(GL_RENDERBUFFER, g_s3.mirDepthRb);
	g_s3.gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, S3D_MIR_TW, S3D_MIR_TH);
	g_s3.gl.BindFramebuffer(GL_FRAMEBUFFER, g_s3.mirFbo);
	g_s3.gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_s3.mirTex, 0);
	g_s3.gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, g_s3.mirDepthRb);

	g_s3.gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
	g_s3.gl.BindTexture(GL_TEXTURE_2D, 0);

	g_s3.inited = true;
	printf("[STAGE3D] OpenGL 4.5 Full 3D Engine ready (base+car+en+snake+elephants+front+water+sea+pool+sun+rain, %d stages)\n",
	       Sf2hdStage3dCount());
	fflush(stdout);
	return true;
}

void Sf2hdStage3dShutdown() {
	if (!g_s3.inited) return;
	if (g_s3.state == 3 && g_s3.stage >= 0) Sf2hdStage3dState(g_s3.stage, 0, nullptr);
	FreeStageGpu();
	if (g_s3.fbo)        { g_s3.gl.DeleteFramebuffers(1, &g_s3.fbo); g_s3.fbo = 0; }
	if (g_s3.frontFbo)   { g_s3.gl.DeleteFramebuffers(1, &g_s3.frontFbo); g_s3.frontFbo = 0; }
	if (g_s3.mirFbo)     { g_s3.gl.DeleteFramebuffers(1, &g_s3.mirFbo); g_s3.mirFbo = 0; }
	if (g_s3.colorTex)   { g_s3.gl.DeleteTextures(1, &g_s3.colorTex); g_s3.colorTex = 0; }
	if (g_s3.frontTex)   { g_s3.gl.DeleteTextures(1, &g_s3.frontTex); g_s3.frontTex = 0; }
	if (g_s3.mirTex)     { g_s3.gl.DeleteTextures(1, &g_s3.mirTex); g_s3.mirTex = 0; }
	if (g_s3.depthRb)    { g_s3.gl.DeleteRenderbuffers(1, &g_s3.depthRb); g_s3.depthRb = 0; }
	if (g_s3.mirDepthRb) { g_s3.gl.DeleteRenderbuffers(1, &g_s3.mirDepthRb); g_s3.mirDepthRb = 0; }
	if (g_s3.ovVao)      { g_s3.gl.DeleteVertexArrays(1, &g_s3.ovVao); g_s3.ovVao = 0; }
	if (g_s3.ovVb)       { g_s3.gl.DeleteBuffers(1, &g_s3.ovVb); g_s3.ovVb = 0; }
	if (g_s3.prog)       { g_s3.gl.DeleteProgram(g_s3.prog); g_s3.prog = 0; }
	if (g_s3.progHerd)   { g_s3.gl.DeleteProgram(g_s3.progHerd); g_s3.progHerd = 0; }
	if (g_s3.progSpot)   { g_s3.gl.DeleteProgram(g_s3.progSpot); g_s3.progSpot = 0; }
	if (g_s3.progMar)    { g_s3.gl.DeleteProgram(g_s3.progMar); g_s3.progMar = 0; }
	if (g_s3.progDrop)   { g_s3.gl.DeleteProgram(g_s3.progDrop); g_s3.progDrop = 0; }
	if (g_s3.progOv)     { g_s3.gl.DeleteProgram(g_s3.progOv); g_s3.progOv = 0; }
	g_s3.stage = -1;
	g_s3.inited = false;
}

void Sf2hdStage3dSetEnabled(bool enabled) {
	if (g_s3.enabled == enabled) return;
	g_s3.enabled = enabled;
	if (!enabled && g_s3.inited) {
		if (g_s3.state == 3 && g_s3.stage >= 0) Sf2hdStage3dState(g_s3.stage, 0, nullptr);
		FreeStageGpu();
		g_s3.stage = -1;
	}
}

bool Sf2hdStage3dIsEnabled() { return g_s3.enabled; }

void Sf2hdStage3dTick() {
	if (!g_s3.inited || !g_s3.enabled) return;
	int want = -1;
	const Sf2hdStage3d* def = Sf2hdStage3dWanted(&want);
	if (want != g_s3.stage) {
		if (g_s3.state == 3 && g_s3.stage >= 0) Sf2hdStage3dState(g_s3.stage, 0, nullptr);
		FreeStageGpu();
		g_s3.stage = want;
	}
	if (!def || g_s3.state >= 3) return;
	g_s3.def = def;

	if (g_s3.state == 0) {
		JoinLoaderThread();
		g_s3.load = std::make_shared<S3dAsyncLoad>();
		g_s3.state = 1;
		auto loadPtr = g_s3.load;
		Sf2hdStage3d defCopy = *def;
		g_s3.loaderThr = std::thread([loadPtr, defCopy]() {
#ifdef __SWITCH__
			svcSetThreadCoreMask(CUR_THREAD_HANDLE, 2, (1u << 2));
#endif
			Sf2hdStage3dRead(defCopy, loadPtr->data);
			if (loadPtr->data.ok) {
				const auto& r = defCopy.rain.on ? defCopy.rain : (defCopy.second && defCopy.second->rain.on ? defCopy.second->rain : defCopy.rain);
				if (r.on && !r.loop.empty()) {
					Sf2hdRainSoundLoad(r.loop, r.loop_seconds, r.loop_volume, r.roll, r.roll_volume, r.rolls);
				}
			}
			loadPtr->done.store(true, std::memory_order_release);
		});
		return;
	}

	if (g_s3.state == 1) {
		if (!g_s3.load->done.load(std::memory_order_acquire)) return;
		JoinLoaderThread();
		if (!g_s3.load->data.ok) { FailStage(g_s3.load->data.error); return; }
		g_s3.state = 2;
		g_s3.step = 0;
		g_s3.tex.reserve(def->files.size());
	}

	const int nFiles = (int)def->files.size();
	std::string why;
	if (g_s3.step < nFiles) {
		GLuint t = UploadDdsTex(g_s3.load->data.files[g_s3.step], why);
		if (!t) { FailStage(why + " (" + def->files[g_s3.step] + ")"); return; }
		g_s3.tex.push_back(t);
		++g_s3.step;
		return;
	}

	if (!UploadMesh(*def, g_s3.load->data.mesh, why)) { FailStage(why); return; }
	if (def->body.on && !g_s3.load->data.path.empty()) FollowInit(*def, g_s3.load->data.mesh, g_s3.load->data.path);
	if (g_s3.load->data.herd) HerdInit(g_s3.load->data.herd);

	char msg[160];
	snprintf(msg, sizeof(msg), "GL4.5 3D ready (%s: %d verts, %d tris, %d tex, read %.0f ms)",
	         def->name.c_str(), g_s3.nvert, g_s3.nindex / 3, nFiles, g_s3.load->data.ms);
	printf("[STAGE3D] %s\n", msg);
	fflush(stdout);
	g_s3.load.reset();
	g_s3.state = 3;
	Sf2hdStage3dState(g_s3.stage, 1, msg);
}

bool Sf2hdStage3dDraw(const sf2hd::stage3d_frame& f) {
	g_s3.hasFrontPainted = false;
	if (!g_s3.inited || !g_s3.enabled || g_s3.state != 3 || !g_s3.def || f.config != &g_s3.def->core) return false;
	const Sf2hdStage3d& d = Sf2hdStage3dNow(*g_s3.def, f);

	// 1) Optional half-res mirror reflection pass (when lighting = ALTA and stage has reflective water)
	const bool highQuality = Sf2hdStage3dMirror(); // ALTA (Overclock) = full 1536x896; Padrao (stock) = 1024x597 (2.25x faster fillrate!)
	const int rw = highQuality ? S3D_W : S3D_FAST_W;
	const int rh = highQuality ? S3D_H : S3D_FAST_H;
	g_s3.lastRenderW = rw;
	g_s3.lastRenderH = rh;

	bool hasMirror = false;
	if (d.core.water && d.reflect > 0.0f && highQuality) {
		hasMirror = DrawPass(d, f, g_s3.mirFbo, S3D_MIR_W, S3D_MIR_H, /*mir=*/true, /*front=*/false, false);
	}

	// 2) Main 3D background pass (below fighters)
	DrawPass(d, f, g_s3.fbo, rw, rh, /*mir=*/false, /*front=*/false, hasMirror);

	// 3) Optional foreground 3D pass (q.front == true: Zangief fence/winch, Ken chain)
	bool anyFront = false;
	for (const auto& q : d.groups) if (q.front) { anyFront = true; break; }
	if (anyFront) {
		g_s3.hasFrontPainted = DrawPass(d, f, g_s3.frontFbo, rw, rh, /*mir=*/false, /*front=*/true, false);
	}
	return true;
}

uint32_t Sf2hdStage3dColorTex() { return (uint32_t)g_s3.colorTex; }
void Sf2hdStage3dRenderSize(int* outW, int* outH) {
	if (outW) *outW = g_s3.lastRenderW;
	if (outH) *outH = g_s3.lastRenderH;
}
bool Sf2hdStage3dHasFront()     { return g_s3.hasFrontPainted; }
uint32_t Sf2hdStage3dFrontTex() { return (uint32_t)g_s3.frontTex; }
