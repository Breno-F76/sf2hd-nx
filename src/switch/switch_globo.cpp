// SF2HD v1.0.6 — 3D Earth Globe (globo.hlsl) + Honeycomb Character Select (colmena.dds + VERSUS Busts)
// + Random Fighter (?) (sf2hd_azar.h) — Native OpenGL 4.5 Port for Nintendo Switch (por Breno).
// Thread-safety rule: ALWAYS uses joinable std::thread pinned to Core 2 (NEVER std::thread::detach() on Switch!).
#include "switch_globo.h"
#include "sf2hd_globo.h"
#include "sf2hd_globo_datos.h"
#include "sf2hd_elige_datos.h"
#include "stb_image.h"
#include "switch_vfs.h"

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
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <thread>
#include <vector>

// CPS1 RAM & input hooks for Random Fighter (?) (sf2hd_azar.h)
extern unsigned char* CpsRamFF;
extern unsigned int nCurrentFrame;
extern unsigned char CpsInp000[8]; // P2
extern unsigned char CpsInp001[8]; // P1
extern unsigned char CpsInp018[8]; // Coins & Starts
extern unsigned char CpsInp177[8]; // P1 & P2 Kicks

// Global state mirrored from sf2hd_azar.h
static int g_azarGira[2] = { 0, 0 };
static int g_colmenaShown = 0;
static unsigned g_colmenaFrame = 0;

namespace {

// =========================================================================
// OpenGL 4.5 Constants & Dynamic Function Loader (same pattern as switch_sf2hd_light.cpp)
// =========================================================================
#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER              0x8B31
#define GL_FRAGMENT_SHADER            0x8B30
#define GL_COMPILE_STATUS             0x8B81
#define GL_LINK_STATUS                0x8B82
#define GL_ARRAY_BUFFER               0x8892
#define GL_ELEMENT_ARRAY_BUFFER       0x8893
#define GL_STATIC_DRAW                0x88E4
#define GL_STREAM_DRAW                0x88E0
#define GL_TEXTURE0                   0x84C0
#define GL_CLAMP_TO_EDGE              0x812F
#define GL_FRAMEBUFFER                0x8D40
#define GL_RENDERBUFFER               0x8D41
#define GL_COLOR_ATTACHMENT0          0x8CE0
#define GL_DEPTH_ATTACHMENT           0x8D00
#define GL_BGRA                       0x80E1
#endif
#ifndef GL_TEXTURE_CUBE_MAP
#define GL_TEXTURE_CUBE_MAP           0x8513
#define GL_TEXTURE_CUBE_MAP_POSITIVE_X 0x8515
#endif
#ifndef GL_TEXTURE_CUBE_MAP_SEAMLESS
#define GL_TEXTURE_CUBE_MAP_SEAMLESS  0x884F
#endif
#ifndef GL_TEXTURE_WRAP_R
#define GL_TEXTURE_WRAP_R             0x8072
#endif
#ifndef GL_TEXTURE_BASE_LEVEL
#define GL_TEXTURE_BASE_LEVEL         0x813C
#define GL_TEXTURE_MAX_LEVEL          0x813D
#endif
#ifndef GL_TEXTURE_LOD_BIAS
#define GL_TEXTURE_LOD_BIAS           0x8501
#endif
#ifndef GL_COMPRESSED_RGBA_S3TC_DXT1_EXT
#define GL_COMPRESSED_RGBA_S3TC_DXT1_EXT 0x83F1
#define GL_COMPRESSED_RGBA_S3TC_DXT5_EXT 0x83F3
#endif
#ifndef GL_DEPTH_COMPONENT24
#define GL_DEPTH_COMPONENT24          0x81A6
#endif
#ifndef GL_PROGRAM_BINARY_RETRIEVABLE_HINT
#define GL_PROGRAM_BINARY_RETRIEVABLE_HINT 0x8257
#define GL_PROGRAM_BINARY_LENGTH           0x8741
#endif
#ifndef GL_FUNC_ADD
#define GL_FUNC_ADD                   0x8006
#endif

struct GlbGL {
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
	using PFN_Uniform4fv = void (*)(GLint, GLsizei, const GLfloat*);
	using PFN_ProgramParameteri = void (*)(GLuint, GLenum, GLint);
	using PFN_GetProgramBinary = void (*)(GLuint, GLsizei, GLsizei*, GLenum*, void*);
	using PFN_ProgramBinary = void (*)(GLuint, GLenum, const void*, GLsizei);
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
	using PFN_GenerateMipmap = void (*)(GLenum);
	using PFN_Viewport = void (*)(GLint, GLint, GLsizei, GLsizei);
	using PFN_ClearColor = void (*)(GLfloat, GLfloat, GLfloat, GLfloat);
	using PFN_ClearDepth = void (*)(double);
	using PFN_Clear = void (*)(GLbitfield);
	using PFN_Enable = void (*)(GLenum);
	using PFN_Disable = void (*)(GLenum);
	using PFN_DepthMask = void (*)(GLboolean);
	using PFN_DepthFunc = void (*)(GLenum);
	using PFN_ColorMask = void (*)(GLboolean, GLboolean, GLboolean, GLboolean);
	using PFN_BlendEquation = void (*)(GLenum);
	using PFN_BlendFunc = void (*)(GLenum, GLenum);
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
	PFN_Uniform4fv Uniform4fv = nullptr;
	PFN_ProgramParameteri ProgramParameteri = nullptr;
	PFN_GetProgramBinary GetProgramBinary = nullptr;
	PFN_ProgramBinary ProgramBinary = nullptr;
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
	PFN_GenerateMipmap GenerateMipmap = nullptr;
	PFN_Viewport Viewport = nullptr;
	PFN_ClearColor ClearColor = nullptr;
	PFN_ClearDepth ClearDepth = nullptr;
	PFN_Clear Clear = nullptr;
	PFN_Enable Enable = nullptr;
	PFN_Disable Disable = nullptr;
	PFN_DepthMask DepthMask = nullptr;
	PFN_DepthFunc DepthFunc = nullptr;
	PFN_ColorMask ColorMask = nullptr;
	PFN_BlendEquation BlendEquation = nullptr;
	PFN_BlendFunc BlendFunc = nullptr;
	PFN_DrawArrays DrawArrays = nullptr;
	PFN_DrawElements DrawElements = nullptr;
	bool hasProgBin = false;
	bool loaded = false;

	bool load() {
		if (loaded) return true;
#ifdef __SWITCH__
		auto get = [](const char* n) -> void* { return (void*)eglGetProcAddress(n); };
#define GLB_LOAD(f) f = reinterpret_cast<PFN_##f>(get("gl" #f)); if (!f) { printf("[GLOBO] Missing gl%s\n", #f); return false; }
		GLB_LOAD(CreateShader); GLB_LOAD(ShaderSource); GLB_LOAD(CompileShader);
		GLB_LOAD(GetShaderiv); GLB_LOAD(GetShaderInfoLog); GLB_LOAD(DeleteShader);
		GLB_LOAD(CreateProgram); GLB_LOAD(AttachShader); GLB_LOAD(LinkProgram);
		GLB_LOAD(GetProgramiv); GLB_LOAD(GetProgramInfoLog); GLB_LOAD(DeleteProgram);
		GLB_LOAD(UseProgram); GLB_LOAD(GetUniformLocation); GLB_LOAD(Uniform1i); GLB_LOAD(Uniform4fv);
		GLB_LOAD(GenVertexArrays); GLB_LOAD(DeleteVertexArrays); GLB_LOAD(BindVertexArray);
		GLB_LOAD(GenBuffers); GLB_LOAD(DeleteBuffers); GLB_LOAD(BindBuffer); GLB_LOAD(BufferData); GLB_LOAD(BufferSubData);
		GLB_LOAD(EnableVertexAttribArray); GLB_LOAD(VertexAttribPointer);
		GLB_LOAD(GenFramebuffers); GLB_LOAD(DeleteFramebuffers); GLB_LOAD(BindFramebuffer);
		GLB_LOAD(FramebufferTexture2D); GLB_LOAD(FramebufferRenderbuffer);
		GLB_LOAD(GenRenderbuffers); GLB_LOAD(DeleteRenderbuffers); GLB_LOAD(BindRenderbuffer); GLB_LOAD(RenderbufferStorage);
		GLB_LOAD(GenTextures); GLB_LOAD(DeleteTextures); GLB_LOAD(ActiveTexture); GLB_LOAD(BindTexture);
		GLB_LOAD(TexParameteri); GLB_LOAD(TexParameterf); GLB_LOAD(TexImage2D);
		GLB_LOAD(CompressedTexImage2D); GLB_LOAD(GenerateMipmap);
		GLB_LOAD(Viewport); GLB_LOAD(ClearColor); GLB_LOAD(ClearDepth); GLB_LOAD(Clear);
		GLB_LOAD(Enable); GLB_LOAD(Disable); GLB_LOAD(DepthMask); GLB_LOAD(DepthFunc);
		GLB_LOAD(ColorMask); GLB_LOAD(BlendEquation); GLB_LOAD(BlendFunc);
		GLB_LOAD(DrawArrays); GLB_LOAD(DrawElements);
#undef GLB_LOAD
		ProgramParameteri = reinterpret_cast<PFN_ProgramParameteri>(get("glProgramParameteri"));
		GetProgramBinary  = reinterpret_cast<PFN_GetProgramBinary>(get("glGetProgramBinary"));
		ProgramBinary     = reinterpret_cast<PFN_ProgramBinary>(get("glProgramBinary"));
		hasProgBin = ProgramParameteri && GetProgramBinary && ProgramBinary;
		loaded = true;
		return true;
#else
		return false;
#endif
	}
};

static GlbGL g_gl;

// =========================================================================
// GLSL 330 Core Shaders (Direct, Verified Port of globo.hlsl + SEL_PS)
// =========================================================================
static const char* const kRayoVS = R"GLSL(
#version 330 core
layout(location = 0) in vec4 aPos;
layout(location = 1) in vec3 aRay;
out vec3 vRay;
void main() {
	gl_Position = vec4(aPos.xy, 0.0, 1.0);
	vRay = aRay;
}
)GLSL";

static const char* const kDibujoVS = R"GLSL(
#version 330 core
layout(location = 0) in vec4 aPos;
layout(location = 1) in vec4 aCol;
layout(location = 2) in vec2 aUv;
out vec4 vCol;
out vec2 vUv;
void main() {
	gl_Position = vec4(aPos.xy, 0.0, aPos.w);
	vCol = vec4(aCol.rgb * aCol.a, aCol.a);
	vUv = aUv;
}
)GLSL";

static const char* const kAvionVS = R"GLSL(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUv;
uniform vec4 uM[7];
out vec2 vUv;
out vec3 vNorm;
out vec3 vWorld;
void main() {
	vec4 q = vec4(aPos, 1.0);
	float x = dot(uM[0], q);
	float y = dot(uM[1], q);
	float z = dot(uM[2], q);
	float w = dot(uM[3], q);
	gl_Position = vec4(x, y, 2.0 * z - w, w);
	vWorld = vec3(dot(uM[4], q), dot(uM[5], q), dot(uM[6], q));
	vNorm  = vec3(dot(uM[4].xyz, aNorm), dot(uM[5].xyz, aNorm), dot(uM[6].xyz, aNorm));
	vUv = aUv;
}
)GLSL";

static const char* const kTierraPS = R"GLSL(
#version 330 core
in vec3 vRay;
uniform vec4 uC[8]; // 0:cam, 1:sol, 2:pix, 3:som0, 4:som1, 5:som2, 6:dis(xy, 1/r, viewTopY), 7:hoja_sombra
uniform samplerCube sColor;
uniform samplerCube sDatos;
uniform samplerCube sNubes;
uniform sampler2D   sRuido;
uniform sampler2D   sHoja;
layout(location = 0) out vec4 FragColor;

float sat(float x) { return clamp(x, 0.0, 1.0); }
vec3 sat3(vec3 x)  { return clamp(x, vec3(0.0), vec3(1.0)); }
vec2 caraUV(vec3 p, vec3 a) { return a.x > a.y && a.x > a.z ? p.yz / a.x : (a.y > a.z ? p.xz / a.y : p.xy / a.z); }
float ruido(vec2 u, float l) { return textureLod(sRuido, u, l).b; }
vec3 revela(vec3 c) {
	c = 1.0 - exp(-c * 1.55);
	c = mix(vec3(dot(c, vec3(0.3, 0.55, 0.15))), c, 1.16);
	return sat3(c * vec3(1.03, 1.0, 0.97));
}
vec3 cielo(vec2 s, float hc) {
	float an = atan(s.y, s.x) * 0.159155, t = uC[0].w;
	float n1 = ruido(vec2(an * 4.0 + t * 0.00016, hc * 0.55), 0.6);
	float n2 = ruido(vec2(an * 11.0 - t * 0.00012, hc * 1.9 + 0.3), 0.6);
	float k = sat(hc * 0.66 + (n1 - 0.5) * 0.42 + (n2 - 0.5) * 0.20);
	vec3 c = mix(vec3(0.46, 1.04, 1.28), vec3(0.10, 0.50, 1.10), sat(k * 2.3));
	c = mix(c, vec3(0.030, 0.165, 0.66), sat(k * 1.30 - 0.32));
	vec2 p = vec2(s.x + s.y * 0.22, s.y - s.x * 0.10) * vec2(0.13, 0.56) + vec2(t * 0.00013 + 0.1, 0.84);
	float a = ruido(p, 0.3) * 0.64 + ruido(p * 2.9 + 0.4, 0.8) * 0.36;
	float b = ruido(p + vec2(0.016, -0.030), 0.6) * 0.64 + ruido(p * 2.9 + vec2(0.446, 0.313), 1.0) * 0.36;
	float de = sat((a + 0.20 * sat(0.35 - s.y) - 0.10 * sat(s.y - 0.5) - 0.565) * 5.5) * sat(hc * 7.0);
	c = mix(c, mix(vec3(0.52, 0.66, 1.12), vec3(1.95, 1.70, 1.38), sat(0.55 + (a - b) * 5.0)), de * 0.80);
	c = mix(c, vec3(1.95, 1.72, 1.28), exp(-hc * 15.0) * 0.86);
	vec2 q = s - vec2(-1.75, 1.25);
	return c + vec3(1.25, 0.86, 0.42) * (0.55 * exp(-dot(q, q) * 1.5));
}

void main() {
	vec4 cam = uC[0], sol = uC[1], pix = uC[2], som0 = uC[3], som1 = uC[4], som2 = uC[5], dis = uC[6], hs = uC[7];
	vec2 vp = vec2(gl_FragCoord.x - 0.5, dis.w - gl_FragCoord.y - 0.5);
	vec3 d = normalize(vRay);
	float b = dot(cam.xyz, d);
	vec3 pe = cam.xyz - b * d;
	float q = dot(pe, pe), rq = sqrt(q), hu = -b * pix.x;
	float cob = sat((1.0 - rq) / hu + 0.5);
	vec2 sp = (vp + 0.5 - dis.xy) * vec2(dis.z, -dis.z);
	vec3 col = vec3(0.0);
	if (cob < 1.0) col = cielo(sp, max(length(sp) - 1.0, 0.0));
	if (cob > 0.0) {
		float t = -b - sqrt(max(1.0 - q, 0.0));
		vec3 p = cam.xyz + t * d, a = abs(p);
		float m = max(a.x, max(a.y, a.z)), ndv = sat(-dot(p, d)), luz = sat(dot(p, sol.xyz));
		hu = t * pix.x;
		float lod = log2(hu / (m * sqrt(m * max(ndv, 0.02)))) + 8.65;
		vec2 uv = caraUV(p, a), e2 = vec2(-p.y, p.x) * inversesqrt(max(1.0 - p.z * p.z, 0.0001));
		vec4 dt = textureLod(sDatos, p, max(lod, 0.0));
		vec4 r1 = textureLod(sRuido, uv * 2.6 + cam.w * 0.0002, max(lod + 0.4, 0.0));
		vec4 r2 = textureLod(sRuido, uv * 7.0 - cam.w * 0.0004, max(lod + 1.6, 0.0));
		vec3 nor = vec3(-p.z * e2.y, p.z * e2.x, p.x * e2.y - p.y * e2.x), sup = vec3(0.0);
		float mt = sat((dt.a - 0.5) * 0.048 / max(hu / max(ndv, 0.12), 0.0004) + 0.5);
		if (mt > 0.0) {
			vec3 suelo = textureLod(sColor, p, max(lod, 0.0)).rgb; suelo *= suelo;
			vec2 pd = (dt.rg * 2.5 - 1.25) * 1.35;
			vec3 n = p - nor * pd.y; n.xy -= e2 * pd.x;
			float lam = sat(dot(n, sol.xyz) * inversesqrt(dot(n, n)));
			sup = suelo * (lam * (1.55 - 0.45 * lam) * vec3(1.95, 1.62, 1.14) + vec3(0.24, 0.26, 0.44)) * (0.72 + 0.28 * r1.b + 0.28 * r2.b);
		}
		if (mt < 1.0) {
			vec2 ol = (r1.rg + r2.rg - 1.0) * 0.10;
			vec3 nm = p + nor * ol.y, hv = sol.xyz - d; nm.xy += e2 * ol.x;
			float ndh = sat(dot(nm, hv) * inversesqrt(dot(nm, nm) * dot(hv, hv))) - 1.0;
			float pr = dt.b, orla = (dt.a - 0.5) * 0.048;
			vec3 mar = mix(vec3(0.05, 0.78, 0.74), vec3(0.015, 0.27, 0.66), sat(pr * 1.8));
			mar = mix(mar, vec3(0.012, 0.115, 0.44), sat(pr * 1.5 - 0.5)) * ((0.80 + 0.40 * r1.b) * (0.46 + 0.80 * luz));
			mar += vec3(0.34, 0.52, 0.48) * (exp2(orla * 170.0) * (0.35 + 0.65 * luz)) + vec3(1.25, 0.92, 0.50) * ((exp2(ndh * 260.0) * 0.95 + exp2(ndh * 34.0) * 0.22) * (0.30 + 1.4 * r2.b * r1.b + 0.35 * r1.b));
			sup = mix(mar, sup, mt);
		}
		vec3 pc = p - d * (0.012 / max(ndv, 0.12)), sg = p + (sol.xyz - p * luz) * 0.018;
		float er = r1.b * 0.6 + r2.b * 0.4 - 0.5;
		float d1 = textureLod(sNubes, vec3(pc.x * sol.w - pc.y * som2.w, pc.x * som2.w + pc.y * sol.w, pc.z), max(lod - 1.0, 0.0)).g;
		float d2 = textureLod(sNubes, vec3(sg.x * sol.w - sg.y * som2.w, sg.x * som2.w + sg.y * sol.w, sg.z), max(lod - 0.4, 0.4)).g;
		sup *= 1.0 - sat((d2 - 0.10) * 1.4) * vec3(0.50, 0.46, 0.38);
		if (som1.w > 0.0) {
			vec3 q0 = p - som0.xyz;
			vec2 su = vec2(dot(q0, som1.xyz), dot(q0, som2.xyz)) * som0.w;
			if (max(abs(su.x), abs(su.y)) < 0.5 && dot(q0, q0) < 1.0)
				sup *= 1.0 - textureLod(sHoja, hs.xy + (su * vec2(-1.0, 1.0) + 0.5) * hs.zw, 0.0).a * som1.w * vec3(1.0, 0.94, 0.82);
		}
		if (d1 > 0.02) {
			float dn = sat((d1 + er * 0.62 * sat(d1 * 4.0) - 0.10) * 1.35);
			float ln = sat(0.80 + (d1 - d2) * 1.3 + er * 0.35), sc = sat(luz * 1.3 + 0.22);
			dn *= (1.6 - 0.6 * dn) * sat(dn * 5.0);
			sup = mix(sup, mix(vec3(0.62, 0.66, 1.05), vec3(2.05, 1.82, 1.45), smoothstep(0.35, 0.95, ln)) * sc, dn * (1.94 - 0.94 * dn) * 0.84);
		}
		float ve = 1.0 - ndv, la = dot(p, sol.xyz);
		sup *= mix(vec3(0.34, 0.42, 0.74), vec3(1.0), smoothstep(-0.42, 0.42, la));
		float v2 = ve * ve; v2 *= v2;
		sup = mix(sup, vec3(0.62, 1.12, 1.52) * sat(la * 0.9 + 0.60), sat(v2 * 0.62 + 0.03));
		sup += vec3(1.30, 1.12, 0.80) * (v2 * v2 * sat(la * 1.4 + 0.45) * 0.62);
		col = mix(col, sup, cob);
	}
	float aba = sat((vp.y * pix.w - 0.58) * 2.4);
	col *= 1.0 - vec3(0.62, 0.56, 0.40) * (aba * aba * (3.0 - 2.0 * aba));
	col = revela(col);
	col += (fract(52.9829189 * fract(dot(vp, vec2(0.06711056, 0.00583715)))) - 0.5) / 255.0;
	FragColor = vec4(col * pix.y, 1.0);
}
)GLSL";

static const char* const kAvionPS = R"GLSL(
#version 330 core
in vec2 vUv;
in vec3 vNorm;
in vec3 vWorld;
uniform vec4 uC[8];
uniform sampler2D sAvion;
layout(location = 0) out vec4 FragColor;

float sat(float x) { return clamp(x, 0.0, 1.0); }
vec3 sat3(vec3 x)  { return clamp(x, vec3(0.0), vec3(1.0)); }
vec3 revela(vec3 c) {
	c = 1.0 - exp(-c * 1.55);
	c = mix(vec3(dot(c, vec3(0.3, 0.55, 0.15))), c, 1.16);
	return sat3(c * vec3(1.03, 1.0, 0.97));
}
void main() {
	vec3 cam = uC[0].xyz, sol = uC[1].xyz, mat = uC[7].xyz;
	float br = uC[2].y;
	vec3 n = normalize(vNorm), v = normalize(cam - vWorld), up = normalize(vWorld);
	vec3 al = texture(sAvion, vUv).rgb; al *= al;
	float lam = sat(dot(n, sol)), cen = dot(n, up) * 0.5 + 0.5;
	vec3 r = reflect(-v, n);
	float ru = dot(r, up);
	float fr = 0.045 + 0.62 * pow(1.0 - sat(dot(n, v)), 5.0);
	float rs = sat(dot(r, sol));
	vec3 amb = mix(mat * 0.95, vec3(0.55, 0.62, 0.92), cen);
	vec3 env = mix(mat * 1.3, mix(vec3(1.35, 1.12, 0.86), vec3(0.16, 0.38, 0.95), sat(ru * 1.8)), smoothstep(-0.10, 0.08, ru));
	vec3 c = al * (smoothstep(0.02, 0.80, lam) * vec3(1.95, 1.60, 1.12) + amb) + env * fr * 1.15 + vec3(1.2, 0.95, 0.62) * (pow(rs, 160.0) * 2.8 + pow(rs, 18.0) * 0.20);
	c += vec3(1.35, 0.80, 0.34) * pow(1.0 - sat(dot(n, v)), 3.0) * sat(dot(n, sol) + 0.35) * 0.55;
	FragColor = vec4(revela(c) * br, 1.0);
}
)GLSL";

static const char* const kComponePS = R"GLSL(
#version 330 core
in vec4 vCol;
in vec2 vUv;
uniform sampler2D sAvion;
layout(location = 0) out vec4 FragColor;
void main() { FragColor = texture(sAvion, vUv) * vCol.a; }
)GLSL";

static const char* const kDibujoPS = R"GLSL(
#version 330 core
in vec4 vCol;
in vec2 vUv;
uniform vec4 uC[8];
uniform sampler2D sHoja;
layout(location = 0) out vec4 FragColor;
void main() {
	vec4 t = texture(sHoja, vUv);
	t.rgb *= t.a;
	t *= vCol.a;
	t.rgb *= vCol.rgb / max(vCol.a, 0.001);
	FragColor = vec4(t.rgb * uC[2].y, t.a);
}
)GLSL";

static const char* const kLuzPS = R"GLSL(
#version 330 core
in vec4 vCol;
in vec2 vUv;
uniform vec4 uC[8];
layout(location = 0) out vec4 FragColor;
void main() {
	vec2 q = vUv * 2.0 - 1.0;
	float r = clamp(1.0 - dot(q, q), 0.0, 1.0);
	FragColor = vec4(vCol.rgb * (r * r * r + pow(r, 24.0) * 1.5) * uC[2].y, 0.0);
}
)GLSL";

static const char* const kEstelaPS = R"GLSL(
#version 330 core
in vec4 vCol;
in vec2 vUv;
uniform vec4 uC[8];
uniform sampler2D sRuido;
layout(location = 0) out vec4 FragColor;
void main() {
	float n = texture(sRuido, vec2(vUv.y * 0.9, vUv.x * 0.22 + 0.1)).b;
	float x = abs(vUv.x * 2.0 - 1.0);
	float a = clamp(1.0 - x - (n - 0.42) * clamp(vUv.y * 0.9, 0.0, 1.0) * 1.5, 0.0, 1.0);
	a = clamp(a * 1.9, 0.0, 1.0) * vCol.a;
	FragColor = vec4(vCol.rgb / max(vCol.a, 0.001) * a * uC[2].y, a);
}
)GLSL";

static const char* const kRutaPS = R"GLSL(
#version 330 core
in vec4 vCol;
in vec2 vUv;
uniform vec4 uC[8];
layout(location = 0) out vec4 FragColor;
void main() {
	float x = abs(vUv.x * 2.0 - 1.0);
	float f = max(fwidth(vUv.x) * 2.0, 0.001);
	float a = clamp((0.92 - x) / f, 0.0, 1.0);
	float k = clamp((0.50 - x) / f + 0.5, 0.0, 1.0);
	vec3 z = mix(vec3(1.0, 0.97, 0.88), vec3(0.93, 0.10, 0.07), k);
	a *= vCol.a;
	FragColor = vec4(z * a * uC[2].y, a);
}
)GLSL";

static const char* const kSelPS = R"GLSL(
#version 330 core
in vec4 vCol;
in vec2 vUv;
uniform vec4 uC[9]; // uC[2].y = br, uC[8] = (color, grayBright, flash, 0)
uniform sampler2D sHoja;
layout(location = 0) out vec4 FragColor;
void main() {
	vec4 t = texture(sHoja, vUv);
	float g = dot(t.rgb, vec3(0.30, 0.59, 0.11)) * uC[8].y;
	t.rgb = mix(mix(vec3(g), t.rgb, uC[8].x), vec3(1.0), uC[8].z);
	t.a *= vCol.a;
	FragColor = vec4(t.rgb * t.a * uC[2].y, t.a);
}
)GLSL";

// =========================================================================
// 3D Geometry & Flight Path Math (Exact Port of sf2hd_globo_draw.h)
// =========================================================================
struct V3 { float x, y, z; };
static inline V3 operator+(V3 a, V3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
static inline V3 operator-(V3 a, V3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
static inline V3 operator*(V3 a, float s) { return { a.x * s, a.y * s, a.z * s }; }
static inline float vdot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V3 vcruz(V3 a, V3 b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
static inline float vlargo(V3 a) { return sqrtf(vdot(a, a)); }
static inline V3 vuni(V3 a) { float l = vlargo(a); return l > 1e-9f ? a * (1.0f / l) : V3{ 1, 0, 0 }; }
static inline V3 vtangente(V3 v, V3 n) { return vuni(v - n * vdot(v, n)); }
static inline V3 vgira(V3 v, V3 e, float a) { float c = cosf(a), s = sinf(a); return v * c + vcruz(e, v) * s + e * (vdot(e, v) * (1.0f - c)); }
static inline float fmenor(float a, float b) { return a < b ? a : b; }
static inline float fmayor(float a, float b) { return a > b ? a : b; }
static inline float fsat(float x) { return x < 0.0f ? 0.0f : (x > 1.0f ? 1.0f : x); }
static inline float facota(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }
static inline float fsuave(float a, float b, float x) { float t = fsat((x - a) / (b - a)); return t * t * (3.0f - 2.0f * t); }
static inline float fmezcla(float a, float b, float t) { return a + (b - a) * t; }
static inline V3 vmezcla(V3 a, V3 b, float t) { return a + (b - a) * t; }
static inline float fsuave5(float a, float b, float x) { float t = fsat((x - a) / (b - a)); return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f); }
static inline float frebote(float t) { t = fsat(t); const float s = 1.2f, u = t - 1.0f; return u * u * ((s + 1.0f) * u + s) + 1.0f; }
static constexpr float kPI = 3.14159265f, kGR = kPI / 180.0f;

enum { JAPAN, BRAZIL, USA, CHINA, USSR, INDIA, THAILAND, SPAIN };
static const struct { float lat, lon; int pais; } kLugar[12] = {
	{ 31.9f, 130.9f, JAPAN }, { 37.6f, 140.2f, JAPAN }, { -6.5f, -56.0f, BRAZIL }, { 31.0f, -86.5f, USA },
	{ 47.3f, -121.9f, USA }, { 32.5f, 111.5f, CHINA }, { 55.8f, 40.0f, USSR }, { 23.0f, 78.6f, INDIA },
	{ 15.2f, 101.5f, THAILAND }, { 15.2f, 101.5f, THAILAND }, { 36.2f, -115.1f, USA }, { 40.3f, -3.9f, SPAIN }
};
static const float* const kBandera[8] = { H_B_JAPAN, H_B_BRAZIL, H_B_USA, H_B_CHINA, H_B_USSR, H_B_INDIA, H_B_THAILAND, H_B_SPAIN };
static const float* const kNombre[8]  = { H_N_JAPAN, H_N_BRAZIL, H_N_USA, H_N_CHINA, H_N_USSR, H_N_INDIA, H_N_THAILAND, H_N_SPAIN };
static V3 punto3(float lat, float lon) { float a = lat * kGR, o = lon * kGR; return { cosf(a) * cosf(o), cosf(a) * sinf(o), sinf(a) }; }
static V3 lugar(int i) { return punto3(kLugar[i].lat, kLugar[i].lon); }

struct Base { V3 g, u; };
struct Camara { V3 o, f, r, u, c, sol; float tx, ty, oy, pix, radio, cx, cy; };
struct Pt { float x, y, z, w; };
struct Col4 { float r, g, b, a; };
struct Vert { float x, y, z, w; float r, g, b, a; float u, v; };

static constexpr float kCampo = 8.0f * kGR, kAltoDisco = 0.472f, kRadio = 0.372f, kMira = 20.0f * kGR;
static Base norteArriba(float lat, float lon) { Base b; b.g = punto3(lat, lon); b.u = vtangente({ 0, 0, 1 }, b.g); return b; }
static Camara camara(const Base& b, float zoom, int W, int H) {
	Camara k; V3 r = vcruz(b.u, b.g);
	k.c = vuni(b.g * cosf(kMira) - b.u * sinf(kMira)); k.u = vcruz(k.c, r); k.r = r; k.f = k.c * -1.0f;
	k.ty = tanf(kCampo); k.tx = k.ty * (float)W / (float)H;
	float s = 1.0f / (2.0f * kRadio * zoom * k.ty);
	k.o = k.c * sqrtf(1.0f + s * s); k.oy = 1.0f - 2.0f * kAltoDisco;
	k.pix = 2.0f * k.ty / (float)H; k.radio = kRadio * zoom * (float)H; k.cx = W * 0.5f; k.cy = H * kAltoDisco;
	k.sol = vuni(k.r * -0.52f + k.u * 0.58f + k.c * 0.70f);
	return k;
}
static Pt proyecta(const Camara& c, V3 p) {
	V3 v = p - c.o; float w = vdot(v, c.f);
	return { vdot(v, c.r) / c.tx, vdot(v, c.u) / c.ty + c.oy * w, w * 0.5f, w };
}

static constexpr float kPaso = 0.0025f;
struct Viaje {
	int o = -1, d = -1; float fin = 0; bool avion = false;
	float w0 = 0, lq = 0, rho = 0, giro = 0, sale = 0, band = 0, llega = 0, v = 0, lado = 1, tam = 0;
	float c = 0, w = 0, kw = 1, wl = 0, nace = 1;
	V3 O{}, D{}, N{}; Base ini{}, dest{};
	std::vector<V3> p, t; std::vector<float> k;
};
static void prepara(Viaje& r, int o, int d, float fin) {
	r.o = o; r.d = d; r.fin = fin; r.O = lugar(o); r.D = lugar(d); r.p.clear(); r.t.clear(); r.k.clear();
	r.w0 = acosf(facota(vdot(r.O, r.D), -1.0f, 1.0f)); r.avion = r.w0 > 0.03f;
	r.ini = norteArriba(kLugar[o].lat, kLugar[o].lon); r.dest = norteArriba(kLugar[d].lat, kLugar[d].lon);
	r.N = r.avion ? vuni(vcruz(r.O, r.D)) : r.dest.u;
	{ V3 u = r.avion ? vgira(r.ini.u, r.N, r.w0) : r.dest.u; r.giro = atan2f(vdot(vcruz(u, r.dest.u), r.D), vdot(u, r.dest.u)); }
	if (!r.avion) { r.sale = r.band = r.llega = 4.0f; return; }
	r.sale = 5.0f; r.llega = fin - 50.0f; r.band = fin - 63.0f;
	r.rho = facota(r.w0 * 0.9f, 0.13f, 0.235f); r.tam = facota(r.w0 * 0.85f, 0.23f, 0.42f);
	r.lq = acosf(facota(cosf(r.w0) / cosf(r.rho), -1.0f, 1.0f));
	if (r.w0 < r.rho * 1.05f) r.lq = r.w0;
	r.v = r.rho * 0.050f;
	{ V3 h = vtangente(r.D, r.O), dir = vgira(h, r.N, r.w0); r.lado = vdot(vcruz(r.dest.u, dir), r.D) > 0.0f ? 1.0f : -1.0f; }
	V3 p = r.O, t = { 0, 0, 0 }; float ks = 0.0f;
	const float kmax = 1.35f / r.rho;
	const int n = int((r.lq + r.v * 170.0f) / kPaso) + 8;
	for (int i = 0; i < n; ++i) {
		float q = acosf(facota(vdot(p, r.D), -1.0f, 1.0f));
		V3 hacia = vtangente(r.D, p), der = vcruz(hacia, p) * r.lado;
		float psi = q > r.rho ? asinf(fmenor(1.0f, sinf(r.rho) / fmayor(sinf(q), 0.01f))) : kPI * 0.5f + (1.0f - q / r.rho) * 1.42f;
		if (q > kPI * 0.5f) psi = asinf(fmenor(1.0f, sinf(r.rho) / fmayor(sinf(q), 0.12f)));
		V3 quiero = hacia * cosf(psi) + der * sinf(psi); if (i == 0) t = quiero;
		V3 izq = vcruz(p, t);
		float e = atan2f(vdot(quiero, izq), vdot(quiero, t));
		float ff = r.lado / tanf(r.rho) * fsuave(r.rho * 1.60f, r.rho * 1.02f, q);
		float k = facota(ff + e * 9.0f, -kmax, kmax);
		ks += (k - ks) * 0.045f; r.p.push_back(p); r.t.push_back(t); r.k.push_back(ks);
		float a = ks * kPaso; t = vuni(t * cosf(a) + izq * sinf(a));
		V3 p2 = vuni(p * cosf(kPaso) + t * sinf(kPaso));
		t = vtangente(vuni(t * cosf(kPaso) - p * sinf(kPaso)), p2); p = p2;
	}
}
static float rodar(float x) { return x <= 0.0f ? 0.0f : (x < 20.0f ? x * x * 0.025f : x - 10.0f); }
static float manso(const Viaje& r, float c) { return r.w + (c - r.c) * r.kw; }
static float recorrido(const Viaje& r, float c) {
	float x = fmayor(0.0f, r.lq - r.v * rodar(r.wl - r.sale));
	return r.v * rodar(manso(r, c) - r.sale) + x * fsuave5(r.sale, r.llega, c);
}
static void enRuta(const Viaje& r, float l, V3& p, V3& t, float& k) {
	if (r.p.size() < 2) { p = r.O; t = { 0, 1, 0 }; k = 0; return; }
	if (l <= 0.0f) { p = vuni(r.p[0] * cosf(l) + r.t[0] * sinf(l)); t = vuni(r.t[0] * cosf(l) - r.p[0] * sinf(l)); k = r.k[0]; return; }
	float u = l / kPaso; int i = std::min((int)u, (int)r.p.size() - 2);
	u = fmenor(u - (float)i, 1.0f);
	p = vuni(vmezcla(r.p[i], r.p[i + 1], u));
	t = vtangente(vmezcla(r.t[i], r.t[i + 1], u), p);
	k = fmezcla(r.k[i], r.k[i + 1], u);
}
static Base enViaje(const Viaje& r, float c) {
	if (!r.avion) return r.dest;
	float s = fsuave5(r.sale + 1.0f, r.llega + 5.0f, c);
	Base b; b.g = vgira(r.O, r.N, r.w0 * s); b.u = vgira(vgira(r.ini.u, r.N, r.w0 * s), b.g, r.giro * s);
	return b;
}
struct Pose { V3 p, f, u, r; float alt, tam; };
static float altura(const Viaje& r, float c) {
	float m = manso(r, c);
	return 0.030f + 0.060f * fsuave(r.sale - 4.0f, r.sale + 26.0f, m) +
	       0.055f * fmenor(r.w0, 1.6f) / 1.6f * fsuave(r.sale, r.sale + 34.0f, m) * (1.0f - fsuave5(r.llega - 60.0f, r.llega + 10.0f, c));
}
static float tamano(const Viaje& r, float c) {
	return r.nace * r.tam * fmezcla(0.42f, 1.0f, fsuave(r.sale - 5.0f, r.sale + 28.0f, manso(r, c))) *
	       fmezcla(1.0f, fmenor(1.0f, 0.285f / r.tam), fsuave5(r.llega - 50.0f, r.llega + 30.0f, c));
}
static float curva(const Viaje& r, float c) {
	float s = 0.0f;
	for (int j = -3; j <= 3; ++j) { V3 g, t; float k; enRuta(r, recorrido(r, c + j * 5.0f), g, t, k); s += k * (4 - std::abs(j)); }
	return s / 16.0f;
}
static Pose avionPose(const Viaje& r, float c, const Base& b) {
	Pose q; V3 g, t; float k; enRuta(r, recorrido(r, c), g, t, k);
	q.alt = altura(r, c); q.tam = tamano(r, c);
	float dl = (recorrido(r, c + 7.0f) - recorrido(r, c - 7.0f)) / 7.0f;
	float dh = (altura(r, c + 7.0f) - altura(r, c - 7.0f)) / 7.0f;
	float cab = facota(atan2f(dh, fmayor(dl, 0.004f)) * 0.8f, -0.20f, 0.30f) + 0.012f * sinf(c * 0.071f);
	float al  = facota(curva(r, c) * r.rho * 0.50f, -0.55f, 0.55f) + 0.07f * sinf(c * 0.052f + 0.6f);
	V3 f = t * cosf(cab) + g * sinf(cab), u = g * cosf(cab) - t * sinf(cab), d = vcruz(f, u);
	q.p = g * (1.0f + q.alt);
	V3 u2 = u * cosf(al) - d * sinf(al), r2 = d * cosf(al) + u * sinf(al);
	V3 eje = vtangente(vcruz(b.g, b.u), g);
	const float in = 0.66f;
	q.f = vgira(f, eje, in); q.u = vgira(u2, eje, in); q.r = vgira(r2, eje, in);
	return q;
}

struct Memoria {
	bool viva = false; unsigned cuadro = 0; float lat = 0, lon = 0, vlat = 0, vlon = 0;
	int foco = 0, cur[2] = { -1, -1 }; float luz[12] = {}, nombre[12] = {};
	float t = -999, ex = 0, tg = 0, c = 0, u = 1, vf = 1, mz = 0, na = 0; int o = -1, d = -1;
};
struct Escena { Base b{}; float zoom = 1, t = 0, u = 1; bool viaja = false; int foco = 0; float luz[12] = {}, nombre[12] = {}; };
static V3 entre(V3 a, V3 b, float t) {
	float w = acosf(facota(vdot(a, b), -1.0f, 1.0f)); V3 e = vcruz(a, b);
	return w < 0.001f || vlargo(e) < 1e-4f ? vuni(vmezcla(a, b, t)) : vgira(a, vuni(e), w * t);
}
static float vuelta(float a) { while (a > 180.0f) a -= 360.0f; while (a < -180.0f) a += 360.0f; return a; }
static void dirige(Memoria& m, Viaje& r, const Sf2hdGlobo& q, Escena& e) {
	int n = int(q.frame - m.cuadro); const bool sigue = m.viva && n >= -30 && n <= 90;
	n = sigue ? std::max(0, n) : 0; m.cuadro = q.frame; float paso = (float)n;
	const bool viaja = q.phase == 2 && q.from >= 0 && q.from < 12 && q.to >= 0 && q.to < 12;
	int foco = m.foco;
	if (!sigue) { m.t = -999; m.ex = 0; for (int i = 0; i < 12; ++i) m.luz[i] = m.nombre[i] = 0; m.vlat = m.vlon = 0; m.cur[0] = m.cur[1] = -1; foco = -1; }
	if (q.phase == 0) {
		for (int i = 0; i < 2; ++i) if (q.human[i]) { if (q.cursor[i] != m.cur[i] || foco < 0) foco = q.cursor[i]; m.cur[i] = q.cursor[i]; } else m.cur[i] = -1;
	} else if (viaja) foco = q.from; else if (q.from >= 0) foco = q.from;
	if (foco < 0 || foco > 11) foco = 0;
	const float la = kLugar[foco].lat, lo = kLugar[foco].lon; if (!sigue) { m.lat = la; m.lon = lo; }
	for (int i = 0; i < n; ++i) {
		const float w = 0.135f, tope = 2.7f + 1.3f * fsuave(60.0f, 130.0f, fabsf(vuelta(lo - m.lon)));
		m.vlat = facota(m.vlat + (la - m.lat) * w * w - 2.0f * w * m.vlat, -2.0f, 2.0f);
		m.vlon = facota(m.vlon + vuelta(lo - m.lon) * w * w - 2.0f * w * m.vlon, -tope, tope);
		m.lat += m.vlat; m.lon = vuelta(m.lon + m.vlon);
	}
	m.foco = foco; m.viva = true; e.foco = foco; e.viaja = viaja; e.b = norteArriba(m.lat, m.lon); e.zoom = 1.0f; e.t = 0.0f;
	if (viaja) {
		if (r.o != q.from || r.d != q.to || r.p.empty() == r.avion || fabsf(r.fin - q.end) > 0.5f) prepara(r, q.from, q.to, q.end);
		const bool mismo = sigue && m.o == q.from && m.d == q.to;
		m.mz = !sigue ? 1.0f : mismo ? m.mz : 0.0f;
		m.na = !sigue ? 10.0f : mismo ? fmenor(m.na + n, 10.0f) : 0.0f;
		r.nace = fsuave5(0.0f, 10.0f, m.na);
		if (mismo && q.t == m.t && q.t >= q.end - 1.5f) m.ex = fmenor(m.ex + n, 90.0f); else if (q.t != m.t) m.ex = 0.0f;
		const float tg = q.t + m.ex, dt = tg - m.tg;
		if (!mismo || dt < -4.0f || dt > 5.0f * n + 12.0f) { m.c = tg; m.u = m.vf = 1.0f; r.w = tg; r.wl = r.llega; }
		else {
			const float c0 = m.c, w = 0.24f;
			for (int i = 1; i <= n; ++i) {
				m.vf += (dt / n - m.vf) * 0.45f;
				m.u = facota(m.u + facota(w * w * (m.tg + dt * i / n - m.c) + 2.0f * w * (m.vf - m.u), -0.8f, 0.8f), 0.55f, 9.0f);
				m.c += m.u; r.w += fmenor(m.u, 2.0f);
			}
			paso = m.c - c0;
		}
		r.c = m.c; r.kw = m.u > 2.0f ? 2.0f / m.u : 1.0f;
		if (m.c < r.llega) r.wl += facota((manso(r, r.llega) - r.wl) * 0.12f, -3.0f, 0.4f) * n;
		m.tg = tg; m.t = q.t; m.o = q.from; m.d = q.to; e.t = m.c; e.u = m.u;
		const Base v = enViaje(r, e.t);
		if (mismo) m.mz = fmenor(1.0f, m.mz + fmenor(paso, 3.0f * n) / 26.0f);
		const float x = fsuave5(0.0f, 1.0f, m.mz); const V3 g0 = e.b.g, u0 = e.b.u;
		e.b.g = entre(g0, v.g, x); e.b.u = vtangente(vmezcla(u0, v.u, x), e.b.g);
		e.zoom = r.avion ? 1.0f - 0.045f * fmenor(r.w0, 1.2f) / 1.2f * fsuave(r.sale, r.sale + 30.0f, e.t) * (1.0f - fsuave(r.llega - 40.0f, r.llega + 10.0f, e.t)) + 0.065f * fsuave(r.llega - 40.0f, r.llega + 40.0f, e.t)
		                 : 1.0f + 0.065f * fsuave(0.0f, 52.0f, e.t);
	} else { m.t = -999; m.ex = 0; m.o = m.d = -1; e.u = 1.0f; }
	for (int i = 0; i < 12; ++i) {
		bool on = false;
		if (q.phase == 0) on = (q.human[0] && q.cursor[0] == i) || (q.human[1] && q.cursor[1] == i);
		else if (viaja) on = i == q.to ? e.t >= r.band : (i == q.from && r.avion && e.t < (r.w0 < 0.35f ? 8.0f : r.band));
		else on = i == q.from;
		const float v = viaja && i == q.to ? 1.0f / 24.0f : 1.0f / 9.0f;
		m.luz[i] = facota(m.luz[i] + (on ? v : -1.0f / 9.0f) * paso, 0.0f, 1.0f); if (!sigue && on) m.luz[i] = 1.0f;
		const bool nom = on && (q.phase == 0 || (viaja && i == q.to));
		m.nombre[i] = facota(m.nombre[i] + (nom ? 1.0f / 12.0f : -1.0f / 5.0f) * paso, 0.0f, 1.0f); if (!sigue && nom) m.nombre[i] = 1.0f;
		e.luz[i] = m.luz[i]; e.nombre[i] = m.nombre[i];
	}
}

// =========================================================================
// OpenGL Programs, DDS & Bust Assets, Background Loader (Joinable Thread!)
// =========================================================================
enum { T_COLOR, T_DATOS, T_NUBES, T_RUIDO, T_HOJA, T_AVION, T_N };
enum { P_TIERRA, P_AVION, P_COMPONE, P_DIBUJO, P_LUZ, P_ESTELA, P_RUTA, P_SEL, P_N };
static constexpr int RTW = 768, RTH = 640;
static constexpr float HW = 2048.0f, HH = 1024.0f;

static const float SEL_CELDA[13][2] = {
	{0,0},{1,0},{2,0},{3,0},{0,1},{1,1},{2,1},{3,1},{5,1},{4,1},{4,0},{5,0},{-1,1}
};
static const float SEL_FRENTE[12] = { 763, 710, 821, 700, 763, 745, 710, 837, 763, 750, 640, 789 };
static const float SEL_APARTA[2][12] = {
	{ 0, 0, 60, 0, 0, 0, 28, 14, 0, 42, 0, 0 },
	{ 0, 8, 80, 0, 0, 42, 24, 46, 0, 50, 0, 40 }
};

struct GlbProg { GLuint prog = 0; GLint uC = -1; GLint uM = -1; };

struct BustSlot {
	std::atomic<int> st{0}; // 0=empty, 1=requested, 2=decoded, 3=on GPU, 4=missing
	int ch = -1;
	int origW = 0, origH = 0; // original 1080p coordinates
	int tw = 0, th = 0;       // half-res RGBA8 texture dimensions
	int hw = 0, hh = 0;       // 1/8-res dark halo dimensions
	std::vector<uint8_t> rgba;
	std::vector<uint8_t> haloRgba;
	GLuint tex = 0, texHalo = 0;
};

struct GloboState {
	bool inited = false;
	bool shadersOk = false;
	GlbProg prog[P_N];

	// Shared dynamic & plane VAOs/VBOs + Plane FBO
	static constexpr int kDibRing = 4;
	static constexpr size_t kDibCap = 16384;
	GLuint vaoRay = 0, vboRay = 0;
	GLuint vaoDib[kDibRing] = {}, vboDib[kDibRing] = {};
	int dibRing = 0;
	size_t dibOffset = 0;
	GLuint vaoAv  = 0, vboAv  = 0, iboAv = 0;
	int nv = 0, ni = 0;
	GLuint fboAv = 0, rtAv = 0, rbDepth = 0;

	// Globe DDS textures & Honeycomb atlas
	GLuint tex[T_N] = {};
	GLuint texColmena = 0;

	// Raw disk data read on background thread
	std::string rawDds[T_N];
	std::string rawMalla;
	std::string rawColmena;
	std::atomic<int> globeSt{0}; // 0=unloaded, 1=reading, 2=uploading, 3=ready, 4=missing
	std::atomic<int> colmenaSt{0}; // 0=unloaded, 1=reading, 2=decoded, 3=on GPU, 4=missing
	std::atomic<bool> stopThread{false};
	std::atomic<bool> threadDone{false};
	std::atomic<int> wantChar[2];
	int uploadStep = 0;
	int idleFrames = 0;
	std::thread loaderThr;

	BustSlot bust[14]; // 0..11 normal, 12..13 alt P1/P2

	// Runtime animation state
	Memoria m;
	Viaje viaje;
	Camara k;
	Escena e;
	std::vector<Vert> verts;
	float uC[9][4] = {};

	// Honeycomb animation state
	unsigned colCuadro = 0; bool colViva = false;
	float colT[13] = {}, colEco[2][13] = {}, colFl[2] = {};
	int colCho[2] = {}, colSel[2] = { -1, -1 }, colUlt = 1;
};

static GloboState g_glb;

static uint64_t glbFnv64(const char* a, const char* b) {
	uint64_t h = 14695981039346656037ULL;
	auto mix = [&](const char* s) { while (s && *s) { h ^= (uint8_t)*s++; h *= 1099511628211ULL; } };
	mix(a); mix("|"); mix(b); mix("|GLOBO_v1");
	return h;
}

static bool readWholeFile(const std::string& path, std::string& out) {
	std::string rp = Sf2hdResolvePath(path);
	FILE* f = fopen(rp.c_str(), "rb");
	if (!f) return false;
	fseek(f, 0, SEEK_END);
	long n = ftell(f);
	fseek(f, 0, SEEK_SET);
	if (n <= 0) { fclose(f); return false; }
	out.resize((size_t)n);
	bool ok = fread(&out[0], 1, (size_t)n, f) == (size_t)n;
	fclose(f);
	return ok;
}

static bool fileExists(const char* p) {
	std::string rp = Sf2hdResolvePath(p);
	FILE* f = fopen(rp.c_str(), "rb");
	if (!f) return false;
	fclose(f);
	return true;
}

static bool buildProg(const char* name, const char* vsSrc, const char* fsSrc, GlbProg& out) {
	out = {};
	const uint64_t hash = glbFnv64(vsSrc, fsSrc);
	char cachePath[128];
	snprintf(cachePath, sizeof(cachePath), "shader_cache/glb_%016llx.bin", (unsigned long long)hash);

	auto bindU = [&](GLuint p) {
		g_gl.UseProgram(p);
		static const struct { const char* n; int u; } kSamp[] = {
			{"sColor", 0}, {"sDatos", 1}, {"sNubes", 2}, {"sRuido", 3}, {"sHoja", 4}, {"sAvion", 5}
		};
		for (auto& s : kSamp) {
			GLint loc = g_gl.GetUniformLocation(p, s.n);
			if (loc >= 0) g_gl.Uniform1i(loc, s.u);
		}
		out.prog = p;
		out.uC = g_gl.GetUniformLocation(p, "uC");
		out.uM = g_gl.GetUniformLocation(p, "uM");
		g_gl.UseProgram(0);
	};

	if (g_gl.hasProgBin) {
		FILE* f = fopen(cachePath, "rb");
		if (f) {
			GLenum fmt = 0; uint32_t sz = 0;
			if (fread(&fmt, sizeof(fmt), 1, f) == 1 && fread(&sz, sizeof(sz), 1, f) == 1 && sz > 0 && sz < 4 * 1024 * 1024) {
				std::vector<uint8_t> bin(sz);
				if (fread(bin.data(), 1, sz, f) == sz) {
					GLuint p = g_gl.CreateProgram();
					g_gl.ProgramBinary(p, fmt, bin.data(), (GLsizei)sz);
					GLint ok = 0; g_gl.GetProgramiv(p, GL_LINK_STATUS, &ok);
					if (ok) { fclose(f); bindU(p); return true; }
					g_gl.DeleteProgram(p);
				}
			}
			fclose(f);
		}
	}

	auto comp = [&](GLenum ty, const char* src) -> GLuint {
		GLuint s = g_gl.CreateShader(ty);
		g_gl.ShaderSource(s, 1, &src, nullptr);
		g_gl.CompileShader(s);
		GLint ok = 0; g_gl.GetShaderiv(s, GL_COMPILE_STATUS, &ok);
		if (!ok) {
			char log[1024] = {}; g_gl.GetShaderInfoLog(s, sizeof(log) - 1, nullptr, log);
			printf("[GLOBO] Shader compile error (%s): %s\n", name, log);
			g_gl.DeleteShader(s); return 0;
		}
		return s;
	};
	GLuint vs = comp(GL_VERTEX_SHADER, vsSrc); if (!vs) return false;
	GLuint fs = comp(GL_FRAGMENT_SHADER, fsSrc); if (!fs) { g_gl.DeleteShader(vs); return false; }
	GLuint p = g_gl.CreateProgram();
	if (g_gl.hasProgBin) g_gl.ProgramParameteri(p, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);
	g_gl.AttachShader(p, vs); g_gl.AttachShader(p, fs); g_gl.LinkProgram(p);
	g_gl.DeleteShader(vs); g_gl.DeleteShader(fs);
	GLint ok = 0; g_gl.GetProgramiv(p, GL_LINK_STATUS, &ok);
	if (!ok) {
		char log[1024] = {}; g_gl.GetProgramInfoLog(p, sizeof(log) - 1, nullptr, log);
		printf("[GLOBO] Link error (%s): %s\n", name, log);
		g_gl.DeleteProgram(p); return false;
	}
	if (g_gl.hasProgBin) {
		GLint len = 0; g_gl.GetProgramiv(p, GL_PROGRAM_BINARY_LENGTH, &len);
		if (len > 0 && len < 4 * 1024 * 1024) {
			std::vector<uint8_t> bin((size_t)len); GLenum fmt = 0; GLsizei wr = 0;
			g_gl.GetProgramBinary(p, len, &wr, &fmt, bin.data());
			if (wr > 0) {
				mkdir("shader_cache", 0755);
				std::string tmp = std::string(cachePath) + ".tmp";
				FILE* f = fopen(tmp.c_str(), "wb");
				if (f) {
					uint32_t wsz = (uint32_t)wr;
					bool wOk = fwrite(&fmt, sizeof(fmt), 1, f) == 1 && fwrite(&wsz, sizeof(wsz), 1, f) == 1 && fwrite(bin.data(), 1, (size_t)wr, f) == (size_t)wr;
					fclose(f);
					if (wOk) rename(tmp.c_str(), cachePath); else remove(tmp.c_str());
				}
			}
		}
	}
	bindU(p);
	return true;
}

static GLuint uploadDdsTex(const std::string& s, bool repeatWrap) {
	if (s.size() < 128 || memcmp(s.data(), "DDS ", 4) != 0) return 0;
	const uint32_t* h = reinterpret_cast<const uint32_t*>(s.data());
	const int H = (int)h[3], W = (int)h[4], M = std::max(1, (int)h[7]);
	const uint32_t cc = h[21];
	const bool cubo = (h[28] & 0x200u) != 0;
	const bool isDxt1 = (cc == 0x31545844u);
	const bool isDxt5 = (cc == 0x35545844u);
	const int blk = isDxt1 ? 8 : 16;

	GLenum target = cubo ? GL_TEXTURE_CUBE_MAP : GL_TEXTURE_2D;
	GLuint tex = 0;
	g_gl.GenTextures(1, &tex);
	g_gl.ActiveTexture(GL_TEXTURE0);
	g_gl.BindTexture(target, tex);
	g_gl.TexParameteri(target, GL_TEXTURE_BASE_LEVEL, 0);
	g_gl.TexParameteri(target, GL_TEXTURE_MAX_LEVEL, M - 1);
	g_gl.TexParameteri(target, GL_TEXTURE_MIN_FILTER, M > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
	g_gl.TexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	GLint wrap = repeatWrap ? GL_REPEAT : GL_CLAMP_TO_EDGE;
	g_gl.TexParameteri(target, GL_TEXTURE_WRAP_S, wrap);
	g_gl.TexParameteri(target, GL_TEXTURE_WRAP_T, wrap);
	if (cubo) g_gl.TexParameteri(target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	const char* p = s.data() + 128;
	const char* fin = s.data() + s.size();
	bool ok = true;
	for (int face = 0; ok && face < (cubo ? 6 : 1); ++face) {
		GLenum faceTgt = cubo ? (GL_TEXTURE_CUBE_MAP_POSITIVE_X + face) : GL_TEXTURE_2D;
		for (int m = 0; ok && m < M; ++m) {
			const int w = std::max(1, W >> m), al = std::max(1, H >> m);
			const size_t sz = cc ? (size_t)std::max(1, (w + 3) / 4) * (size_t)std::max(1, (al + 3) / 4) * (size_t)blk
			                     : (size_t)w * (size_t)al * 4u;
			if (p + sz > fin) { ok = false; break; }
			if (isDxt1 || isDxt5) {
				g_gl.CompressedTexImage2D(faceTgt, m, isDxt1 ? GL_COMPRESSED_RGBA_S3TC_DXT1_EXT : GL_COMPRESSED_RGBA_S3TC_DXT5_EXT,
				                          w, al, 0, (GLsizei)sz, p);
			} else if (cc == 0) {
				g_gl.TexImage2D(faceTgt, m, GL_RGBA8, w, al, 0, GL_BGRA, GL_UNSIGNED_BYTE, p);
			} else {
				ok = false; break;
			}
			p += sz;
		}
	}
	g_gl.BindTexture(target, 0);
	if (!ok) { g_gl.DeleteTextures(1, &tex); return 0; }
	return tex;
}

static bool decodeBustCpu(BustSlot& q, bool alt) {
	char f[96];
	int w = 0, h = 0, mw = 0, mh = 0, c = 0;
	snprintf(f, sizeof(f), "sf2hd/versus/busto-%02d-%c.jpg", q.ch, alt ? 'a' : 'n');
	std::string fa = Sf2hdResolvePath(f);
	unsigned char* a = stbi_load(fa.c_str(), &w, &h, &c, 4);
	snprintf(f, sizeof(f), "sf2hd/versus/busto-%02d-m.png", q.ch);
	std::string fm = Sf2hdResolvePath(f);
	unsigned char* m = a ? stbi_load(fm.c_str(), &mw, &mh, &c, 3) : nullptr;
	const bool ok = a && m && mw == w && mh == h && w >= 64 && h >= 64 && w <= 2048 && h <= 2048;
	if (ok) {
		q.origW = w; q.origH = h;
		// Downscale 2x on CPU with alpha-weighted box filter (crisp at Switch 720p/1080p, 1/4 VRAM, 10x faster than DXT5!)
		const int w2 = (w + 1) / 2, h2 = (h + 1) / 2;
		q.tw = w2; q.th = h2;
		q.rgba.resize((size_t)w2 * (size_t)h2 * 4u);
		for (int y = 0; y < h2; ++y) {
			for (int x = 0; x < w2; ++x) {
				int sr = 0, sg = 0, sb = 0, sa = 0, n = 0;
				for (int j = 0; j < 4; ++j) {
					int sy = std::min(h - 1, y * 2 + (j >> 1));
					int sx = std::min(w - 1, x * 2 + (j & 1));
					const size_t idx = (size_t)sy * (size_t)w + (size_t)sx;
					const int al = m[idx * 3];
					const int k = al + 1;
					sr += a[idx * 4 + 0] * k;
					sg += a[idx * 4 + 1] * k;
					sb += a[idx * 4 + 2] * k;
					sa += al;
					n += k;
				}
				uint8_t* o = &q.rgba[((size_t)y * (size_t)w2 + (size_t)x) * 4u];
				o[0] = (uint8_t)(sr / n);
				o[1] = (uint8_t)(sg / n);
				o[2] = (uint8_t)(sb / n);
				o[3] = (uint8_t)((sa + 2) / 4);
			}
		}
		// 1/8-res blurred silhouette dark halo (matches PC sf2hd_elige_draw.h exactly)
		const int hw = ((w + 3) & ~3) / 8 + 13, hh = ((h + 3) & ~3) / 8 + 13;
		q.hw = hw; q.hh = hh;
		std::vector<float> A((size_t)hw * (size_t)hh, 0.0f), B(A);
		for (int y = 0; y < h; ++y)
			for (int x = 0; x < w; ++x)
				A[(size_t)(y / 8 + 6) * (size_t)hw + (size_t)(x / 8 + 6)] += (float)m[((size_t)y * (size_t)w + (size_t)x) * 3] / 64.0f;
		for (int pass = 0; pass < 6; ++pass) {
			const int dx = (pass & 1) ? hw : 1;
			for (int y = 0; y < hh; ++y) {
				for (int x = 0; x < hw; ++x) {
					float s = 0.0f;
					for (int k = -2; k <= 2; ++k) {
						int u = (pass & 1) ? (y + k) : (x + k);
						if (u >= 0 && u < ((pass & 1) ? hh : hw)) s += A[(size_t)y * (size_t)hw + (size_t)x + (ptrdiff_t)k * dx];
					}
					B[(size_t)y * (size_t)hw + (size_t)x] = s * 0.2f;
				}
			}
			A.swap(B);
		}
		q.haloRgba.resize(A.size() * 4u);
		for (size_t i = 0; i < A.size(); ++i) {
			q.haloRgba[i * 4 + 0] = 255;
			q.haloRgba[i * 4 + 1] = 255;
			q.haloRgba[i * 4 + 2] = 255;
			q.haloRgba[i * 4 + 3] = (uint8_t)std::min(255.0f, A[i] * 0.42f + 0.5f);
		}
	}
	if (a) stbi_image_free(a);
	if (m) stbi_image_free(m);
	return ok;
}

static GLuint uploadRgbaTex(const uint8_t* data, int w, int h, bool genMips) {
	GLuint tex = 0;
	g_gl.GenTextures(1, &tex);
	g_gl.ActiveTexture(GL_TEXTURE0);
	g_gl.BindTexture(GL_TEXTURE_2D, tex);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, genMips ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	g_gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	if (genMips) g_gl.GenerateMipmap(GL_TEXTURE_2D);
	g_gl.BindTexture(GL_TEXTURE_2D, 0);
	return tex;
}

static void loaderThreadFunc() {
#ifdef __SWITCH__
	svcSetThreadCoreMask(CUR_THREAD_HANDLE, 2, 1u << 2);
#endif
	// 1) Read Globe DDS + avion.bin
	if (g_glb.globeSt.load() == 1) {
		static const char* const kNames[T_N] = { "tierra-color", "tierra-datos", "nubes", "ruido", "hoja", "avion" };
		bool ok = true;
		for (int i = 0; ok && i < T_N && !g_glb.stopThread.load(); ++i) {
			std::string p = std::string("sf2hd/globo/") + kNames[i] + ".dds";
			ok = readWholeFile(p, g_glb.rawDds[i]) && g_glb.rawDds[i].size() >= 128 && memcmp(g_glb.rawDds[i].data(), "DDS ", 4) == 0;
		}
		if (ok && !g_glb.stopThread.load()) {
			ok = readWholeFile("sf2hd/globo/avion.bin", g_glb.rawMalla) && g_glb.rawMalla.size() >= 16 && memcmp(g_glb.rawMalla.data(), "AVN1", 4) == 0;
		}
		g_glb.globeSt.store((ok && !g_glb.stopThread.load()) ? 2 : 4);
	}

	// 2) Read Honeycomb colmena.dds
	if (g_glb.colmenaSt.load() == 1 && !g_glb.stopThread.load()) {
		bool ok = readWholeFile("sf2hd/seleccion/colmena.dds", g_glb.rawColmena) &&
		          g_glb.rawColmena.size() >= 128 && memcmp(g_glb.rawColmena.data(), "DDS ", 4) == 0;
		char f[96];
		for (int i = 0; ok && i < 12; ++i) {
			for (int k = 0; ok && k < 3; ++k) {
				snprintf(f, sizeof(f), "sf2hd/versus/busto-%02d-%s", i, k == 0 ? "n.jpg" : k == 1 ? "a.jpg" : "m.png");
				ok = fileExists(f);
			}
		}
		g_glb.colmenaSt.store(ok ? 2 : 4);
	}

	// 3) Decode VERSUS busts prioritized by active P1/P2 cursors + alt costumes
	while (!g_glb.stopThread.load() && g_glb.colmenaSt.load() >= 2 && g_glb.colmenaSt.load() != 4) {
		int k = g_glb.bust[12].st.load() == 1 ? 12 : (g_glb.bust[13].st.load() == 1 ? 13 : -1);
		for (int j = 0; j < 2 && k < 0; ++j) {
			int c = g_glb.wantChar[j].load();
			if (c >= 0 && c < 12 && g_glb.bust[c].st.load() == 1) k = c;
		}
		for (int i = 0; i < 12 && k < 0; ++i) {
			if (g_glb.bust[i].st.load() == 1) k = i;
		}
		if (k < 0) break;
		bool ok = decodeBustCpu(g_glb.bust[k], k >= 12);
		g_glb.bust[k].st.store(ok ? 2 : 4);
	}
	g_glb.threadDone.store(true);
}

static void joinLoader() {
	g_glb.stopThread.store(true);
	if (g_glb.loaderThr.joinable()) g_glb.loaderThr.join();
	g_glb.stopThread.store(false);
	g_glb.threadDone.store(false);
}

static void releaseDynamicAssets() {
	joinLoader();
	Sf2hdGloboReady(0);
	for (int i = 0; i < T_N; ++i) {
		if (g_glb.tex[i]) { g_gl.DeleteTextures(1, &g_glb.tex[i]); g_glb.tex[i] = 0; }
		std::string().swap(g_glb.rawDds[i]);
	}
	std::string().swap(g_glb.rawMalla);
	if (g_glb.texColmena) { g_gl.DeleteTextures(1, &g_glb.texColmena); g_glb.texColmena = 0; }
	std::string().swap(g_glb.rawColmena);
	if (g_glb.vboAv) { g_gl.DeleteBuffers(1, &g_glb.vboAv); g_glb.vboAv = 0; }
	if (g_glb.iboAv) { g_gl.DeleteBuffers(1, &g_glb.iboAv); g_glb.iboAv = 0; }
	g_glb.nv = g_glb.ni = 0;
	for (int i = 0; i < 14; ++i) {
		auto& b = g_glb.bust[i];
		if (b.tex) { g_gl.DeleteTextures(1, &b.tex); b.tex = 0; }
		if (b.texHalo) { g_gl.DeleteTextures(1, &b.texHalo); b.texHalo = 0; }
		std::vector<uint8_t>().swap(b.rgba);
		std::vector<uint8_t>().swap(b.haloRgba);
		b.st.store(0);
		b.ch = -1;
	}
	if (g_glb.globeSt.load() != 4) g_glb.globeSt.store(0);
	if (g_glb.colmenaSt.load() != 4) g_glb.colmenaSt.store(0);
	g_glb.uploadStep = 0;
	g_glb.idleFrames = 0;
	g_colmenaShown = 0;
}

// =========================================================================
// Drawing Helpers (OpenGL 4.5 Port of sf2hd_globo_draw.h + sf2hd_elige_draw.h)
// =========================================================================
static inline Col4 mkCol(float r, float g, float b, float a) {
	return { fsat(r), fsat(g), fsat(b), fsat(a) };
}
static inline void pushVert(Pt p, Col4 c, float u, float v) {
	g_glb.verts.push_back({ p.x, p.y, p.z, p.w, c.r, c.g, c.b, c.a, u, v });
}
static void drawStrip(int progIdx) {
	const size_t n = g_glb.verts.size();
	if (n >= 3) {
		const GlbProg& pr = g_glb.prog[progIdx];
		g_gl.UseProgram(pr.prog);
		if (pr.uC >= 0) g_gl.Uniform4fv(pr.uC, progIdx == P_SEL ? 9 : 8, &g_glb.uC[0][0]);
		const int slot = g_glb.dibRing;
		g_gl.BindVertexArray(g_glb.vaoDib[slot]);
		g_gl.BindBuffer(GL_ARRAY_BUFFER, g_glb.vboDib[slot]);
		if (g_glb.dibOffset + n <= GloboState::kDibCap) {
			g_gl.BufferSubData(GL_ARRAY_BUFFER, (ptrdiff_t)(g_glb.dibOffset * sizeof(Vert)),
			                   (ptrdiff_t)(n * sizeof(Vert)), g_glb.verts.data());
			g_gl.DrawArrays(GL_TRIANGLE_STRIP, (GLint)g_glb.dibOffset, (GLsizei)n);
			g_glb.dibOffset += n;
		} else {
			// Fallback if a single frame ever exceeds 16384 verts: orphan current slot
			g_gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(GloboState::kDibCap * sizeof(Vert)), nullptr, GL_STREAM_DRAW);
			const size_t drawN = std::min(n, GloboState::kDibCap);
			g_gl.BufferSubData(GL_ARRAY_BUFFER, 0, (ptrdiff_t)(drawN * sizeof(Vert)), g_glb.verts.data());
			g_gl.DrawArrays(GL_TRIANGLE_STRIP, 0, (GLsizei)drawN);
			g_glb.dibOffset = drawN;
		}
	}
	g_glb.verts.clear();
}
static void drawQuad3D(V3 c, V3 x, V3 y, const float* h, Col4 t, int ps) {
	float u0 = 0, v0 = 0, u1 = 1, v1 = 1;
	if (h) { u0 = h[0] / HW; v0 = h[1] / HH; u1 = u0 + h[2] / HW; v1 = v0 + h[3] / HH; }
	const Camara& k = g_glb.k;
	pushVert(proyecta(k, c - x + y), t, u0, v0);
	pushVert(proyecta(k, c + x + y), t, u1, v0);
	pushVert(proyecta(k, c - x - y), t, u0, v1);
	pushVert(proyecta(k, c + x - y), t, u1, v1);
	drawStrip(ps);
}
static void drawPlano(float cx, float cy, float alto, const float* h, Col4 t, int W, int H) {
	float hy = alto, hx = alto * h[2] / h[3] * (float)H / (float)W;
	float x = cx, y = 1.0f - 2.0f * cy;
	float u0 = h[0] / HW, v0 = h[1] / HH, u1 = u0 + h[2] / HW, v1 = v0 + h[3] / HH;
	pushVert({ x - hx, y + hy, 0.5f, 1.0f }, t, u0, v0);
	pushVert({ x + hx, y + hy, 0.5f, 1.0f }, t, u1, v0);
	pushVert({ x - hx, y - hy, 0.5f, 1.0f }, t, u0, v1);
	pushVert({ x + hx, y - hy, 0.5f, 1.0f }, t, u1, v1);
	drawStrip(P_DIBUJO);
}
static float visiblePt(const Camara& k, V3 p) { return fsat((vdot(vuni(p), k.c) - 0.13f) * 9.0f); }

static void drawBandera(int i, float luz, float grande, float c, bool vencido, const float* rot1, const float* rot2) {
	const Camara& k = g_glb.k; const V3 D = lugar(i);
	float ve = visiblePt(k, D); if (ve <= 0.0f) return;
	const float e = frebote(luz), alto = fmezcla(0.108f, grande, e), an = alto * 0.90f, al = an * 216.0f / 344.0f * 1.02f;
	const float br = fmezcla(0.60f, 1.0f, fsat(luz * 1.5f));
	const V3 up = vuni(D * 0.28f + k.u), x = vuni(k.r + k.c * 0.10f), z = vcruz(up, x), pie = D * 1.002f;
	{
		Pt a = proyecta(k, pie + up * (alto + 0.02f)), b = proyecta(k, pie + up * alto + x * an);
		float y = (1.0f - a.y / a.w) * 0.5f;
		float x0 = a.x / a.w * k.tx / k.ty * 0.5f, x1 = b.x / b.w * k.tx / k.ty * 0.5f;
		ve *= 1.0f - (1.0f - fsuave(0.082f, 0.108f, y)) * fsuave(-0.200f, -0.172f, x1) * (1.0f - fsuave(0.172f, 0.200f, x0));
		if (ve <= 0.0f) return;
	}
	if (luz > 0.02f) {
		for (int j = 0; j < 2; ++j) {
			float q = fmodf(c + j * 27.0f, 54.0f) / 54.0f, R = (0.02f + alto * 0.62f * q) * e;
			drawQuad3D(D * 1.004f, vtangente(k.r, D) * R, vtangente(k.u, D) * R, H_ARO, mkCol(1.0f, 0.86f, 0.35f, (1.0f - q) * 0.95f * fsat(luz * 2.0f) * ve), P_DIBUJO);
		}
	}
	drawQuad3D(pie + up * (alto * 0.5f), k.r * (0.0042f + 0.012f * alto), up * (alto * 0.5f), H_ASTA, mkCol(br, br, br, ve), P_DIBUJO);
	const float* b = kBandera[kLugar[i].pais];
	const int N = luz > 0.02f ? 18 : 1, F = luz > 0.02f ? 3 : 1;
	const float pu = 2.0f / 344.0f, pv = 2.0f / 216.0f;
	for (int f = 0; f < F; ++f) {
		if (f > 0) g_glb.verts.push_back(g_glb.verts.back()); // degenerate join from prev row
		for (int n = 0; n <= N; ++n) {
			for (int j = 0; j < 2; ++j) {
				float u = -pu + (1.0f + 2.0f * pu) * n / N;
				float v = -pv + (1.0f + 2.0f * pv) * (f + j) / F;
				float w = u * 5.2f - c * 0.155f + v * 0.7f;
				float am = an * 0.075f * powf(fsat(u), 0.8f) * fsat(luz);
				float s = cosf(w) * fsat(u * 2.2f) * fsat(luz);
				V3 p = pie + up * (alto * 0.985f - v * al) + x * (0.002f + u * an) + (up * 0.55f - z * 0.6f) * (sinf(w) * am);
				float q = (0.92f + 0.13f * s) * br;
				pushVert(proyecta(k, p), mkCol(q, q, q, ve), (b[0] + u * b[2]) / HW, (b[1] + v * b[3]) / HH);
				if (f > 0 && n == 0 && j == 0) g_glb.verts.push_back(g_glb.verts.back()); // degenerate join into new row
			}
		}
	}
	drawStrip(P_DIBUJO);
	drawQuad3D(pie + up * (alto + 0.004f), k.r * (0.006f + 0.022f * alto), k.u * (0.006f + 0.022f * alto), H_BOLA, mkCol(br, br, br, ve), P_DIBUJO);
	if (vencido) {
		float t = 0.040f + 0.14f * alto;
		drawQuad3D(pie + up * (alto * 0.985f - al * 0.5f) + x * (an * 0.5f), k.r * t, k.u * t, H_ASPA, mkCol(1, 1, 1, ve), P_DIBUJO);
	}
	Pt al2 = proyecta(k, pie + up * (alto + 0.07f));
	float th = 0.052f, vt = ve * fsat(((1.0f - al2.y / al2.w) * 0.5f - 0.095f) * 30.0f);
	float tx = 0.006f;
	for (int r = 0; r < 2; ++r) {
		const float* h = r ? rot2 : rot1; if (!h) continue;
		float w = th * h[2] / h[3];
		drawQuad3D(pie + up * (alto + 0.020f + th) + x * (tx + w), k.r * w, k.u * th, h, mkCol(1, 1, 1, fsat(luz * 2.0f - 1.0f) * vt), P_DIBUJO);
		tx += w * 2.0f + 0.01f;
	}
}

static void drawAvion(float c, int x0v, int y0v, int W, int H) {
	const Camara& k = g_glb.k; const Viaje& r = g_glb.viaje; const Base& b = g_glb.e.b;
	const Pose a = avionPose(r, c, b); const float T = a.tam;

	// Engine contrails
	static const V3 mot[2] = { { 0.02f, -0.062f, 0.162f }, { 0.02f, -0.062f, -0.162f } };
	const int K = 40;
	const float pe = 1.15f * facota(g_glb.e.u, 1.0f, 3.0f), br = facota(1.0f + (g_glb.e.u - 1.0f) * 0.12f, 1.0f, 1.4f);
	for (int m = 0; m < 2; ++m) {
		V3 ant{}, pts[K + 1];
		for (int j = 0; j <= K; ++j) {
			Pose q = avionPose(r, c - j * pe, b); V3 l = mot[m] * q.tam;
			pts[j] = q.p + q.f * l.x + q.u * l.y + q.r * l.z;
		}
		float lon = 0.0f;
		for (int j = 0; j <= K; ++j) {
			V3 t = vuni(pts[std::max(j - 1, 0)] - pts[std::min(j + 1, K)]), lado = vuni(vcruz(t, k.c));
			float e = (float)j / (float)K;
			float w = (0.010f + 0.055f * powf(e, 0.75f)) * T * br;
			float al = 0.80f * br * fsat(j * 0.5f) * (1.0f - e) * (1.0f - e * 0.3f) * visiblePt(k, pts[j]) * fsat((c - j * pe - r.sale) * 0.2f);
			if (j) lon += vlargo(pts[j] - ant); ant = pts[j];
			Col4 z = mkCol(1.0f, 0.96f, 0.88f, al);
			pushVert(proyecta(k, pts[j] - lado * w), z, 0.0f, lon * 2.2f + m * 0.31f);
			pushVert(proyecta(k, pts[j] + lado * w), z, 1.0f, lon * 2.2f + m * 0.31f);
		}
		drawStrip(P_ESTELA);
	}

	// Render 3D jet into supersampled offscreen FBO (1.6x) with depth buffer, then composite cleanly
	if (!g_glb.vboAv || !g_glb.iboAv || g_glb.ni <= 0) return;
	float bx0 = 1e9f, by0 = 1e9f, bx1 = -1e9f, by1 = -1e9f;
	for (int i = 0; i < 8; ++i) {
		V3 l = { (i & 1 ? 0.492f : -0.525f) * T, (i & 2 ? 0.258f : -0.096f) * T, (i & 4 ? 0.48f : -0.48f) * T };
		Pt p = proyecta(k, a.p + a.f * l.x + a.u * l.y + a.r * l.z);
		p.x /= p.w; p.y /= p.w;
		bx0 = fmenor(bx0, p.x); bx1 = fmayor(bx1, p.x); by0 = fmenor(by0, p.y); by1 = fmayor(by1, p.y);
	}
	const int px0 = (int)floorf((bx0 * 0.5f + 0.5f) * W) - 1, px1 = (int)ceilf((bx1 * 0.5f + 0.5f) * W) + 1;
	const int py0 = (int)floorf((0.5f - by1 * 0.5f) * H) - 1, py1 = (int)ceilf((0.5f - by0 * 0.5f) * H) + 1;
	if (px1 <= 0 || py1 <= 0 || px0 >= W || py0 >= H || px1 <= px0 || py1 <= py0) return;
	const float ss = fmenor(1.6f, fmenor((float)RTW / (px1 - px0), (float)RTH / (py1 - py0)));
	const int rw = std::max(1, std::min(RTW, (int)((px1 - px0) * ss)));
	const int rh = std::max(1, std::min(RTH, (int)((py1 - py0) * ss)));
	const float cx = (float)(px0 + px1) / W - 1.0f, cy = 1.0f - (float)(py0 + py1) / H;
	const float sx = (float)W / (px1 - px0), sy = (float)H / (py1 - py0);
	const float w0 = vdot(a.p - k.o, k.f), cerca = w0 - T, lejos = w0 + T;
	const V3 ej[4] = { a.f * T, a.u * T, a.r * T, a.p - k.o };
	float M[7][4];
	for (int i = 0; i < 4; ++i) {
		float Z = vdot(ej[i], k.f), X = vdot(ej[i], k.r) / k.tx, Y = vdot(ej[i], k.u) / k.ty + k.oy * Z;
		M[0][i] = (X - cx * Z) * sx; M[1][i] = (Y - cy * Z) * sy;
		M[2][i] = (Z - (i == 3 ? cerca : 0.0f)) * lejos / (lejos - cerca); M[3][i] = Z;
		V3 e = (i == 3) ? a.p : ej[i]; M[4][i] = e.x; M[5][i] = e.y; M[6][i] = e.z;
	}
	float savedC7[4]; memcpy(savedC7, g_glb.uC[7], 16);
	g_glb.uC[7][0] = 0.16f; g_glb.uC[7][1] = 0.27f; g_glb.uC[7][2] = 0.42f; g_glb.uC[7][3] = 0.0f;

	g_gl.BindFramebuffer(GL_FRAMEBUFFER, g_glb.fboAv);
	g_gl.Viewport(0, 0, rw, rh);
	g_gl.Disable(GL_BLEND);
	g_gl.Enable(GL_DEPTH_TEST);
	g_gl.DepthMask(GL_TRUE);
	g_gl.DepthFunc(GL_LEQUAL);
	g_gl.ClearColor(0, 0, 0, 0);
	g_gl.ClearDepth(1.0);
	g_gl.Clear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	g_gl.ActiveTexture(GL_TEXTURE0 + 5);
	g_gl.BindTexture(GL_TEXTURE_2D, g_glb.tex[T_AVION]);
	const GlbProg& pa = g_glb.prog[P_AVION];
	g_gl.UseProgram(pa.prog);
	if (pa.uM >= 0) g_gl.Uniform4fv(pa.uM, 7, &M[0][0]);
	if (pa.uC >= 0) g_gl.Uniform4fv(pa.uC, 8, &g_glb.uC[0][0]);
	g_gl.BindVertexArray(g_glb.vaoAv);
	g_gl.DrawElements(GL_TRIANGLES, g_glb.ni, GL_UNSIGNED_SHORT, nullptr);

	memcpy(g_glb.uC[7], savedC7, 16);
	g_gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
	g_gl.Viewport(x0v, y0v, W, H);
	g_gl.Disable(GL_DEPTH_TEST);
	g_gl.DepthMask(GL_FALSE);
	g_gl.Enable(GL_BLEND);

	// Composite offscreen plane RT back onto main framebuffer (flip V because FBO NDC+1 is row rh-1!)
	g_gl.ActiveTexture(GL_TEXTURE0 + 5);
	g_gl.BindTexture(GL_TEXTURE_2D, g_glb.rtAv);
	const float U = (float)rw / RTW, V = (float)rh / RTH;
	const float nx0 = 2.0f * px0 / W - 1.0f, nx1 = 2.0f * px1 / W - 1.0f;
	const float ny0 = 1.0f - 2.0f * py0 / H, ny1 = 1.0f - 2.0f * py1 / H;
	const Col4 white = { 1, 1, 1, 1 };
	pushVert({ nx0, ny0, 0.5f, 1.0f }, white, 0, V);
	pushVert({ nx1, ny0, 0.5f, 1.0f }, white, U, V);
	pushVert({ nx0, ny1, 0.5f, 1.0f }, white, 0, 0);
	pushVert({ nx1, ny1, 0.5f, 1.0f }, white, U, 0);
	drawStrip(P_COMPONE);

	// Wingtip navigation & tail strobe lights
	static const struct { V3 l; float t; Col4 z; } kLuz[3] = {
		{ { -0.175f, 0.03f, -0.472f }, 0.045f, { 1.0f, 0.16f, 0.10f, 1.0f } },
		{ { -0.175f, 0.03f,  0.472f }, 0.045f, { 0.15f, 1.0f, 0.35f, 1.0f } },
		{ { -0.505f, 0.05f,  0.000f }, 0.110f, { 1.0f, 1.0f, 1.0f, 1.0f } }
	};
	for (int i = 0; i < 3; ++i) {
		float de = fmodf(c, 44.0f), z = 1.0f - de / 5.0f;
		if (i == 2 && z <= 0.0f) continue;
		V3 l = kLuz[i].l * T;
		drawQuad3D(a.p + a.f * l.x + a.u * l.y + a.r * l.z, k.r * (kLuz[i].t * T), k.u * (kLuz[i].t * T), nullptr,
		           i == 2 ? mkCol(z, z, z, 1.0f) : kLuz[i].z, P_LUZ);
	}
}

// --- Honeycomb Select & VERSUS Busts (sf2hd_elige_draw.h exact port) ---
struct Lienzo { float W, k; };
static inline float selX(const Lienzo& l, float x, bool justo) { x *= l.k; if (justo) x = floorf(x + 0.5f); return x / (l.W * l.k) * 2.0f - 1.0f; }
static inline float selY(const Lienzo& l, float y, bool justo) { y *= l.k; if (justo) y = floorf(y + 0.5f); return 1.0f - y / (1080.0f * l.k) * 2.0f; }
static void selRec(const Lienzo& l, float x0, float y0, float x1, float y1, const float* h, Col4 c,
                   bool justo = false, bool hasAbajo = false, Col4 abajo = {}) {
	float u0 = h[0] / SEL_ANCHO, v0 = h[1] / SEL_ALTO, u1 = (h[0] + h[2]) / SEL_ANCHO, v1 = (h[1] + h[3]) / SEL_ALTO;
	if (!hasAbajo) abajo = c;
	float a = selX(l, x0, justo), b = selX(l, x1, justo), t = selY(l, y0, justo), d = selY(l, y1, justo);
	pushVert({ a, t, 0.5f, 1.0f }, c, u0, v0);
	pushVert({ b, t, 0.5f, 1.0f }, c, u1, v0);
	pushVert({ a, d, 0.5f, 1.0f }, abajo, u0, v1);
	pushVert({ b, d, 0.5f, 1.0f }, abajo, u1, v1);
	drawStrip(P_DIBUJO);
}
static float selFunde(float x, float y, bool ancha) {
	if (ancha) return fmezcla(1.0f, 1.0f - fsuave(520.0f, 680.0f, x), fsat((y - 990.0f) / 60.0f));
	return (1.0f - fsuave(790.0f, 924.0f, y)) * fmezcla(1.0f, 1.0f - fsuave(380.0f, 470.0f, x), fsat((y - 560.0f) / 60.0f));
}
static void selMalla(const Lienzo& l, GLuint tex, float x0, float y0, float x1, float y1, float u1, float v1,
                     bool espejo, bool ancha, float r, float g, float b, float a) {
	const int N = 24;
	g_gl.ActiveTexture(GL_TEXTURE0 + 4);
	g_gl.BindTexture(GL_TEXTURE_2D, tex);
	for (int j = 0; j < N; ++j) {
		if (j > 0) g_glb.verts.push_back(g_glb.verts.back()); // degenerate join from prev row
		for (int i = 0; i <= N; ++i) {
			for (int k = 0; k < 2; ++k) {
				float u = (float)i / N, v = (float)(j + k) / N;
				float x = fmezcla(x0, x1, u), y = fmezcla(y0, y1, v);
				pushVert({ selX(l, espejo ? l.W - x : x, false), selY(l, y, false), 0.5f, 1.0f },
				         mkCol(r, g, b, a * selFunde(x, y, ancha)), u * u1, v * v1);
				if (j > 0 && i == 0 && k == 0) g_glb.verts.push_back(g_glb.verts.back()); // degenerate join into new row
			}
		}
	}
	drawStrip(P_DIBUJO);
}
static void selCapa(const Lienzo& l, float x, float y, float e, float px, const float* h,
                    float a, float color = 1.0f, float destello = 0.0f, int mitad = -1) {
	if (a <= 0.004f) return;
	g_glb.uC[8][0] = color; g_glb.uC[8][1] = 0.72f; g_glb.uC[8][2] = destello; g_glb.uC[8][3] = 0.0f;
	const float an = h[2] / px * e, al = h[3] / px * e, s = 0.02f;
	static const float cM[2][3] = { { 0.0f, 0.5f + 0.02f, 0.5f + 0.02f }, { 0.5f - 0.02f, 0.5f + 0.02f, 1.0f } };
	(void)s;
	for (int n = 0; n < 3; ++n) {
		float u = mitad < 0 ? n * 0.5f : cM[mitad][n];
		Col4 z = mkCol(1.0f, 1.0f, 1.0f, (mitad == 1 && n == 0) ? 0.0f : fsat(a));
		float X = selX(l, x + (u - 0.5f) * an, false), U = (h[0] + u * h[2]) / SEL_ANCHO;
		pushVert({ X, selY(l, y - al * 0.5f, false), 0.5f, 1.0f }, z, U, h[1] / SEL_ALTO);
		pushVert({ X, selY(l, y + al * 0.5f, false), 0.5f, 1.0f }, z, U, (h[1] + h[3]) / SEL_ALTO);
	}
	drawStrip(P_SEL);
}

static void drawHoneycomb(const Sf2hdGlobo& q, int W, int H) {
	const Lienzo l = { W * 1080.0f / (float)H, (float)H / 1080.0f };
	const bool an = l.W > 1600.0f;
	const Col4 blanco = { 1, 1, 1, 1 };

	// 1) VERSUS bust portraits + dark halos
	for (int i = 0; i < 2; ++i) if (q.human[i]) {
		const int ch = q.cursor[i];
		const BustSlot& alt = g_glb.bust[12 + i];
		const BustSlot& p = (q.alt[i] && alt.st.load() == 3 && alt.ch == ch) ? alt : g_glb.bust[ch];
		if (p.st.load() != 3 || !p.tex || !p.texHalo) continue;
		const float e = an ? 0.80f : 0.64f;
		const float x = -20.0f + fmenor(0.0f, (an ? 548.0f : 392.0f) - (SEL_FRENTE[ch] * e - 20.0f)) - SEL_APARTA[an ? 1 : 0][ch];
		const float y = (an ? 1094.0f : 924.0f) - p.origH * e;
		const int padW = (p.origW + 3) & ~3, padH = (p.origH + 3) & ~3;
		selMalla(l, p.texHalo, x - 48.0f * e, y - 48.0f * e, x + (padW + 56) * e, y + (padH + 56) * e, 1.0f, 1.0f, i != 0, an, 4.0f / 255.0f, 10.0f / 255.0f, 34.0f / 255.0f, 1.0f);
		selMalla(l, p.tex, x, y, x + p.origW * e, y + p.origH * e, 1.0f, 1.0f, i != 0, an, 1.0f, 1.0f, 1.0f, 1.0f);
	}

	// 2) Bind colmena.dds atlas + bottom darken gradient
	g_gl.ActiveTexture(GL_TEXTURE0 + 4);
	g_gl.BindTexture(GL_TEXTURE_2D, g_glb.texColmena);
	g_gl.TexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, -0.25f);
	{
		const float y0 = an ? 880.0f : 800.0f, a = an ? 0.60f : 0.80f;
		for (int i = 0; i < 12; ++i) {
			Col4 top = mkCol(2.0f / 255.0f, 6.0f / 255.0f, 26.0f / 255.0f, a * fsuave(0.0f, 12.0f, (float)i));
			Col4 bot = mkCol(2.0f / 255.0f, 6.0f / 255.0f, 26.0f / 255.0f, a * fsuave(0.0f, 12.0f, (float)(i + 1)));
			selRec(l, 0, fmezcla(y0, 1080.0f, i / 12.0f), l.W, fmezcla(y0, 1080.0f, (i + 1) / 12.0f), SEL_LISO, top, false, true, bot);
		}
	}

	// 3) 13-cell Honeycomb animation (12 fighters + ? random cell)
	int sel[2]; bool gira[2];
	for (int p = 0; p < 2; ++p) {
		gira[p] = q.pick && q.human[p] && !q.chosen[p] && g_azarGira[p];
		sel[p] = !q.human[p] ? -1 : (gira[p] ? 12 : q.cursor[p]);
	}
	int n = int(q.frame - g_glb.colCuadro);
	const bool sigue = g_glb.colViva && n >= -30 && n <= 90;
	g_glb.colCuadro = q.frame; g_glb.colViva = true;
	if (!sigue) g_glb.colUlt = 1;
	for (int p = 0; p < 2; ++p) { if (sigue && sel[p] != g_glb.colSel[p]) g_glb.colUlt = p; g_glb.colSel[p] = sel[p]; }
	for (int i = 0; i < 13; ++i) {
		float m = (sel[0] == i || sel[1] == i) ? 1.0f : 0.0f;
		if (!sigue) g_glb.colT[i] = m;
		for (int k = 0; sigue && k < n; ++k) g_glb.colT[i] += (m - g_glb.colT[i]) * 0.42f;
	}
	for (int p = 0; p < 2; ++p) {
		for (int i = 0; i < 13; ++i) {
			float& e = g_glb.colEco[p][i];
			if (!sigue) e = 0.0f;
			for (int k = 0; k < n && sigue; ++k) e *= 0.80f;
			if (gira[p] && i == q.cursor[p]) e = 1.0f;
			else if (e < 0.02f || !q.human[p]) e = 0.0f;
		}
		if (!sigue) g_glb.colFl[p] = 0.0f;
		else if (q.human[p] && q.chosen[p] && !g_glb.colCho[p]) g_glb.colFl[p] = 1.0f;
		else if (n > 0) g_glb.colFl[p] = fmayor(0.0f, g_glb.colFl[p] - n / 10.0f);
		g_glb.colCho[p] = q.chosen[p];
	}

	const float E = an ? 1.0f : 0.93f, w = 148.0f * E, h = w * 1.18f, y0 = an ? 776.0f : 786.0f;
	const float pulso = 0.84f + 0.16f * sinf(float(q.frame % 52u) / 52.0f * 6.2832f);
	float X[13], Y[13], s[13], z[13]; int orden[13];
	for (int i = 0; i < 13; ++i) {
		float c = SEL_CELDA[i][0], f = SEL_CELDA[i][1], eco = fmayor(g_glb.colEco[0][i], g_glb.colEco[1][i]);
		X[i] = l.W * 0.5f + (c - (f > 0.0f ? 2.0f : 2.5f)) * (w + 8.0f);
		Y[i] = y0 + f * (h * 0.75f + 8.0f);
		s[i] = fmayor(g_glb.colT[i], 0.4f * eco);
		z[i] = s[i] + (sel[g_glb.colUlt] == i ? 4.0f : (sel[1 - g_glb.colUlt] == i ? 2.0f : 0.0f));
		int j = i; while (j > 0 && z[i] < z[orden[j - 1]]) { orden[j] = orden[j - 1]; --j; } orden[j] = i;
	}
	for (int i = 0; i < 13; ++i) selCapa(l, X[i], Y[i] + 7.0f * E, E * (1.0f + (SEL_CRECE - 1.0f) * s[i]), 0.5f, SEL_SOMBRA, 1.0f);
	for (int o = 0; o < 13; ++o) {
		int i = orden[o];
		float e = E * (1.0f + (SEL_CRECE - 1.0f) * s[i]), eg = e / SEL_CRECE;
		float vivo = (i < 12 && ((q.beaten >> i) & 1u)) ? 0.0f : 1.0f;
		float luz = 0.0f, fl = 0.0f;
		float a[2] = { sel[0] == i ? 1.0f : g_glb.colEco[0][i], sel[1] == i ? 1.0f : g_glb.colEco[1][i] };
		int pr = a[1] > a[0] ? 1 : 0; int mi[2] = { -1, -1 };
		if (a[0] >= 1.0f && a[1] >= 1.0f) { mi[0] = 0; mi[1] = 1; }
		else if (a[0] > 0.0f && a[1] > 0.0f) mi[1 - pr] = 1 - pr;
		for (int k = 0; k < 2; ++k) {
			int p = k ? 1 - pr : pr; bool mia = sel[p] == i; float f = mia ? g_glb.colFl[p] : 0.0f;
			luz = fmayor(luz, mia ? fmayor(0.55f, g_glb.colT[i]) : 0.85f * a[p]); fl = fmayor(fl, f);
			selCapa(l, X[i], Y[i], eg * (1.0f + 0.10f * f), 0.5f, SEL_HALO[p], a[p] * (mia && !q.chosen[p] && q.pick ? pulso : 1.0f), 1.0f, 0.6f * f, mi[p]);
		}
		luz = fmayor(luz, g_glb.colT[i]);
		selCapa(l, X[i], Y[i], e, SEL_PX, SEL_REPOSO[i], 1.0f, vivo);
		for (int k = 0; k < 2; ++k) {
			int p = k ? 1 - pr : pr;
			selCapa(l, X[i], Y[i], eg, SEL_PX, SEL_ARO[p], a[p], 1.0f, 0.8f * (sel[p] == i ? g_glb.colFl[p] : 0.0f), mi[p]);
		}
		selCapa(l, X[i], Y[i], eg, SEL_PX, SEL_ELEGIDA[i], luz, vivo, 0.85f * fl * fl);
	}
	for (int p = 0; p < 2; ++p) {
		if (sel[p] >= 0) selCapa(l, X[sel[p]] + (sel[0] == sel[1] ? (p ? 0.27f : -0.27f) * w : 0.0f), Y[sel[p]] + h * 0.57f, E, 2.0f, SEL_ROTULO[p], 1.0f);
	}

	g_colmenaShown = 1;
	g_colmenaFrame = q.frame;

	// 4) 1P / 2P labels + Fighter names at bottom corners
	for (int i = 0; i < 2; ++i) if (q.human[i]) {
		const float mar = an ? 34.0f : 24.0f, y = an ? 1046.0f : 1040.0f, al = an ? 74.0f : 62.0f, u = al * 0.78f / 88.0f;
		const float* hn = SEL_NOMBRE[q.cursor[i]], *hr = SEL_ROTULO[i];
		float nw = al * hn[2] / hn[3] * 0.7778f, rw = hr[2] * u;
		float x  = i ? l.W - mar - nw : mar;
		float x2 = i ? l.W - mar - rw + 24.0f * u : mar - 24.0f * u;
		float y2 = y - al - 6.0f + 24.0f * u;
		selRec(l, x, y - al, x + nw, y, hn, blanco);
		if (q.pick) selRec(l, x2, y2 - hr[3] * u, x2 + rw, y2, hr, blanco);
	}

	g_gl.TexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, 0.0f);
	g_gl.ActiveTexture(GL_TEXTURE0 + 4);
	g_gl.BindTexture(GL_TEXTURE_2D, g_glb.tex[T_HOJA]);
}

// =========================================================================
// Random Fighter (?) Input Logic (Exact Port of sf2hd_azar.h)
// =========================================================================
static inline uint8_t azRam8(uint32_t a) { return CpsRamFF ? CpsRamFF[(a & 0xFFFFu) ^ 1u] : 0; }
static inline uint16_t azRam16(uint32_t a) { return (uint16_t)((azRam8(a) << 8) | azRam8(a + 1)); }

enum { AZ_U = 1, AZ_D = 2, AZ_L = 4, AZ_R = 8, AZ_BOTON = 0x7f0, AZ_PULSA = 1, AZ_CICLO = 3 };
struct SfAzar { int gira = 0, libre = 0, calla = 0, cuenta = 0, dir = 0, pausa = 0, antes = 0; };
static SfAzar g_az[2];
static const uint8_t AZ_COL[12]  = { 0, 1, 2, 3, 0, 1, 2, 3, 5, 4, 4, 5 };
static const uint8_t AZ_FILA[12] = { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0 };

static bool azElige(int p) {
	if (!g_colmenaShown || nCurrentFrame - g_colmenaFrame > 30u || !CpsRamFF || azRam8(0xff82d6)) return false;
	const int r = azRam16(0xff8004), q = p * 0x300;
	if (azRam16(0xff8000) != 2 || !(r == 0 || (r == 12 && azRam16(0xff8008) == 6)) || azRam16(0xffdd9e) != 0x200) return false;
	return azRam8(0xff864c + q) && !azRam8(0xff866a + q) && !azRam8(0xff864d + q);
}
static unsigned azRandom() {
	static unsigned s = 0x9E3779B9u;
#ifdef __SWITCH__
	s ^= (unsigned)armGetSystemTick() * 2654435761u;
#else
	s ^= nCurrentFrame * 2654435761u;
#endif
	if (!s) s = 0x9E3779B9u;
	s ^= s << 13; s ^= s >> 17; s ^= s << 5;
	return s >> 8;
}
static void azSeat(int p) {
	// P1 = CpsInp001 + CpsInp177[0..2] + CpsInp018[4]; P2 = CpsInp000 + CpsInp177[4..6] + CpsInp018[5]
	unsigned char* in[11] = {
		p == 0 ? &CpsInp001[3] : &CpsInp000[3], // Up
		p == 0 ? &CpsInp001[2] : &CpsInp000[2], // Down
		p == 0 ? &CpsInp001[1] : &CpsInp000[1], // Left
		p == 0 ? &CpsInp001[0] : &CpsInp000[0], // Right
		p == 0 ? &CpsInp001[4] : &CpsInp000[4], // LP
		p == 0 ? &CpsInp001[5] : &CpsInp000[5], // MP
		p == 0 ? &CpsInp001[6] : &CpsInp000[6], // HP
		p == 0 ? &CpsInp177[0] : &CpsInp177[4], // LK
		p == 0 ? &CpsInp177[1] : &CpsInp177[5], // MK
		p == 0 ? &CpsInp177[2] : &CpsInp177[6], // HK
		p == 0 ? &CpsInp018[4] : &CpsInp018[5], // Start
	};
	SfAzar& a = g_az[p];
	int hay = 0; for (int k = 0; k < 11; ++k) if (*in[k]) hay |= (1 << k);
	const int nuevo = hay & ~a.antes, dir = hay & 15;
	int sale = dir; a.antes = hay;
	if (!azElige(p)) { a.gira = a.calla = 0; }
	else if (a.gira) {
		sale = 0; if (!dir) a.libre = 1;
		if (nuevo & AZ_BOTON) a.pausa = 8;
		else if (a.pausa > 0) a.pausa--;
		else if (a.libre && dir) { a.gira = 0; a.calla = 1; }
		else {
			if (++a.cuenta >= AZ_CICLO) {
				a.cuenta = 0;
				const int cur = azRam8(0xff864f + p * 0x300) % 12;
				const int op[3] = { AZ_L, AZ_R, AZ_FILA[cur] ? AZ_U : AZ_D };
				const int no = (a.dir == AZ_L) ? AZ_R : (a.dir == AZ_R) ? AZ_L : (a.dir ? op[2] : 0);
				int v[3], nv = 0; for (int k = 0; k < 3; ++k) if (op[k] != no) v[nv++] = op[k];
				a.dir = v[azRandom() % (unsigned)nv];
			}
			if (a.cuenta < AZ_PULSA) sale = a.dir;
		}
	} else if (a.calla) {
		sale = 0; if (!dir) a.calla = 0;
	} else if ((nuevo & (AZ_L | AZ_R)) && !(dir & AZ_U)) {
		const int c = azRam8(0xff864f + p * 0x300);
		if ((c == 4 && (nuevo & AZ_L)) || (c == 8 && (nuevo & AZ_R))) {
			sale = 0; a.gira = 1; a.libre = a.pausa = a.dir = 0; a.cuenta = AZ_CICLO - 3;
		}
	}
	g_azarGira[p] = a.gira;
	if (sale != dir) {
		for (int k = 0; k < 4; ++k) *in[k] = (unsigned char)((sale >> k) & 1);
	}
}

} // namespace

// =========================================================================
// Public API
// =========================================================================
bool Sf2hdGloboInit() {
	if (g_glb.inited) return g_glb.shadersOk;
	if (!g_gl.load()) return false;
	g_glb.inited = true;
	g_glb.wantChar[0].store(-1);
	g_glb.wantChar[1].store(-1);

	g_gl.Enable(GL_TEXTURE_CUBE_MAP_SEAMLESS);

	// Compile & cache all 8 Globe + Honeycomb programs (fast, ~80 ms first run, <2 ms cached)
	bool ok = true;
	ok = ok && buildProg("tierra",  kRayoVS,   kTierraPS,  g_glb.prog[P_TIERRA]);
	ok = ok && buildProg("avion",   kAvionVS,  kAvionPS,   g_glb.prog[P_AVION]);
	ok = ok && buildProg("compone", kDibujoVS, kComponePS, g_glb.prog[P_COMPONE]);
	ok = ok && buildProg("dibujo",  kDibujoVS, kDibujoPS,  g_glb.prog[P_DIBUJO]);
	ok = ok && buildProg("luz",     kDibujoVS, kLuzPS,     g_glb.prog[P_LUZ]);
	ok = ok && buildProg("estela",  kDibujoVS, kEstelaPS,  g_glb.prog[P_ESTELA]);
	ok = ok && buildProg("ruta",    kDibujoVS, kRutaPS,    g_glb.prog[P_RUTA]);
	ok = ok && buildProg("sel",     kDibujoVS, kSelPS,     g_glb.prog[P_SEL]);
	if (!ok) {
		printf("[GLOBO] Shader init failed!\n");
		return false;
	}

	// Rayo VAO/VBO (4 verts * 7 floats)
	g_gl.GenVertexArrays(1, &g_glb.vaoRay);
	g_gl.GenBuffers(1, &g_glb.vboRay);
	g_gl.BindVertexArray(g_glb.vaoRay);
	g_gl.BindBuffer(GL_ARRAY_BUFFER, g_glb.vboRay);
	g_gl.EnableVertexAttribArray(0); g_gl.VertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 28, (void*)0);
	g_gl.EnableVertexAttribArray(1); g_gl.VertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 28, (void*)16);

	// Dibujo/Honeycomb 4-slot streaming VAO/VBO ring (Vert: 10 floats, zero per-draw reallocation)
	g_gl.GenVertexArrays(GloboState::kDibRing, g_glb.vaoDib);
	g_gl.GenBuffers(GloboState::kDibRing, g_glb.vboDib);
	for (int i = 0; i < GloboState::kDibRing; ++i) {
		g_gl.BindVertexArray(g_glb.vaoDib[i]);
		g_gl.BindBuffer(GL_ARRAY_BUFFER, g_glb.vboDib[i]);
		g_gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(GloboState::kDibCap * sizeof(Vert)), nullptr, GL_STREAM_DRAW);
		g_gl.EnableVertexAttribArray(0); g_gl.VertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(Vert), (void*)0);
		g_gl.EnableVertexAttribArray(1); g_gl.VertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vert), (void*)16);
		g_gl.EnableVertexAttribArray(2); g_gl.VertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vert), (void*)32);
	}

	// Avion VAO (bound when mesh uploads)
	g_gl.GenVertexArrays(1, &g_glb.vaoAv);
	g_gl.BindVertexArray(0);

	// Supersampled offscreen FBO for 3D jet
	g_gl.GenFramebuffers(1, &g_glb.fboAv);
	g_gl.GenTextures(1, &g_glb.rtAv);
	g_gl.ActiveTexture(GL_TEXTURE0);
	g_gl.BindTexture(GL_TEXTURE_2D, g_glb.rtAv);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	g_gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, RTW, RTH, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
	g_gl.GenRenderbuffers(1, &g_glb.rbDepth);
	g_gl.BindRenderbuffer(GL_RENDERBUFFER, g_glb.rbDepth);
	g_gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, RTW, RTH);
	g_gl.BindFramebuffer(GL_FRAMEBUFFER, g_glb.fboAv);
	g_gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_glb.rtAv, 0);
	g_gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, g_glb.rbDepth);
	g_gl.BindFramebuffer(GL_FRAMEBUFFER, 0);

	g_glb.shadersOk = true;
	printf("[GLOBO] OpenGL 4.5 3D Earth Globe + v1.0.6 Honeycomb initialized!\n");
	return true;
}

void Sf2hdGloboShutdown() {
	if (!g_glb.inited) return;
	releaseDynamicAssets();
	for (int i = 0; i < P_N; ++i) {
		if (g_glb.prog[i].prog) { g_gl.DeleteProgram(g_glb.prog[i].prog); g_glb.prog[i].prog = 0; }
	}
	if (g_glb.vaoRay) { g_gl.DeleteVertexArrays(1, &g_glb.vaoRay); g_glb.vaoRay = 0; }
	if (g_glb.vboRay) { g_gl.DeleteBuffers(1, &g_glb.vboRay); g_glb.vboRay = 0; }
	if (g_glb.vaoDib[0]) { g_gl.DeleteVertexArrays(GloboState::kDibRing, g_glb.vaoDib); memset(g_glb.vaoDib, 0, sizeof(g_glb.vaoDib)); }
	if (g_glb.vboDib[0]) { g_gl.DeleteBuffers(GloboState::kDibRing, g_glb.vboDib); memset(g_glb.vboDib, 0, sizeof(g_glb.vboDib)); }
	if (g_glb.vaoAv)  { g_gl.DeleteVertexArrays(1, &g_glb.vaoAv); g_glb.vaoAv = 0; }
	if (g_glb.rtAv)   { g_gl.DeleteTextures(1, &g_glb.rtAv); g_glb.rtAv = 0; }
	if (g_glb.rbDepth){ g_gl.DeleteRenderbuffers(1, &g_glb.rbDepth); g_glb.rbDepth = 0; }
	if (g_glb.fboAv)  { g_gl.DeleteFramebuffers(1, &g_glb.fboAv); g_glb.fboAv = 0; }
	g_glb.shadersOk = false;
	g_glb.inited = false;
}

void Sf2hdGloboTick() {
	if (!g_glb.shadersOk) return;
	const Sf2hdGlobo* q = Sf2hdGloboGet();

	if (!q || !(q->warm || q->on)) {
		if (g_glb.globeSt.load() != 0 && g_glb.globeSt.load() != 4) {
			if (++g_glb.idleFrames > 30 && (!g_glb.loaderThr.joinable() || g_glb.threadDone.load())) {
				releaseDynamicAssets();
			}
		}
		return;
	}
	g_glb.idleFrames = 0;

	// Update wanted characters for priority decoding & alt-costume bursts
	for (int i = 0; i < 2; ++i) {
		g_glb.wantChar[i].store(q->human[i] ? q->cursor[i] : -1);
		if (q->human[i] && q->alt[i] && g_glb.colmenaSt.load() == 3) {
			auto& alt = g_glb.bust[12 + i];
			if (alt.ch != q->cursor[i] && alt.st.load() != 1) {
				if (alt.tex) { g_gl.DeleteTextures(1, &alt.tex); alt.tex = 0; }
				if (alt.texHalo) { g_gl.DeleteTextures(1, &alt.texHalo); alt.texHalo = 0; }
				alt.ch = q->cursor[i];
				alt.st.store(1);
			}
		}
	}

	// Launch joinable background loader thread on Core 2 when needed
	bool needThread = false;
	if (g_glb.globeSt.load() == 0) {
		g_glb.globeSt.store(1);
		g_glb.uploadStep = 0;
		needThread = true;
	}
	if (g_glb.colmenaSt.load() == 0) {
		g_glb.colmenaSt.store(1);
		for (int i = 0; i < 12; ++i) { g_glb.bust[i].ch = i; g_glb.bust[i].st.store(1); }
		needThread = true;
	}
	if (!needThread && (g_glb.bust[12].st.load() == 1 || g_glb.bust[13].st.load() == 1)) needThread = true;

	if (needThread) {
		if (g_glb.loaderThr.joinable() && g_glb.threadDone.load()) {
			g_glb.loaderThr.join();
			g_glb.threadDone.store(false);
		}
		if (!g_glb.loaderThr.joinable()) {
			g_glb.stopThread.store(false);
			g_glb.threadDone.store(false);
			g_glb.loaderThr = std::thread(loaderThreadFunc);
		}
	}

	// Staggered GPU upload (1 asset per frame for 0 stutter!)
	if (g_glb.globeSt.load() == 2) {
		if (g_glb.uploadStep < T_N) {
			int step = g_glb.uploadStep++;
			g_glb.tex[step] = uploadDdsTex(g_glb.rawDds[step], step == T_RUIDO);
			std::string().swap(g_glb.rawDds[step]);
			if (!g_glb.tex[step]) { g_glb.globeSt.store(4); return; }
			return;
		}
		// Upload 3D jet mesh
		const std::string& m = g_glb.rawMalla;
		const int* hdr = reinterpret_cast<const int*>(m.data());
		g_glb.nv = hdr[1]; g_glb.ni = hdr[2];
		const size_t bv = (size_t)g_glb.nv * 32u, bi = (size_t)g_glb.ni * 2u;
		if (m.size() < 16u + bv + bi) { g_glb.globeSt.store(4); return; }
		g_gl.GenBuffers(1, &g_glb.vboAv);
		g_gl.GenBuffers(1, &g_glb.iboAv);
		g_gl.BindVertexArray(g_glb.vaoAv);
		g_gl.BindBuffer(GL_ARRAY_BUFFER, g_glb.vboAv);
		g_gl.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)bv, m.data() + 16, GL_STATIC_DRAW);
		g_gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_glb.iboAv);
		g_gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, (ptrdiff_t)bi, m.data() + 16 + bv, GL_STATIC_DRAW);
		g_gl.EnableVertexAttribArray(0); g_gl.VertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 32, (void*)0);
		g_gl.EnableVertexAttribArray(1); g_gl.VertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 32, (void*)12);
		g_gl.EnableVertexAttribArray(2); g_gl.VertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 32, (void*)24);
		g_gl.BindVertexArray(0);
		std::string().swap(g_glb.rawMalla);
		g_glb.globeSt.store(3);
		return;
	}

	if (g_glb.colmenaSt.load() == 2) {
		g_glb.texColmena = uploadDdsTex(g_glb.rawColmena, false);
		std::string().swap(g_glb.rawColmena);
		g_glb.colmenaSt.store(g_glb.texColmena ? 3 : 4);
		return;
	}

	if (g_glb.globeSt.load() == 3 && g_glb.colmenaSt.load() >= 3) {
		Sf2hdGloboReady(1);
	}

	// Upload 1 decoded bust per frame
	if (g_glb.colmenaSt.load() == 3) {
		int pick = -1;
		for (int i = 13; i >= 0; --i) {
			if (g_glb.bust[i].st.load() == 2 && (pick < 12 || i >= 12)) pick = i;
		}
		for (int i = 0; i < 2 && pick < 12; ++i) {
			if (q->human[i] && g_glb.bust[q->cursor[i]].st.load() == 2) pick = q->cursor[i];
		}
		if (pick >= 0) {
			auto& b = g_glb.bust[pick];
			b.tex = uploadRgbaTex(b.rgba.data(), b.tw, b.th, true);
			b.texHalo = uploadRgbaTex(b.haloRgba.data(), b.hw, b.hh, false);
			std::vector<uint8_t>().swap(b.rgba);
			std::vector<uint8_t>().swap(b.haloRgba);
			b.st.store((b.tex && b.texHalo) ? 3 : 4);
		}
	}
}

bool Sf2hdGloboIsReady() {
	return g_glb.shadersOk && g_glb.globeSt.load() == 3 && g_glb.colmenaSt.load() >= 3;
}

bool Sf2hdGloboDraw(const Sf2hdGlobo& q, int x0, int y0, int W, int H, uint32_t uiTex, float uw, float uh) {
	if (!Sf2hdGloboIsReady() || W < 16 || H < 16) return false;
	g_glb.dibRing = (g_glb.dibRing + 1) & (GloboState::kDibRing - 1);
	g_glb.dibOffset = 0;

	Escena& e = g_glb.e;
	dirige(g_glb.m, g_glb.viaje, q, e);
	g_glb.k = camara(e.b, e.zoom, W, H);
	const Camara& k = g_glb.k;
	const Viaje& r = g_glb.viaje;
	const float c = float(q.frame % 14080u), br = fsat(q.light);
	const bool vuela = e.viaja && r.avion, avi = vuela && r.nace > 0.01f;

	g_gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
	g_gl.Viewport(x0, y0, W, H);
	g_gl.Disable(GL_SCISSOR_TEST);
	g_gl.Disable(GL_DEPTH_TEST);
	g_gl.Disable(GL_CULL_FACE);
	g_gl.Disable(GL_BLEND);
	g_gl.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	g_gl.BlendEquation(GL_FUNC_ADD);
	g_gl.BlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

	// Bind textures 0..5
	for (int i = 0; i < T_N; ++i) {
		g_gl.ActiveTexture(GL_TEXTURE0 + i);
		g_gl.BindTexture(i < 3 ? GL_TEXTURE_CUBE_MAP : GL_TEXTURE_2D, g_glb.tex[i]);
	}

	// Uniforms uC[0..7]
	const float gn = NUBES_GIRO + c * 0.00012f;
	float ps[8][4] = {
		{ k.o.x, k.o.y, k.o.z, c },
		{ k.sol.x, k.sol.y, k.sol.z, cosf(gn) },
		{ k.pix, br, 1.0f / W, 1.0f / H },
		{ 0, 0, 0, 1 },
		{ 0, 0, 0, 0 },
		{ 0, 0, 0, sinf(gn) },
		{ x0 + k.cx, y0 + k.cy, 1.0f / k.radio, (float)(y0 + H) },
		{ H_SOMBRA[0] / HW, H_SOMBRA[1] / HH, H_SOMBRA[2] / HW, H_SOMBRA[3] / HH }
	};
	if (avi) {
		Pose a = avionPose(r, e.t, e.b);
		float bs = vdot(a.p, k.sol), ds = bs * bs - (vdot(a.p, a.p) - 1.0f);
		V3 sc = (ds > 0.0f && bs > 0.0f) ? vuni(a.p - k.sol * (bs - sqrtf(ds))) : vuni(a.p);
		V3 sf = vtangente(a.f, sc), sr = vtangente(a.r - sf * vdot(a.r, sf), sc);
		ps[3][0] = sc.x; ps[3][1] = sc.y; ps[3][2] = sc.z; ps[3][3] = 1.0f / (1.14f * a.tam);
		ps[4][0] = sf.x; ps[4][1] = sf.y; ps[4][2] = sf.z; ps[4][3] = 0.62f;
		ps[5][0] = sr.x; ps[5][1] = sr.y; ps[5][2] = sr.z;
	}
	memcpy(g_glb.uC, ps, sizeof(ps));

	// 1) Draw 3D Earth + Painted Sky fullscreen quad
	{
		float v[4][7];
		for (int i = 0; i < 4; ++i) {
			float x = (i & 1) ? 1.0f : -1.0f, y = (i & 2) ? -1.0f : 1.0f;
			V3 d = k.f + k.r * (x * k.tx) + k.u * ((y - k.oy) * k.ty);
			v[i][0] = x; v[i][1] = y; v[i][2] = 0.5f; v[i][3] = 1.0f;
			v[i][4] = d.x; v[i][5] = d.y; v[i][6] = d.z;
		}
		const GlbProg& pt = g_glb.prog[P_TIERRA];
		g_gl.UseProgram(pt.prog);
		if (pt.uC >= 0) g_gl.Uniform4fv(pt.uC, 8, &g_glb.uC[0][0]);
		g_gl.BindVertexArray(g_glb.vaoRay);
		g_gl.BindBuffer(GL_ARRAY_BUFFER, g_glb.vboRay);
		g_gl.BufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STREAM_DRAW);
		g_gl.DrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	}

	g_gl.Enable(GL_BLEND);

	// 2) Animated red flight route line
	if (vuela) {
		const float l = recorrido(r, e.t), b = fsuave(r.llega - 40.0f, r.llega, e.t), s = fmenor(1.0f, l / r.lq);
		const V3 h = vtangente(r.D, r.O);
		constexpr int N = 64; V3 P[N + 1];
		for (int i = 0; i <= N; ++i) {
			V3 p, t; float kk; enRuta(r, fmenor(l, r.lq) * i / N, p, t, kk);
			float w = r.w0 * s * i / N;
			P[i] = vuni(vmezcla(p, r.O * cosf(w) + h * sinf(w), b)) * 1.004f;
		}
		if (l >= 0.01f) {
			for (int i = 0; i <= N; ++i) {
				V3 t = P[std::min(i + 1, N)] - P[i ? i - 1 : 0];
				V3 la = vuni(vcruz(t, k.c)) * (6.2f / 1080.0f * H * k.pix * vlargo(k.o));
				Col4 z = mkCol(1, 1, 1, visiblePt(k, P[i]));
				pushVert(proyecta(k, P[i] - la), z, 0, 0);
				pushVert(proyecta(k, P[i] + la), z, 1, 0);
			}
			drawStrip(P_RUTA);
		}
	}

	// 3) Waving country flags (back-to-front sorted by screen Y)
	int orden[12], nOrd = 0; float yy[12];
	for (int i = 0; i < 12; ++i) {
		if (i == 9) continue;
		yy[i] = vdot(lugar(i), k.u);
		int j = nOrd++; while (j > 0 && yy[orden[j - 1]] < yy[i]) { orden[j] = orden[j - 1]; --j; }
		orden[j] = i;
	}
	const int fin = e.viaja ? (q.to == 9 ? 8 : q.to) : -1;
	for (int a = 0; a < nOrd; ++a) {
		int i = orden[a];
		float luz = e.luz[i]; bool ven = ((q.beaten >> i) & 1u) != 0;
		const float *r1 = nullptr, *r2 = nullptr;
		if (i == 8) { luz = fmayor(luz, e.luz[9]); ven = ven && (((q.beaten >> 9) & 1u) != 0); }
		if (q.phase == 0 && q.human[0] && q.human[1]) {
			if (q.cursor[0] == i || (i == 8 && q.cursor[0] == 9)) r1 = H_1P;
			if (q.cursor[1] == i || (i == 8 && q.cursor[1] == 9)) r2 = H_2P;
		}
		drawBandera(i, luz, i == fin ? 0.31f : 0.185f, c, ven && luz < 0.3f, r1, r2);
	}

	// 4) 3D Flying Jet + Contrails
	if (avi) drawAvion(e.t, x0, y0, W, H);

	// 5) v1.0.6 Honeycomb Character Select + VERSUS Busts
	const bool grande = (g_glb.colmenaSt.load() == 3 && g_glb.texColmena != 0);
	if (grande) drawHoneycomb(q, W, H);

	// 6) Floating Country Name(s) above character bar
	const bool ancha = W * 9 > H * 14;
	const float pdos[3] = { grande && !ancha ? 0.35f : 0.40f, !grande ? 0.592f : (ancha ? 0.558f : 0.575f), grande && !ancha ? 0.052f : 0.056f };
	const float puno[4] = { !grande ? 0.590f : (ancha ? 0.556f : 0.572f), !grande ? 0.072f : (ancha ? 0.066f : 0.060f), grande ? 0.548f : 0.580f, grande ? 0.086f : 0.092f };
	{
		const bool dos = q.phase == 0 && q.human[0] && q.human[1] && kLugar[q.cursor[0]].pais != kLugar[q.cursor[1]].pais;
		if (dos) {
			for (int s = 0; s < 2; ++s) {
				float x = e.nombre[q.cursor[s]];
				drawPlano((s ? pdos[0] : -pdos[0]) * (float)H / W, pdos[1], pdos[2] * fmezcla(1.35f, 1.0f, frebote(x)),
				          kNombre[kLugar[q.cursor[s]].pais], mkCol(1, 1, 1, fsat(x * 1.6f)), W, H);
			}
		} else {
			int m = 0; for (int i = 1; i < 12; ++i) if (e.nombre[i] > e.nombre[m]) m = i;
			float x = e.nombre[m];
			if (x > 0.0f) {
				drawPlano(0.0f, puno[e.viaja ? 2 : 0], puno[e.viaja ? 3 : 1] * fmezcla(1.5f, 1.0f, frebote(x)),
				          kNombre[kLugar[m].pais], mkCol(1, 1, 1, fsat(x * 1.6f)), W, H);
			}
		}
	}

	// 7) Original Arcade Top UI Bar (PLAYER SELECT / PUSH START / INSERT COIN)
	if (uiTex) {
		g_gl.ActiveTexture(GL_TEXTURE0 + 5);
		g_gl.BindTexture(GL_TEXTURE_2D, uiTex);
		g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		const float bw = H * 4.0f / 3.0f, mar = fmayor(0.0f, W - bw);
		const float in = mar > 0.0f ? uw / 1536.0f : 0.0f;
		const Col4 white = { 1, 1, 1, 1 };
		if (grande) {
			static const float tr[3][3] = { { 0, 128, 16 }, { 128, 256, 22 }, { 256, 384, 16 } };
			for (int t = 0; t < 3; ++t) {
				float a = tr[t][0], b = tr[t][1], dx = mar * t * 0.5f;
				float xa = (dx + a / 384.0f * bw) / W * 2.0f - 1.0f;
				float xb = (dx + b / 384.0f * bw) / W * 2.0f - 1.0f;
				float yb = 1.0f - 2.0f * tr[t][2] / 224.0f;
				float ua = a / 384.0f * uw + (a > 0.0f ? in : 0.0f);
				float ub = b / 384.0f * uw - (b < 384.0f ? in : 0.0f);
				float vb = tr[t][2] / 224.0f * uh;
				pushVert({ xa, 1.0f, 0.5f, 1.0f }, white, ua, 0.0f);
				pushVert({ xb, 1.0f, 0.5f, 1.0f }, white, ub, 0.0f);
				pushVert({ xa, yb,   0.5f, 1.0f }, white, ua, vb);
				pushVert({ xb, yb,   0.5f, 1.0f }, white, ub, vb);
				drawStrip(P_COMPONE);
			}
		} else {
			static const float corte[2][4] = { { 0, 128, 256, 384 }, { 0, 96, 288, 384 } };
			static const float fila[3] = { 0, 28, 224 };
			for (int f = 0; f < 2; ++f) for (int t = 0; t < 3; ++t) {
				float a = corte[f][t], b = corte[f][t + 1], dx = mar * t * 0.5f;
				float xa = (dx + a / 384.0f * bw) / W * 2.0f - 1.0f;
				float xb = (dx + b / 384.0f * bw) / W * 2.0f - 1.0f;
				float ya2 = 1.0f - 2.0f * fila[f] / 224.0f, yb = 1.0f - 2.0f * fila[f + 1] / 224.0f;
				float ua = a / 384.0f * uw + (a > 0.0f ? in : 0.0f);
				float ub = b / 384.0f * uw - (b < 384.0f ? in : 0.0f);
				float va = fila[f] / 224.0f * uh, vb = fila[f + 1] / 224.0f * uh;
				pushVert({ xa, ya2, 0.5f, 1.0f }, white, ua, va);
				pushVert({ xb, ya2, 0.5f, 1.0f }, white, ub, va);
				pushVert({ xa, yb,  0.5f, 1.0f }, white, ua, vb);
				pushVert({ xb, yb,  0.5f, 1.0f }, white, ub, vb);
				drawStrip(P_COMPONE);
			}
		}
		g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}

	g_gl.Disable(GL_BLEND);
	g_gl.BindVertexArray(0);
	g_gl.UseProgram(0);
	g_gl.ActiveTexture(GL_TEXTURE0);
	return true;
}

void Sf2hdAzarTick() {
	azSeat(0);
	azSeat(1);
}
