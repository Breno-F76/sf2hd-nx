// Nintendo Switch OpenGL 4.5 Core Dynamic Lighting & HDR Impact Particles for SF2HD v1.0.5.
// Direct 1:1 port of Alex Cruz's vid_directx9.cpp lighting (Guile / Bison / Fighters) + particles (sfFx)
// using OpenGL-validated GLSL 330 Core shaders from generated/sf2hd_glsl_shaders.h + GL Program Binary Cache.
#include "switch_sf2hd_light.h"
#include "switch_sf2hd_gpu.h"
#include "sf2hd_light_gpu.h"
#include "sf2hd_glsl_shaders.h"
#include "stb_image.h"
#include "switch_vfs.h"

#ifdef __SWITCH__
#include <EGL/egl.h>
#include <switch.h>
#ifndef APIENTRY
#define APIENTRY
#endif
#endif
#include <GL/gl.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <sys/stat.h>
#include <thread>
#include <vector>

// Exports from sf2hd_fbneo.cpp
extern void Sf2hdSetLightGpuReady(int on);
extern int  Sf2hdLightReflections();
extern bool Sf2hdFrameOnGpu();

// GL constants not always declared in minimal <GL/gl.h>
#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_STATIC_DRAW 0x88E4
#define GL_STREAM_DRAW 0x88E0
#define GL_TEXTURE0 0x84C0
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_BGRA 0x80E1
#define GL_RGBA8 0x8058
#endif
#ifndef GL_FRAMEBUFFER
#define GL_FRAMEBUFFER 0x8D40
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_COLOR_ATTACHMENT1 0x8CE1
#define GL_COLOR_ATTACHMENT2 0x8CE2
#define GL_FUNC_ADD 0x8006
#endif
#ifndef GL_RGBA16F
#define GL_RGBA16F 0x881A
#define GL_RGBA32F 0x8814
#define GL_HALF_FLOAT 0x140B
#endif
#ifndef GL_PROGRAM_BINARY_RETRIEVABLE_HINT
#define GL_PROGRAM_BINARY_RETRIEVABLE_HINT 0x8257
#define GL_PROGRAM_BINARY_LENGTH 0x8741
#endif
#ifndef GL_MAP_WRITE_BIT
#define GL_MAP_WRITE_BIT 0x0002
#define GL_MAP_UNSYNCHRONIZED_BIT 0x0020
#endif

namespace {

using PFN_BindTexture = void (APIENTRY*)(GLenum, GLuint);
using PFN_GenTextures = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_DeleteTextures = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_TexImage2D = void (APIENTRY*)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
using PFN_TexSubImage2D = void (APIENTRY*)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void*);
using PFN_TexParameteri = void (APIENTRY*)(GLenum, GLenum, GLint);
using PFN_ActiveTexture = void (APIENTRY*)(GLenum);
using PFN_GenSamplers = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_DeleteSamplers = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_SamplerParameteri = void (APIENTRY*)(GLuint, GLenum, GLint);
using PFN_BindSampler = void (APIENTRY*)(GLuint, GLuint);
using PFN_Viewport = void (APIENTRY*)(GLint, GLint, GLsizei, GLsizei);
using PFN_Scissor = void (APIENTRY*)(GLint, GLint, GLsizei, GLsizei);
using PFN_ClearColor = void (APIENTRY*)(GLfloat, GLfloat, GLfloat, GLfloat);
using PFN_Clear = void (APIENTRY*)(GLbitfield);
using PFN_Enable = void (APIENTRY*)(GLenum);
using PFN_Disable = void (APIENTRY*)(GLenum);
using PFN_BlendEquation = void (APIENTRY*)(GLenum);
using PFN_BlendFunc = void (APIENTRY*)(GLenum, GLenum);
using PFN_ColorMask = void (APIENTRY*)(GLboolean, GLboolean, GLboolean, GLboolean);
using PFN_DrawArrays = void (APIENTRY*)(GLenum, GLint, GLsizei);
using PFN_DrawElements = void (APIENTRY*)(GLenum, GLsizei, GLenum, const void*);
using PFN_DrawBuffers = void (APIENTRY*)(GLsizei, const GLenum*);
using PFN_Finish = void (APIENTRY*)();
using PFN_CreateShader = GLuint (APIENTRY*)(GLenum);
using PFN_ShaderSource = void (APIENTRY*)(GLuint, GLsizei, const char* const*, const GLint*);
using PFN_CompileShader = void (APIENTRY*)(GLuint);
using PFN_GetShaderiv = void (APIENTRY*)(GLuint, GLenum, GLint*);
using PFN_GetShaderInfoLog = void (APIENTRY*)(GLuint, GLsizei, GLsizei*, char*);
using PFN_DeleteShader = void (APIENTRY*)(GLuint);
using PFN_CreateProgram = GLuint (APIENTRY*)();
using PFN_AttachShader = void (APIENTRY*)(GLuint, GLuint);
using PFN_LinkProgram = void (APIENTRY*)(GLuint);
using PFN_GetProgramiv = void (APIENTRY*)(GLuint, GLenum, GLint*);
using PFN_GetProgramInfoLog = void (APIENTRY*)(GLuint, GLsizei, GLsizei*, char*);
using PFN_DeleteProgram = void (APIENTRY*)(GLuint);
using PFN_UseProgram = void (APIENTRY*)(GLuint);
using PFN_GetUniformLocation = GLint (APIENTRY*)(GLuint, const char*);
using PFN_Uniform1i = void (APIENTRY*)(GLint, GLint);
using PFN_Uniform4fv = void (APIENTRY*)(GLint, GLsizei, const GLfloat*);
using PFN_ProgramParameteri = void (APIENTRY*)(GLuint, GLenum, GLint);
using PFN_GetProgramBinary = void (APIENTRY*)(GLuint, GLsizei, GLsizei*, GLenum*, void*);
using PFN_ProgramBinary = void (APIENTRY*)(GLuint, GLenum, const void*, GLsizei);
using PFN_GenVertexArrays = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_BindVertexArray = void (APIENTRY*)(GLuint);
using PFN_DeleteVertexArrays = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_GenBuffers = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_BindBuffer = void (APIENTRY*)(GLenum, GLuint);
using PFN_BufferData = void (APIENTRY*)(GLenum, ptrdiff_t, const void*, GLenum);
using PFN_BufferSubData = void (APIENTRY*)(GLenum, ptrdiff_t, ptrdiff_t, const void*);
using PFN_DeleteBuffers = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_EnableVertexAttribArray = void (APIENTRY*)(GLuint);
using PFN_VertexAttribPointer = void (APIENTRY*)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
using PFN_GenFramebuffers = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_BindFramebuffer = void (APIENTRY*)(GLenum, GLuint);
using PFN_DeleteFramebuffers = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_FramebufferTexture2D = void (APIENTRY*)(GLenum, GLenum, GLenum, GLuint, GLint);

struct LitGL {
	PFN_BindTexture BindTexture = nullptr;
	PFN_GenTextures GenTextures = nullptr;
	PFN_DeleteTextures DeleteTextures = nullptr;
	PFN_TexImage2D TexImage2D = nullptr;
	PFN_TexSubImage2D TexSubImage2D = nullptr;
	PFN_TexParameteri TexParameteri = nullptr;
	PFN_ActiveTexture ActiveTexture = nullptr;
	PFN_GenSamplers GenSamplers = nullptr;
	PFN_DeleteSamplers DeleteSamplers = nullptr;
	PFN_SamplerParameteri SamplerParameteri = nullptr;
	PFN_BindSampler BindSampler = nullptr;
	PFN_Viewport Viewport = nullptr;
	PFN_Scissor Scissor = nullptr;
	PFN_ClearColor ClearColor = nullptr;
	PFN_Clear Clear = nullptr;
	PFN_Enable Enable = nullptr;
	PFN_Disable Disable = nullptr;
	PFN_BlendEquation BlendEquation = nullptr;
	PFN_BlendFunc BlendFunc = nullptr;
	PFN_ColorMask ColorMask = nullptr;
	PFN_DrawArrays DrawArrays = nullptr;
	PFN_DrawElements DrawElements = nullptr;
	PFN_DrawBuffers DrawBuffers = nullptr;
	PFN_Finish Finish = nullptr;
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
	PFN_BindVertexArray BindVertexArray = nullptr;
	PFN_DeleteVertexArrays DeleteVertexArrays = nullptr;
	PFN_GenBuffers GenBuffers = nullptr;
	PFN_BindBuffer BindBuffer = nullptr;
	PFN_BufferData BufferData = nullptr;
	PFN_BufferSubData BufferSubData = nullptr;
	PFN_DeleteBuffers DeleteBuffers = nullptr;
	PFN_EnableVertexAttribArray EnableVertexAttribArray = nullptr;
	PFN_VertexAttribPointer VertexAttribPointer = nullptr;
	PFN_GenFramebuffers GenFramebuffers = nullptr;
	PFN_BindFramebuffer BindFramebuffer = nullptr;
	PFN_DeleteFramebuffers DeleteFramebuffers = nullptr;
	PFN_FramebufferTexture2D FramebufferTexture2D = nullptr;

	bool loaded = false;
	bool hasProgBin = false;

	bool load() {
		if (loaded) return true;
#ifdef __SWITCH__
		auto get = [](const char* n) -> void* { return (void*)eglGetProcAddress(n); };
#define LD(x) x = reinterpret_cast<decltype(x)>(get("gl" #x)); if (!x) { printf("[SF2LIT] Missing gl%s\n", #x); return false; }
		LD(BindTexture); LD(GenTextures); LD(DeleteTextures); LD(TexImage2D); LD(TexSubImage2D);
		LD(TexParameteri); LD(ActiveTexture);
		LD(GenSamplers); LD(DeleteSamplers); LD(SamplerParameteri); LD(BindSampler);
		LD(Viewport); LD(Scissor); LD(ClearColor); LD(Clear);
		LD(Enable); LD(Disable); LD(BlendEquation); LD(BlendFunc); LD(ColorMask);
		LD(DrawArrays); LD(DrawElements); LD(DrawBuffers); LD(Finish);
		LD(CreateShader); LD(ShaderSource); LD(CompileShader); LD(GetShaderiv); LD(GetShaderInfoLog); LD(DeleteShader);
		LD(CreateProgram); LD(AttachShader); LD(LinkProgram); LD(GetProgramiv); LD(GetProgramInfoLog); LD(DeleteProgram);
		LD(UseProgram); LD(GetUniformLocation); LD(Uniform1i); LD(Uniform4fv);
		LD(GenVertexArrays); LD(BindVertexArray); LD(DeleteVertexArrays);
		LD(GenBuffers); LD(BindBuffer); LD(BufferData); LD(BufferSubData); LD(DeleteBuffers);
		LD(EnableVertexAttribArray); LD(VertexAttribPointer);
		LD(GenFramebuffers); LD(BindFramebuffer); LD(DeleteFramebuffers); LD(FramebufferTexture2D);
#undef LD
		ProgramParameteri = reinterpret_cast<PFN_ProgramParameteri>(get("glProgramParameteri"));
		GetProgramBinary  = reinterpret_cast<PFN_GetProgramBinary>(get("glGetProgramBinary"));
		ProgramBinary     = reinterpret_cast<PFN_ProgramBinary>(get("glProgramBinary"));
		hasProgBin = (ProgramParameteri && GetProgramBinary && ProgramBinary);
		loaded = true;
		return true;
#else
		return false;
#endif
	}
} gl_;

static inline uint64_t litNowUs() {
#ifdef __SWITCH__
	return armTicksToNs(armGetSystemTick()) / 1000ULL;
#else
	return 0;
#endif
}

// Shared fullscreen vertex shader (covers entire viewport; gl_FragCoord.xy matches D3D9 VPOS via top-down FBO convention)
static const char* kFullVS = R"GLSL(
#version 330 core
layout(location = 0) in vec2 aPos;
void main() {
    gl_Position = vec4(aPos, 0.0, 1.0);
}
)GLSL";

// Particle vertex shader (direct port of particulas.hlsl fx_vs)
static const char* kFxVS = R"GLSL(
#version 330 core
layout(location = 0) in vec4 aPos;
layout(location = 1) in vec4 aA;
layout(location = 2) in vec4 aB;
layout(location = 3) in vec4 aC;
out vec4 vA;
out vec4 vB;
out vec4 vC;
void main() {
    gl_Position = aPos;
    vA = aA;
    vB = aB;
    vC = aC;
}
)GLSL";

struct LitProg {
	GLuint prog = 0;
	GLint  uC   = -1;
};

static uint64_t fnv1a64(const char* a, const char* b, const char* tag) {
	uint64_t h = 14695981039346656037ULL;
	auto mix = [&](const char* s) {
		for (const unsigned char* p = (const unsigned char*)s; *p; ++p) {
			h ^= *p;
			h *= 1099511628211ULL;
		}
	};
	mix(a); mix("|"); mix(b); mix("|"); mix(tag);
	return h;
}

static void bindSamplersAndUniforms(LitProg& lp, const SfGlslSamplerBind* binds) {
	gl_.UseProgram(lp.prog);
	for (const SfGlslSamplerBind* b = binds; b && b->name; ++b) {
		GLint loc = gl_.GetUniformLocation(lp.prog, b->name);
		if (loc >= 0) gl_.Uniform1i(loc, b->unit);
	}
	lp.uC = gl_.GetUniformLocation(lp.prog, "uC");
	gl_.UseProgram(0);
}

static bool buildCachedProgram(const char* name, const char* vsSrc, const char* fsSrc,
                               const SfGlslSamplerBind* binds, LitProg& out) {
	out = {};
	const uint64_t hash = fnv1a64(vsSrc, fsSrc, "NV120_GLSL330_v1");
	char cachePath[128];
	snprintf(cachePath, sizeof(cachePath), "shader_cache/gl_%016llx.bin", (unsigned long long)hash);

	// 1) Try loading precompiled GL program binary from SD cache (instant boot!)
	if (gl_.hasProgBin) {
		FILE* f = fopen(cachePath, "rb");
		if (f) {
			GLenum fmt = 0;
			uint32_t sz = 0;
			if (fread(&fmt, sizeof(fmt), 1, f) == 1 && fread(&sz, sizeof(sz), 1, f) == 1 && sz > 0 && sz < 8 * 1024 * 1024) {
				std::vector<uint8_t> bin(sz);
				if (fread(bin.data(), 1, sz, f) == sz) {
					GLuint p = gl_.CreateProgram();
					gl_.ProgramBinary(p, fmt, bin.data(), (GLsizei)sz);
					GLint ok = 0;
					gl_.GetProgramiv(p, GL_LINK_STATUS, &ok);
					if (ok) {
						fclose(f);
						out.prog = p;
						bindSamplersAndUniforms(out, binds);
						return true;
					}
					gl_.DeleteProgram(p);
				}
			}
			fclose(f);
		}
	}

	// 2) Compile & link from GLSL source
	auto compile = [&](GLenum type, const char* src) -> GLuint {
		GLuint s = gl_.CreateShader(type);
		gl_.ShaderSource(s, 1, &src, nullptr);
		gl_.CompileShader(s);
		GLint ok = 0;
		gl_.GetShaderiv(s, GL_COMPILE_STATUS, &ok);
		if (!ok) {
			char log[1024] = {};
			gl_.GetShaderInfoLog(s, sizeof(log) - 1, nullptr, log);
			printf("[SF2LIT] Shader compile error (%s): %s\n", name, log);
			gl_.DeleteShader(s);
			return 0;
		}
		return s;
	};

	GLuint vs = compile(GL_VERTEX_SHADER, vsSrc);
	if (!vs) return false;
	GLuint fs = compile(GL_FRAGMENT_SHADER, fsSrc);
	if (!fs) { gl_.DeleteShader(vs); return false; }

	GLuint p = gl_.CreateProgram();
	if (gl_.hasProgBin) gl_.ProgramParameteri(p, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);
	gl_.AttachShader(p, vs);
	gl_.AttachShader(p, fs);
	gl_.LinkProgram(p);
	gl_.DeleteShader(vs);
	gl_.DeleteShader(fs);

	GLint ok = 0;
	gl_.GetProgramiv(p, GL_LINK_STATUS, &ok);
	if (!ok) {
		char log[1024] = {};
		gl_.GetProgramInfoLog(p, sizeof(log) - 1, nullptr, log);
		printf("[SF2LIT] Program link error (%s): %s\n", name, log);
		gl_.DeleteProgram(p);
		return false;
	}

	// 3) Save compiled binary to SD cache for near-instant future boots
	if (gl_.hasProgBin) {
		GLint binLen = 0;
		gl_.GetProgramiv(p, GL_PROGRAM_BINARY_LENGTH, &binLen);
		if (binLen > 0 && binLen < 8 * 1024 * 1024) {
			std::vector<uint8_t> bin((size_t)binLen);
			GLenum fmt = 0;
			GLsizei written = 0;
			gl_.GetProgramBinary(p, binLen, &written, &fmt, bin.data());
			if (written > 0) {
				mkdir("shader_cache", 0755);
				std::string tmp = std::string(cachePath) + ".tmp";
				FILE* f = fopen(tmp.c_str(), "wb");
				if (f) {
					uint32_t wsz = (uint32_t)written;
					bool wOk = fwrite(&fmt, sizeof(fmt), 1, f) == 1 &&
					           fwrite(&wsz, sizeof(wsz), 1, f) == 1 &&
					           fwrite(bin.data(), 1, (size_t)written, f) == (size_t)written;
					fclose(f);
					if (wOk) rename(tmp.c_str(), cachePath);
					else remove(tmp.c_str());
				}
			}
		}
	}

	out.prog = p;
	bindSamplersAndUniforms(out, binds);
	return true;
}

static GLuint createTex(int w, int h, GLint internalFmt, GLenum fmt, GLenum type, const void* data = nullptr) {
	GLuint t = 0;
	gl_.GenTextures(1, &t);
	gl_.BindTexture(GL_TEXTURE_2D, t);
	gl_.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	gl_.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	gl_.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	gl_.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	gl_.TexImage2D(GL_TEXTURE_2D, 0, internalFmt, w, h, 0, fmt, type, data);
	gl_.BindTexture(GL_TEXTURE_2D, 0);
	return t;
}

static GLuint loadPngTex(const std::string& path, int* outW = nullptr, int* outH = nullptr) {
	int w = 0, h = 0, comp = 0;
	std::string rp = Sf2hdResolvePath(path);
	unsigned char* px = stbi_load(rp.c_str(), &w, &h, &comp, 4);
	if (!px) {
		printf("[SF2LIT] Failed to load PNG: %s\n", path.c_str());
		return 0;
	}
	GLuint t = createTex(w, h, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, px);
	stbi_image_free(px);
	if (outW) *outW = w;
	if (outH) *outH = h;
	return t;
}

// Parallel PNG decode on up to 3 joinable worker threads (Switch 3 app cores; NEVER detach!)
static void loadPngsParallel(const std::vector<std::string>& paths, std::vector<GLuint>& outTex,
                             std::vector<std::pair<int, int>>* outSizes = nullptr) {
	struct Img { unsigned char* px = nullptr; int w = 0, h = 0; };
	const size_t n = paths.size();
	std::vector<Img> imgs(n);
	size_t nThreads = std::min<size_t>(3, n);
	std::vector<std::thread> workers;
	for (size_t t = 0; t < nThreads; ++t) {
		workers.emplace_back([&, t]() {
			for (size_t i = t; i < n; i += nThreads) {
				int comp = 0;
				std::string rp = Sf2hdResolvePath(paths[i]);
				imgs[i].px = stbi_load(rp.c_str(), &imgs[i].w, &imgs[i].h, &comp, 4);
			}
		});
	}
	for (auto& w : workers) w.join();

	outTex.assign(n, 0);
	if (outSizes) outSizes->assign(n, {0, 0});
	for (size_t i = 0; i < n; ++i) {
		if (!imgs[i].px) {
			printf("[SF2LIT] Failed to decode PNG: %s\n", paths[i].c_str());
			continue;
		}
		outTex[i] = createTex(imgs[i].w, imgs[i].h, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, imgs[i].px);
		if (outSizes) (*outSizes)[i] = { imgs[i].w, imgs[i].h };
		stbi_image_free(imgs[i].px);
	}
}

struct LitState {
	bool initialized = false;
	bool ready = false;
	double lastMs = 0.0;
	uint32_t frameIdx = 0;
	GLuint lastOutTex = 0;
	int lastOutW = 1536, lastOutH = 896;

	// Shared resources
	GLuint fbo = 0;
	GLuint fullVao = 0, fullVbo = 0;
	GLuint sampPoint = 0, sampLinear = 0;
	GLuint cpuFg = 0, cpuAux = 0, cpuBehind = 0; // fallback upload textures if CPU composed a frame
	GLuint rows[4] = {0, 0, 0, 0};                // 4-frame ring 256x1 RGBA32F rows texture (zero GPU sync stall!)

	// 1) Guile pipeline (10 layers + sunvis + glint + quarter-res glow + main)
	bool guileOk = false;
	bool guileZeroed = false;
	GLuint gLayer[10] = {};
	GLuint gRt = 0, gSunVis = 0, gGlint = 0, gGlintHalf = 0, gQ[3] = {};
	LitProg gMain, gFastMain, gSun, gGlintP, gFastGlintP, gQProg[3];

	// 2) Bison pipeline (s2 + refl + MRT 3 compose/blur + axis + main)
	bool bisonOk = false;
	bool bisonZeroed = false;
	int  bisonPack = -1;
	GLuint bS2 = 0, bRefl = 0, bRt = 0;
	GLuint bScene = 0, bBg = 0, bObj = 0, bAxis = 0;
	GLuint bTmp = 0, bTmp2 = 0, bTmp3 = 0;
	GLuint bBl[3] = {}, bBgl[3] = {}, bObjl[3] = {};
	LitProg bCompose, bAxisP, bBlurH, bBlurV, bMain, bFastMain;

	// 3) Fighters pipeline (12 stages: main + planar reflections + Sagat sun + Blanka rays)
	bool fightersOk = false;
	bool reflOk = false;
	bool sunOk = false;
	GLuint cRt = 0;
	GLuint cAxis = 0, cMir[2] = {}, cTmp[2] = {}, cLev[3][2] = {};
	GLuint cSunSrc = 0, cSunRays = 0, cSunVis = 0;
	LitProg cMain, cFastBase, cFastHonda, cFastBlanka, cFastKen, cFastSagat;
	LitProg cAxisP, cMirrorP, cBlurP, cSunSrcP, cSunRaysP, cSunVisP;
	std::map<int, GLuint> cMaps, cSunMaps, cSunLuts, cRayMaps;
	std::map<int, std::pair<int, int>> cMapSz, cSunSz, cRaySz;

	// 4) Impact Particles pipeline (HDR RGBA16F additive accumulators + composite)
	bool fxOk = false;
	GLuint fxAcc[2] = {}, fxAccHalf[2] = {}, fxRt = 0;
	GLuint fxVao = 0, fxVbo = 0, fxEbo = 0;
	size_t fxIdxCap = 0;
	LitProg fxPs, fxPsB, fxComp, fxCompHalf;
	std::vector<float> fxVerts;
	std::vector<uint16_t> fxIdx;
	GLuint fxOut = 0;

	// Constant register shadow buffer (c0..c95)
	float uC[96][4] = {};
} g_lit;

static void delTex(GLuint& t) { if (t) { gl_.DeleteTextures(1, &t); t = 0; } }
static void delProg(LitProg& p) { if (p.prog) { gl_.DeleteProgram(p.prog); p.prog = 0; p.uC = -1; } }

static void bindTexUnit(int unit, GLuint tex, bool linear) {
	gl_.ActiveTexture(GL_TEXTURE0 + unit);
	gl_.BindTexture(GL_TEXTURE_2D, tex);
	gl_.BindSampler((GLuint)unit, linear ? g_lit.sampLinear : g_lit.sampPoint);
}

static void clearTexZero(GLuint tex, int w, int h) {
	if (!tex) return;
	gl_.BindFramebuffer(GL_FRAMEBUFFER, g_lit.fbo);
	gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
	gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0);
	gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, 0, 0);
	static const GLenum b0 = GL_COLOR_ATTACHMENT0;
	gl_.DrawBuffers(1, &b0);
	gl_.Viewport(0, 0, w, h);
	gl_.ClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	gl_.Clear(GL_COLOR_BUFFER_BIT);
}

static void drawFullPass(GLuint t0, GLuint t1, GLuint t2, int w, int h, const LitProg& prog, int numConsts) {
	gl_.BindFramebuffer(GL_FRAMEBUFFER, g_lit.fbo);
	gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t0, 0);
	gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, t1, 0);
	gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, t2, 0);
	static const GLenum bufs[3] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2 };
	int nb = t2 ? 3 : (t1 ? 2 : 1);
	gl_.DrawBuffers(nb, bufs);
	gl_.Viewport(0, 0, w, h);
	gl_.UseProgram(prog.prog);
	if (prog.uC >= 0) gl_.Uniform4fv(prog.uC, numConsts, &g_lit.uC[0][0]);
	gl_.BindVertexArray(g_lit.fullVao);
	gl_.DrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	if (nb > 1) {
		gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0);
		gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, 0, 0);
		gl_.DrawBuffers(1, bufs);
	}
}

static void uploadCpuFallback(GLuint tex, const uint32_t* px, int w, int h) {
	if (!tex || !px) return;
	gl_.ActiveTexture(GL_TEXTURE15);
	gl_.BindTexture(GL_TEXTURE_2D, tex);
	gl_.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w, h, GL_BGRA, GL_UNSIGNED_BYTE, px);
}

static GLuint uploadRows(const Sf2hdGpuLight* g, bool isFighters) {
	GLuint r = g_lit.rows[g_lit.frameIdx & 3u];
	// v30f (SF2HD v1.0.6 SF2HD_LUZ_LIGERA): texels 0..223 = scroll rows, 224..239 = lights, 240..255 = colors
	// Fighters stages store light colors in g->extra; Guile & Bison store them in g->lcol!
	float buf[256][4];
	memcpy(buf, g->rows, sizeof(g->rows));
	memcpy(buf[224], g->lights, 16 * 16);
	memcpy(buf[240], isFighters ? g->extra : g->lcol, 16 * 16);
	gl_.ActiveTexture(GL_TEXTURE15);
	gl_.BindTexture(GL_TEXTURE_2D, r);
	gl_.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 1, GL_RGBA, GL_FLOAT, buf);
	return r;
}

// =========================================================================
// Impact Particles (sfFx) — direct port of SfFxPass (vid_directx9.cpp)
// =========================================================================
static void runFxPass(GLuint litTex, const Sf2hdGpuLight* g, GLuint auxTex, GLuint rowsTex,
                      GLuint mapTex, float mapW, float mapH, float mapZ, float floorY) {
	g_lit.fxOut = 0;
	if (!g_lit.fxOk || !g || (g->fx_n <= 0 && g->fx_ndips <= 0)) return;

	const bool halfRes = (Sf2hdLightReflections() == 0 && g_lit.fxAccHalf[0] && g_lit.fxCompHalf.prog);
	const float sc = halfRes ? 0.5f : 1.0f;
	const int accW = halfRes ? 768 : 1536;
	const int accH = halfRes ? 448 : 896;
	const float invHalfW = 1.0f / (accW * 0.5f);
	const float invHalfH = 1.0f / (accH * 0.5f);
	const float haloMul = halfRes ? 5.2f : 8.28f;
	const float haloPad = halfRes ? 2.0f : 3.0f;

	const int mode = (rowsTex && mapTex) ? (int)(g->fx_par[3] + 0.5f) : 0;
	const float gain = g->fx_par[0];

	g_lit.fxVerts.clear();
	int cnt[3] = { 0, 0, 0 };
	auto put = [&](float x1, float y1, float x0, float y0, float r, float I, float pl, float hq,
	               float cr, float cg, float cb, float w, float R) -> bool {
		x1 *= sc; y1 *= sc; x0 *= sc; y0 *= sc;
		r = std::max(r * sc, halfRes ? 0.55f : 0.6f);
		R = R * sc;
		float ax = std::min(x0, x1) - R, bx = std::max(x0, x1) + R;
		float ay = std::min(y0, y1) - R, by = std::max(y0, y1) + R;
		if (bx <= 0.0f || ax >= (float)accW || by <= 0.0f || ay >= (float)accH) return false;
		const float cx[4] = { ax, bx, ax, bx };
		const float cy[4] = { ay, ay, by, by };
		for (int k = 0; k < 4; ++k) {
			// OpenGL Top-Down FBO convention: y=0 at NDC -1, y=accH at NDC +1 (so floor(gl_FragCoord.xy) == D3D9 VPOS!)
			float v[16] = {
				cx[k] * invHalfW - 1.0f, cy[k] * invHalfH - 1.0f, 0.0f, 1.0f,
				x1, y1, x0, y0,
				r, I, pl, hq,
				cr, cg, cb, w
			};
			g_lit.fxVerts.insert(g_lit.fxVerts.end(), v, v + 16);
		}
		return true;
	};

	for (int pass = 0; pass < 3; ++pass) {
		if (pass == 1 && !mode) continue;
		for (int i = 0; i < g->fx_n; ++i) {
			const float* q = g->fx_quads + i * 13;
			const float I = q[5] * gain;
			const float r = q[4] < 0.6f ? 0.6f : q[4];
			if (I <= 0.004f) continue;
			const bool estela = q[10] >= 9.5f;
			if (estela && pass) continue;
			if (estela) {
				if (put(q[0], q[1], q[2], q[3], r, I, q[10], q[12], q[6], q[7], q[8], q[11], r * 2.7f + 3.0f)) ++cnt[0];
			} else if (pass == 0) {
				if (put(q[0], q[1], q[2], q[3], r, I, q[10], q[12], q[6], q[7], q[8], q[11], r * haloMul + haloPad)) ++cnt[0];
			} else if (pass == 1) {
				float s = q[9];
				float d = s - 0.5f * (q[1] + q[3]);
				if (d < 0.0f) d = 0.0f;
				float Ir = I * expf(-d / 150.0f) * g->fx_par[1];
				if (Ir < 0.01f) continue;
				if (put(q[0], 2.0f * s - q[1], q[2], 2.0f * s - q[3], r, Ir, q[10], q[12], q[6], q[7], q[8], q[11], r * haloMul + haloPad)) ++cnt[1];
			} else if (q[11] > 0.0f) {
				if (put(q[0], q[1], q[2], q[3], r, I, q[10], q[12], q[6], q[7], q[8], q[11], r * 1.7f + 2.0f)) ++cnt[2];
			}
		}
	}

	const int total = cnt[0] + cnt[1] + cnt[2];
	if (total > 16000) return;

	if (total > 0) {
		if (g_lit.fxIdxCap < (size_t)total) {
			g_lit.fxIdx.resize((size_t)total * 6u);
			for (int k = 0; k < total; ++k) {
				uint16_t b = (uint16_t)(k * 4);
				uint16_t* o = &g_lit.fxIdx[(size_t)k * 6u];
				o[0] = b; o[1] = b + 1; o[2] = b + 2; o[3] = b + 2; o[4] = b + 1; o[5] = b + 3;
			}
			gl_.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_lit.fxEbo);
			gl_.BufferData(GL_ELEMENT_ARRAY_BUFFER, (ptrdiff_t)(g_lit.fxIdx.size() * sizeof(uint16_t)), g_lit.fxIdx.data(), GL_STATIC_DRAW);
			g_lit.fxIdxCap = (size_t)total;
		}
		gl_.BindBuffer(GL_ARRAY_BUFFER, g_lit.fxVbo);
		gl_.BufferData(GL_ARRAY_BUFFER, (ptrdiff_t)(g_lit.fxVerts.size() * sizeof(float)), g_lit.fxVerts.data(), GL_STREAM_DRAW);
	}

	gl_.Disable(GL_SCISSOR_TEST);
	gl_.Disable(GL_DEPTH_TEST);
	gl_.Disable(GL_CULL_FACE);
	for (int i = 0; i < 6; ++i) bindTexUnit(i, 0, false);
	bindTexUnit(5, auxTex, false);

	gl_.Enable(GL_BLEND);
	gl_.BlendEquation(GL_FUNC_ADD);
	gl_.BlendFunc(GL_ONE, GL_ONE);
	gl_.BindVertexArray(g_lit.fxVao);

	GLuint acc0 = halfRes ? g_lit.fxAccHalf[0] : g_lit.fxAcc[0];
	GLuint acc1 = halfRes ? g_lit.fxAccHalf[1] : g_lit.fxAcc[1];

	auto clearAcc = [&](GLuint tex) {
		gl_.BindFramebuffer(GL_FRAMEBUFFER, g_lit.fbo);
		gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
		gl_.Viewport(0, 0, accW, accH);
		gl_.Enable(GL_SCISSOR_TEST);
		gl_.Scissor(0, 0, accW, accH);
		gl_.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
		gl_.ClearColor(0.0f, 0.0f, 0.0f, 0.0f);
		gl_.Clear(GL_COLOR_BUFFER_BIT);
		gl_.Disable(GL_SCISSOR_TEST);
	};

	auto drawBatch = [&](int first, int n, const LitProg& p) {
		if (n <= 0) return;
		gl_.UseProgram(p.prog);
		gl_.DrawElements(GL_TRIANGLES, (GLsizei)(n * 6), GL_UNSIGNED_SHORT, (const void*)((size_t)first * 6u * sizeof(uint16_t)));
	};

	// Pass 1: direct emission + halo opacity -> acc0
	clearAcc(acc0);
	gl_.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	drawBatch(0, cnt[0], g_lit.fxPs);

	// Pass 2: floor reflection (RGB) + hot white cores (A) -> acc1
	clearAcc(acc1);
	gl_.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
	drawBatch(cnt[0], cnt[1], g_lit.fxPs);
	gl_.ColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);
	drawBatch(cnt[0] + cnt[1], cnt[2], g_lit.fxPsB);

	gl_.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	gl_.Disable(GL_BLEND);

	// Pass 3: composite over lit frame -> fxRt
	bindTexUnit(0, litTex, false);
	bindTexUnit(1, acc0, halfRes);
	bindTexUnit(2, acc1, halfRes);
	bindTexUnit(3, mode ? rowsTex : 0, false);
	bindTexUnit(4, mode ? mapTex : 0, true);

	g_lit.uC[0][0] = floorY; g_lit.uC[0][1] = (float)mode; g_lit.uC[0][2] = 1.0f; g_lit.uC[0][3] = (float)std::min(g->fx_ndips, 4);
	g_lit.uC[1][0] = mapW;   g_lit.uC[1][1] = mapH;        g_lit.uC[1][2] = mapZ; g_lit.uC[1][3] = 0.0f;
	for (int k = 0; k < 4; ++k) {
		float rad = g->fx_dips[k][3] > 1.0f ? g->fx_dips[k][3] : 1.0f;
		g_lit.uC[2 + k][0] = g->fx_dips[k][0];
		g_lit.uC[2 + k][1] = g->fx_dips[k][1];
		g_lit.uC[2 + k][2] = k < g->fx_ndips ? g->fx_dips[k][2] : 0.0f;
		g_lit.uC[2 + k][3] = 1.0f / (rad * rad);
	}
	drawFullPass(g_lit.fxRt, 0, 0, halfRes ? 1280 : 1536, halfRes ? 720 : 896, halfRes ? g_lit.fxCompHalf : g_lit.fxComp, 6);
	g_lit.fxOut = g_lit.fxRt;
}

// =========================================================================
// Pipeline 1: Guile (10 layers + sunvis + glint + quarter-res glow + main)
// =========================================================================
static bool initGuile(const char* dir) {
	static const char* kNames[10] = {
		"sky.png", "strip.png", "floor.png", "floor-n.png", "plane.png",
		"plane-nd.png", "plane-g1.png", "plane-g2.png", "fence.png", "fence-n.png"
	};
	std::vector<std::string> paths;
	for (int i = 0; i < 10; ++i) paths.push_back(std::string(dir) + kNames[i]);
	std::vector<GLuint> tx;
	loadPngsParallel(paths, tx);
	for (int i = 0; i < 10; ++i) {
		if (!tx[i]) return false;
		g_lit.gLayer[i] = tx[i];
	}

	g_lit.gRt        = createTex(2048, 1024, GL_RGBA8,   GL_RGBA, GL_UNSIGNED_BYTE);
	g_lit.gSunVis    = createTex(1,    1,    GL_RGBA8,   GL_RGBA, GL_UNSIGNED_BYTE);
	g_lit.gGlint     = createTex(2048, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.gGlintHalf = createTex(1024, 512,  GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	for (int k = 0; k < 3; ++k) g_lit.gQ[k] = createTex(512, 256, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.guileZeroed = false;

	if (!buildCachedProgram("guile_main",       kFullVS, kSfGlsl_guile_main_ps,       kSfSamplers_guile, g_lit.gMain))     return false;
	buildCachedProgram("guile_fast_main",       kFullVS, kSfGlsl_guile_fast_main_ps,  kSfSamplers_guile, g_lit.gFastMain);
	if (!buildCachedProgram("guile_sunvis",     kFullVS, kSfGlsl_guile_sunvis_ps,     kSfSamplers_guile, g_lit.gSun))      return false;
	if (!buildCachedProgram("guile_glint",      kFullVS, kSfGlsl_guile_glint_ps,      kSfSamplers_guile, g_lit.gGlintP))   return false;
	buildCachedProgram("guile_fast_glint",      kFullVS, kSfGlsl_guile_fast_glint_ps, kSfSamplers_guile, g_lit.gFastGlintP);
	if (!buildCachedProgram("guile_glq",    kFullVS, kSfGlsl_guile_glq_ps,    kSfSamplers_guile, g_lit.gQProg[0])) return false;
	if (!buildCachedProgram("guile_glqh",   kFullVS, kSfGlsl_guile_glqh_ps,   kSfSamplers_guile, g_lit.gQProg[1])) return false;
	if (!buildCachedProgram("guile_glqv",   kFullVS, kSfGlsl_guile_glqv_ps,   kSfSamplers_guile, g_lit.gQProg[2])) return false;
	return true;
}

static GLuint presentGuile(const uint32_t* cpuFrame, const Sf2hdGpuLight* g) {
	const bool onGpu = Sf2hdFrameOnGpu() && Sf2hdGpuGetRt0() && Sf2hdGpuGetAux();
	GLuint fgTex  = onGpu ? Sf2hdGpuGetRt0() : g_lit.cpuFg;
	GLuint auxTex = onGpu ? Sf2hdGpuGetAux() : g_lit.cpuAux;
	if (!onGpu) {
		uploadCpuFallback(g_lit.cpuFg, cpuFrame, 1536, 896);
		uploadCpuFallback(g_lit.cpuAux, g->aux, 1536, 896);
	}
	GLuint rowsTex = uploadRows(g, false);

	if (!g_lit.guileZeroed) {
		for (int k = 0; k < 3; ++k) clearTexZero(g_lit.gQ[k], 512, 256);
		g_lit.guileZeroed = true;
	}

	gl_.Disable(GL_BLEND);
	gl_.Disable(GL_SCISSOR_TEST);
	gl_.Disable(GL_DEPTH_TEST);
	gl_.Disable(GL_CULL_FACE);

	memcpy(&g_lit.uC[0][0],  &g->c[0][0],      10 * 16);
	memcpy(&g_lit.uC[10][0], &g->lights[0][0], 16 * 16);
	memcpy(&g_lit.uC[26][0], &g->top[0][0],     3 * 16);
	memcpy(&g_lit.uC[70][0], &g->lcol[0][0],   16 * 16);

	GLuint tex[14] = {
		fgTex, auxTex, rowsTex,
		g_lit.gLayer[0], g_lit.gLayer[1], g_lit.gLayer[2], g_lit.gLayer[3], g_lit.gLayer[4],
		g_lit.gLayer[5], g_lit.gLayer[6], g_lit.gLayer[7], g_lit.gLayer[8], g_lit.gLayer[9], 0
	};
	for (int i = 0; i < 14; ++i) bindTexUnit(i, tex[i], !(i <= 2 || i == 13));
	bindTexUnit(14, 0, true);
	bindTexUnit(15, 0, true);

	// 1) Sun visibility (1x1)
	drawFullPass(g_lit.gSunVis, 0, 0, 1, 1, g_lit.gSun, 86);
	// 2) Glint core (half-res 768x448 in MEDIA = -75% RGBA16F fillrate!) + 3 quarter-res glow passes (384x224)
	const bool fastMode = (!Sf2hdLightReflections() && g_lit.gFastMain.prog);
	const bool fastGlint = (fastMode && g_lit.gGlintHalf && g_lit.gFastGlintP.prog);
	GLuint glintTex = fastGlint ? g_lit.gGlintHalf : g_lit.gGlint;
	drawFullPass(glintTex, 0, 0, fastGlint ? 768 : 1536, fastGlint ? 448 : 896, fastGlint ? g_lit.gFastGlintP : g_lit.gGlintP, 86);
	for (int k = 0; k < 3; ++k) {
		bindTexUnit(15, k ? g_lit.gQ[k - 1] : glintTex, true);
		drawFullPass(g_lit.gQ[k], 0, 0, 384, 224, g_lit.gQProg[k], 86);
	}
	bindTexUnit(15, 0, true);
	// 3) Main lit frame (1280x720 in MEDIA, 1536x896 in ALTA)
	bindTexUnit(13, g_lit.gSunVis, false);
	bindTexUnit(14, g_lit.gQ[2], true);
	g_lit.lastOutW = fastMode ? 1280 : 1536;
	g_lit.lastOutH = fastMode ? 720 : 896;
	drawFullPass(g_lit.gRt, 0, 0, g_lit.lastOutW, g_lit.lastOutH, fastMode ? g_lit.gFastMain : g_lit.gMain, 86);

	// 4) Impact particles (no wet floor on Guile)
	runFxPass(g_lit.gRt, g, auxTex, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
	return g_lit.fxOut ? g_lit.fxOut : g_lit.gRt;
}

// =========================================================================
// Pipeline 2: Bison (s2 + refl + MRT 3 compose/blur + axis + main)
// =========================================================================
static bool initBison(const char* dir) {
	std::vector<std::string> paths = { std::string(dir) + "s2.png", std::string(dir) + "refl.png" };
	std::vector<GLuint> tx;
	loadPngsParallel(paths, tx);
	if (!tx[0] || !tx[1]) return false;
	g_lit.bS2 = tx[0];
	g_lit.bRefl = tx[1];

	g_lit.bScene = createTex(2048, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.bBg    = createTex(2048, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.bObj   = createTex(2048, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.bAxis  = createTex(2048, 2,    GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.bTmp   = createTex(1024, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.bTmp2  = createTex(1024, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.bTmp3  = createTex(1024, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	for (int k = 0; k < 3; ++k) {
		g_lit.bBl[k]   = createTex(1024, 512, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
		g_lit.bBgl[k]  = createTex(1024, 512, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
		g_lit.bObjl[k] = createTex(1024, 512, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	}
	g_lit.bRt = createTex(2048, 1024, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE);
	g_lit.bisonZeroed = false;

	if (!buildCachedProgram("bison_compose",  kFullVS, kSfGlsl_bison_compose_ps,  kSfSamplers_bison, g_lit.bCompose)) return false;
	if (!buildCachedProgram("bison_axis",     kFullVS, kSfGlsl_bison_axis_ps,     kSfSamplers_bison, g_lit.bAxisP))   return false;
	if (!buildCachedProgram("bison_cascadah", kFullVS, kSfGlsl_bison_cascadah_ps, kSfSamplers_bison, g_lit.bBlurH))   return false;
	if (!buildCachedProgram("bison_cascadav", kFullVS, kSfGlsl_bison_cascadav_ps, kSfSamplers_bison, g_lit.bBlurV))   return false;
	if (!buildCachedProgram("bison_main",     kFullVS, kSfGlsl_bison_main_ps,     kSfSamplers_bison, g_lit.bMain))    return false;
	buildCachedProgram("bison_fast_main",     kFullVS, kSfGlsl_bison_fast_main_ps, kSfSamplers_bison, g_lit.bFastMain);
	return true;
}

static GLuint presentBison(const uint32_t* cpuFrame, const Sf2hdGpuLight* g) {
	const bool onGpu = Sf2hdFrameOnGpu() && Sf2hdGpuGetRt0() && Sf2hdGpuGetAux();
	GLuint fgTex  = onGpu ? Sf2hdGpuGetRt0() : g_lit.cpuFg;
	GLuint auxTex = onGpu ? Sf2hdGpuGetAux() : g_lit.cpuAux;
	if (!onGpu) {
		uploadCpuFallback(g_lit.cpuFg, cpuFrame, 1536, 896);
		uploadCpuFallback(g_lit.cpuAux, g->aux, 1536, 896);
	}
	GLuint rowsTex = uploadRows(g, false);

	if (!g_lit.bisonZeroed) {
		clearTexZero(g_lit.bTmp,  1024, 1024);
		clearTexZero(g_lit.bTmp2, 1024, 1024);
		clearTexZero(g_lit.bTmp3, 1024, 1024);
		for (int k = 0; k < 3; ++k) {
			clearTexZero(g_lit.bBl[k],   1024, 512);
			clearTexZero(g_lit.bBgl[k],  1024, 512);
			clearTexZero(g_lit.bObjl[k], 1024, 512);
		}
		g_lit.bisonZeroed = true;
	}

	gl_.Disable(GL_BLEND);
	gl_.Disable(GL_SCISSOR_TEST);
	gl_.Disable(GL_DEPTH_TEST);
	gl_.Disable(GL_CULL_FACE);

	memcpy(&g_lit.uC[0][0],  &g->c[0][0],      10 * 16);
	memcpy(&g_lit.uC[10][0], &g->lights[0][0], 16 * 16);
	memcpy(&g_lit.uC[26][0], &g->top[0][0],     3 * 16);
	memcpy(&g_lit.uC[30][0], &g->extra[0][0],   8 * 16);
	// v30f (SF2HD v1.0.6 SF2HD_LUZ_LIGERA): precompute screen-space lantern coordinates in c30..c37
	{
		const int nl = std::min(8, (int)(g->c[4][2] + 0.5f));
		const float* q = &g->rows[0][0];
		for (int l = 0; l < nl; ++l) {
			const float hy = g_lit.uC[30 + l][1] - 4.0f * g->c[0][0];
			const float fila = (hy + 0.5f) * 0.25f - 0.5f;
			const int r0 = (int)std::clamp(floorf(fila), 0.0f, 223.0f);
			const int r1 = std::min(r0 + 1, 223);
			const float t = std::clamp(fila - (float)r0, 0.0f, 1.0f);
			g_lit.uC[30 + l][0] = (g_lit.uC[30 + l][0] - 4.0f * (q[r0 * 4] + (q[r1 * 4] - q[r0 * 4]) * t)) * 1.25f;
			g_lit.uC[30 + l][1] = hy * 1.25f - 20.0f;
		}
	}
	memcpy(&g_lit.uC[70][0], &g->lcol[0][0],   16 * 16);

	const bool mirror = Sf2hdLightReflections() != 0;
	if (!mirror) g_lit.uC[3][1] = 0.0f; // MEDIA mode: zero floor reflection strength

	for (int i = 0; i < 16; ++i) bindTexUnit(i, 0, !(i <= 2 || i == 5 || i == 6 || i == 10));
	bindTexUnit(0, fgTex,       false);
	bindTexUnit(1, auxTex,      false);
	bindTexUnit(2, rowsTex,     false);
	bindTexUnit(3, g_lit.bS2,   true);
	bindTexUnit(4, g_lit.bRefl, true);

	// 1) Compose (MRT 3 when mirror enabled, single target otherwise)
	drawFullPass(g_lit.bScene, mirror ? g_lit.bBg : 0, mirror ? g_lit.bObj : 0, 1536, 896, g_lit.bCompose, 86);
	bindTexUnit(5, g_lit.bScene, false);

	if (mirror) {
		bindTexUnit(10, g_lit.bObj, false);
		drawFullPass(g_lit.bAxis, 0, 0, 1536, 2, g_lit.bAxisP, 86);

		// v30f (SF2HD v1.0.6): cascaded blur with levels 2 & 3 at 1/4 resolution!
		static const float kPq[6][4] = {
			{ 1.6f,   2.0f, 2.0f, 1.0f }, { 1.95f,  1.0f, 5.0f, 0.0f },
			{ 1.83f,  1.5f, 3.0f, 2.0f }, { 2.615f, 1.0f, 6.0f, 3.0f },
			{ 1.73f,  1.0f, 4.0f, 3.0f }, { 6.2f,   2.5f, 6.0f, 3.0f }
		};
		for (int e = 0; e < 6; ++e) {
			const int k = e / 2;
			const bool vert = (e & 1) != 0;
			const bool q4 = (k > 0);
			memcpy(&g_lit.uC[5][0], kPq[e], 16);
			bindTexUnit(15, vert ? g_lit.bTmp  : (k ? g_lit.bBl[k - 1]   : g_lit.bScene), true);
			bindTexUnit(14, vert ? g_lit.bTmp2 : (k ? g_lit.bBgl[k - 1]  : g_lit.bBg),    true);
			bindTexUnit(13, vert ? g_lit.bTmp3 : (k ? g_lit.bObjl[k - 1] : g_lit.bObj),   true);
			drawFullPass(vert ? g_lit.bBl[k]   : g_lit.bTmp,
			             vert ? g_lit.bBgl[k]  : g_lit.bTmp2,
			             vert ? g_lit.bObjl[k] : g_lit.bTmp3,
			             q4 ? 384 : 768, q4 ? 224 : 448,
			             vert ? g_lit.bBlurV : g_lit.bBlurH, 86);
		}
		bindTexUnit(6,  g_lit.bAxis,    false);
		bindTexUnit(7,  g_lit.bBl[0],   true);
		bindTexUnit(8,  g_lit.bBl[1],   true);
		bindTexUnit(9,  g_lit.bBl[2],   true);
		bindTexUnit(3,  g_lit.bBgl[0],  true);
		bindTexUnit(14, g_lit.bBgl[1],  true);
		bindTexUnit(15, g_lit.bBgl[2],  true);
		bindTexUnit(10, g_lit.bObj,     false);
		bindTexUnit(11, g_lit.bObjl[0], true);
		bindTexUnit(12, g_lit.bObjl[1], true);
		bindTexUnit(13, g_lit.bObjl[2], true);
	}

	// 4) Main + reflections + tonemap (1280x720 in MEDIA, 1536x896 in ALTA)
	const bool fastBison = (!mirror && g_lit.bFastMain.prog);
	g_lit.lastOutW = fastBison ? 1280 : 1536;
	g_lit.lastOutH = fastBison ? 720 : 896;
	drawFullPass(g_lit.bRt, 0, 0, g_lit.lastOutW, g_lit.lastOutH, fastBison ? g_lit.bFastMain : g_lit.bMain, 86);

	// 5) Impact particles with Bison wet-floor reflection (mode 2)
	runFxPass(g_lit.bRt, g, auxTex, rowsTex, g_lit.bRefl, 3412.0f, 1152.0f, g->fx_s2y, 640.0f);
	return g_lit.fxOut ? g_lit.fxOut : g_lit.bRt;
}

// =========================================================================
// Pipeline 3: Fighters (12 stages + planar reflections + Sagat sun + Blanka rays)
// =========================================================================
static bool initFighters() {
	g_lit.cRt = createTex(2048, 1024, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE);
	if (!buildCachedProgram("fighters_main", kFullVS, kSfGlsl_fighters_main_ps, kSfSamplers_fighters, g_lit.cMain))
		return false;
	// Specialized zero-spill fast variants for Switch MEDIA (60 FPS stock) lighting
	buildCachedProgram("fighters_fast_base",   kFullVS, kSfGlsl_fighters_fast_base_ps,   kSfSamplers_fighters, g_lit.cFastBase);
	buildCachedProgram("fighters_fast_honda",  kFullVS, kSfGlsl_fighters_fast_honda_ps,  kSfSamplers_fighters, g_lit.cFastHonda);
	buildCachedProgram("fighters_fast_blanka", kFullVS, kSfGlsl_fighters_fast_blanka_ps, kSfSamplers_fighters, g_lit.cFastBlanka);
	buildCachedProgram("fighters_fast_ken",    kFullVS, kSfGlsl_fighters_fast_ken_ps,    kSfSamplers_fighters, g_lit.cFastKen);
	buildCachedProgram("fighters_fast_sagat",  kFullVS, kSfGlsl_fighters_fast_sagat_ps,  kSfSamplers_fighters, g_lit.cFastSagat);

	const int n = Sf2hdLightPackCount();

	// Load ALL stage reflection, sun, LUT, and rays PNGs in parallel across 3 Switch CPU cores!
	struct TexJob { int kind; int pack; std::string path; };
	std::vector<TexJob> jobs;
	for (int i = 0; i < n; ++i) {
		if (const char* mp = Sf2hdLightReflMap(i)) jobs.push_back({ 0, i, mp });
		const char* smp = Sf2hdLightSunMap(i);
		const char* slp = Sf2hdLightSunLut(i);
		if (smp && slp) { jobs.push_back({ 1, i, smp }); jobs.push_back({ 2, i, slp }); }
		if (const char* rmp = Sf2hdLightRaysMap(i)) jobs.push_back({ 3, i, rmp });
	}
	std::vector<std::string> paths;
	paths.reserve(jobs.size());
	for (auto& j : jobs) paths.push_back(j.path);
	std::vector<GLuint> txs;
	std::vector<std::pair<int, int>> szs;
	if (!paths.empty()) loadPngsParallel(paths, txs, &szs);

	bool reflImgsOk = true, sunImgsOk = true;
	for (size_t k = 0; k < jobs.size(); ++k) {
		const auto& j = jobs[k];
		if (!txs[k]) {
			if (j.kind == 0) reflImgsOk = false;
			else if (j.kind == 1 || j.kind == 2) sunImgsOk = false;
			continue;
		}
		if (j.kind == 0) { g_lit.cMaps[j.pack] = txs[k]; g_lit.cMapSz[j.pack] = szs[k]; }
		else if (j.kind == 1) { g_lit.cSunMaps[j.pack] = txs[k]; g_lit.cSunSz[j.pack] = szs[k]; }
		else if (j.kind == 2) { g_lit.cSunLuts[j.pack] = txs[k]; }
		else if (j.kind == 3) { g_lit.cRayMaps[j.pack] = txs[k]; g_lit.cRaySz[j.pack] = szs[k]; }
	}

	// 3a) Planar reflection targets & shaders
	{
		bool ok = reflImgsOk;
		if (ok && !g_lit.cMaps.empty()) {
			g_lit.cAxis = createTex(2048, 2, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
			for (int k = 0; k < 2; ++k) {
				g_lit.cMir[k] = createTex(2048, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
				g_lit.cTmp[k] = createTex(1024, 512,  GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
				for (int l = 0; l < 3; ++l)
					g_lit.cLev[l][k] = createTex(1024, 512, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
			}
			ok = buildCachedProgram("fighters_axis",   kFullVS, kSfGlsl_fighters_axis_ps,   kSfSamplers_fighters, g_lit.cAxisP) &&
			     buildCachedProgram("fighters_mirror", kFullVS, kSfGlsl_fighters_mirror_ps, kSfSamplers_fighters, g_lit.cMirrorP) &&
			     buildCachedProgram("fighters_rblur",  kFullVS, kSfGlsl_fighters_rblur_ps,  kSfSamplers_fighters, g_lit.cBlurP);
		}
		g_lit.reflOk = ok && !g_lit.cMaps.empty();
	}

	// 3b) Sagat Buddha Sun targets & shaders
	{
		bool ok = sunImgsOk;
		if (ok && !g_lit.cSunMaps.empty()) {
			g_lit.cSunSrc  = createTex(512, 256, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
			g_lit.cSunRays = createTex(512, 256, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
			g_lit.cSunVis  = createTex(1,   1,   GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
			ok = buildCachedProgram("fighters_sol_src",  kFullVS, kSfGlsl_fighters_sol_src_ps,  kSfSamplers_fighters, g_lit.cSunSrcP) &&
			     buildCachedProgram("fighters_sol_rays", kFullVS, kSfGlsl_fighters_sol_rays_ps, kSfSamplers_fighters, g_lit.cSunRaysP) &&
			     buildCachedProgram("fighters_sol_vis",  kFullVS, kSfGlsl_fighters_sol_vis_ps,  kSfSamplers_fighters, g_lit.cSunVisP);
		}
		g_lit.sunOk = ok && !g_lit.cSunMaps.empty();
	}
	return true;
}

static GLuint presentFighters(const uint32_t* cpuFrame, const Sf2hdGpuLight* g) {
	const bool onGpu = Sf2hdFrameOnGpu() && Sf2hdGpuGetRt0() && Sf2hdGpuGetAux();
	GLuint fgTex     = onGpu ? Sf2hdGpuGetRt0()    : g_lit.cpuFg;
	GLuint auxTex    = onGpu ? Sf2hdGpuGetAux()    : g_lit.cpuAux;
	GLuint behindTex = onGpu ? Sf2hdGpuGetBehind() : g_lit.cpuBehind;
	if (!onGpu) {
		uploadCpuFallback(g_lit.cpuFg, cpuFrame, 1536, 896);
		uploadCpuFallback(g_lit.cpuAux, g->aux, 1536, 896);
	}

	gl_.Disable(GL_BLEND);
	gl_.Disable(GL_SCISSOR_TEST);
	gl_.Disable(GL_DEPTH_TEST);
	gl_.Disable(GL_CULL_FACE);

	memcpy(&g_lit.uC[0][0],  &g->c[0][0],      10 * 16);
	memcpy(&g_lit.uC[10][0], &g->lights[0][0], 16 * 16);
	memcpy(&g_lit.uC[26][0], &g->top[0][0],     3 * 16);
	memcpy(&g_lit.uC[30][0], &g->extra[0][0],  16 * 16);
	memcpy(&g_lit.uC[46][0], &g->zone[0][0],    8 * 16);

	const bool wantMirror = Sf2hdLightReflections() != 0;
	auto mapIt = g_lit.cMaps.find(g->pack);
	const bool refl = g_lit.reflOk && g->refl_on && (!wantMirror || (onGpu ? behindTex != 0 : g->behind != nullptr)) && mapIt != g_lit.cMaps.end();
	memcpy(&g_lit.uC[56][0], &g->refl[0][0], 8 * 16);
	if (!refl) {
		g_lit.uC[56][0] = 0.0f;
	} else {
		auto sz = g_lit.cMapSz[g->pack];
		g_lit.uC[60][0] = (float)sz.first;
		g_lit.uC[60][1] = (float)sz.second;
	}
	const bool mirror = refl && wantMirror;
	if (refl && !mirror) {
		g_lit.uC[56][3] = 0.0f;
		g_lit.uC[58][2] = 0.0f;
	}

	auto sunIt = g_lit.cSunMaps.find(g->pack);
	const bool sun = g_lit.sunOk && g->sun_on && sunIt != g_lit.cSunMaps.end();
	memcpy(&g_lit.uC[64][0], &g->sun[0][0], 3 * 16);
	if (!sun) {
		g_lit.uC[64][0] = 0.0f;
	} else {
		auto sz = g_lit.cSunSz[g->pack];
		g_lit.uC[65][2] = (float)sz.first;
		g_lit.uC[65][3] = (float)sz.second;
	}

	// v30f (SF2HD v1.0.6 SF2HD_LUZ_LIGERA): sRows ALWAYS carries dynamic lights at texels 224..255!
	if (refl && !onGpu && g->behind) uploadCpuFallback(g_lit.cpuBehind, g->behind, 1536, 896);
	GLuint rowsTex = uploadRows(g, true);

	bindTexUnit(0, fgTex, false);
	bindTexUnit(1, auxTex, false);
	bindTexUnit(3, rowsTex, false);

	// 1) Sagat Buddha Sun passes (384x224 + 1x1)
	if (sun) {
		bindTexUnit(8, sunIt->second, true);
		bindTexUnit(11, g_lit.cSunLuts[g->pack], true);
		drawFullPass(g_lit.cSunSrc, 0, 0, 384, 224, g_lit.cSunSrcP, 91);
		drawFullPass(g_lit.cSunVis, 0, 0, 1, 1, g_lit.cSunVisP, 91);
		bindTexUnit(12, g_lit.cSunSrc, true);
		drawFullPass(g_lit.cSunRays, 0, 0, 384, 224, g_lit.cSunRaysP, 91);
		bindTexUnit(12, 0, true);
		bindTexUnit(9, g_lit.cSunRays, true);
		bindTexUnit(10, g_lit.cSunVis, false);
	}

	// 2) Planar floor reflections (only when ALTA lighting enabled)
	if (refl) {
		bindTexUnit(2, behindTex, false);
		bindTexUnit(3, rowsTex, false);
		bindTexUnit(4, mapIt->second, true);

		if (mirror) {
			drawFullPass(g_lit.cAxis, 0, 0, 1536, 1, g_lit.cAxisP, 91);

			int ry0 = std::clamp((int)floorf(g->refl[0][1]) - 256, 0, 896);
			int ry1 = ry0 / 2;
			auto clearTop = [&](GLuint tex, int w, int h, int rows) {
				if (!tex || rows <= 0) return;
				gl_.BindFramebuffer(GL_FRAMEBUFFER, g_lit.fbo);
				gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
				gl_.Viewport(0, 0, w, h);
				gl_.Enable(GL_SCISSOR_TEST);
				gl_.Scissor(0, 0, w, rows);
				gl_.ClearColor(0.0f, 0.0f, 0.0f, 0.0f);
				gl_.Clear(GL_COLOR_BUFFER_BIT);
			};
			for (int k = 0; k < 2; ++k) {
				clearTop(g_lit.cMir[k], 2048, 1024, ry0);
				clearTop(g_lit.cTmp[k], 1024, 512, ry1);
				for (int l = 0; l < 3; ++l) clearTop(g_lit.cLev[l][k], 1024, 512, ry1);
			}

			// Scissor rows ry0..895 (exact match in OpenGL top-down FBO!)
			gl_.Enable(GL_SCISSOR_TEST);
			gl_.Scissor(0, ry0, 1536, 896 - ry0);
			bindTexUnit(5, g_lit.cAxis, false);
			drawFullPass(g_lit.cMir[0], g_lit.cMir[1], 0, 1536, 896, g_lit.cMirrorP, 91);

			gl_.Scissor(0, ry1, 768, 448 - ry1);
			static const float kTot[4][2] = { { 0.0f, 0.0f }, { 1.12f, 8.0f }, { 1.76f, 22.4f }, { 2.56f, 51.2f } };
			static const float kPaso[3][2] = { { 4.0f, 5.0f }, { 11.0f, 5.0f }, { 26.0f, 4.0f } };
			for (int l = 0; l < 3; ++l) {
				float sx = sqrtf(kTot[l + 1][0] * kTot[l + 1][0] - kTot[l][0] * kTot[l][0]);
				float sy = sqrtf(kTot[l + 1][1] * kTot[l + 1][1] - kTot[l][1] * kTot[l][1]);
				const bool q4 = (l > 0);
				const int aw = q4 ? 384 : 768, ah = q4 ? 224 : 448;
				gl_.Scissor(0, q4 ? (ry1 / 2) : ry1, aw, ah - (q4 ? (ry1 / 2) : ry1));
				GLuint inA = l ? g_lit.cLev[l - 1][0] : g_lit.cMir[0];
				GLuint inB = l ? g_lit.cLev[l - 1][1] : g_lit.cMir[1];
				g_lit.uC[54][0] = 1.0f; g_lit.uC[54][1] = 0.0f;
				g_lit.uC[54][2] = (q4 && l == 2) ? 4.0f : (l == 2 ? 2.4f : 2.0f);
				g_lit.uC[54][3] = ((l == 2 && !q4) ? 2.0f : 1.0f) + (q4 ? 100.0f : 0.0f);
				g_lit.uC[55][0] = sx; g_lit.uC[55][1] = l ? (q4 && l == 2 ? 0.25f : 0.5f) : 1.0f;
				g_lit.uC[55][2] = (l ? 1024.0f : 2048.0f); g_lit.uC[55][3] = (l ? 512.0f : 1024.0f);
				bindTexUnit(14, inA, true);
				bindTexUnit(15, inB, true);
				drawFullPass(g_lit.cTmp[0], g_lit.cTmp[1], 0, aw, ah, g_lit.cBlurP, 91);

				g_lit.uC[54][0] = 0.0f; g_lit.uC[54][1] = 1.0f;
				g_lit.uC[54][2] = kPaso[l][0]; g_lit.uC[54][3] = kPaso[l][1] + (q4 ? 100.0f : 0.0f);
				g_lit.uC[55][0] = sy; g_lit.uC[55][1] = q4 ? 0.25f : 0.5f;
				g_lit.uC[55][2] = 1024.0f; g_lit.uC[55][3] = 512.0f;
				bindTexUnit(14, g_lit.cTmp[0], true);
				bindTexUnit(15, g_lit.cTmp[1], true);
				drawFullPass(g_lit.cLev[l][0], g_lit.cLev[l][1], 0, aw, ah, g_lit.cBlurP, 91);
			}
			gl_.Disable(GL_SCISSOR_TEST);
			bindTexUnit(6, g_lit.cMir[0], true);
			bindTexUnit(7, g_lit.cMir[1], true);
			for (int l = 0; l < 3; ++l) {
				bindTexUnit(8 + 2 * l, g_lit.cLev[l][0], true);
				bindTexUnit(9 + 2 * l, g_lit.cLev[l][1], true);
			}
		}
	}

	// 3) Blanka Jungle Rays
	auto ryIt = g_lit.cRayMaps.find(g->pack);
	const bool rays = g->rays_on && ryIt != g_lit.cRayMaps.end();
	memcpy(&g_lit.uC[86][0], &g->rays[0][0], 5 * 16);
	if (!rays) {
		g_lit.uC[86][0] = 0.0f;
	} else {
		g_lit.uC[88][2] = (float)g_lit.cRaySz[g->pack].first;
		g_lit.uC[88][3] = (float)g_lit.cRaySz[g->pack].second;
		bindTexUnit(14, ryIt->second, true);
	}

	// 4) Main pass (720p zero-spill specialized fast shader in MEDIA mode, full 1536x896 PC-exact shader in ALTA mode)
	const LitProg* mainProg = &g_lit.cMain;
	bool usedFast = false;
	if (!wantMirror) {
		if (sun && g_lit.cFastSagat.prog)                                            { mainProg = &g_lit.cFastSagat;  usedFast = true; }
		else if (rays && g->rays[4][3] >= 1.5f && g->rays[4][3] < 2.5f && g_lit.cFastHonda.prog)  { mainProg = &g_lit.cFastHonda;  usedFast = true; }
		else if (rays && g->rays[4][3] < 1.5f && g_lit.cFastBlanka.prog)             { mainProg = &g_lit.cFastBlanka; usedFast = true; }
		else if (rays && g->rays[4][3] > 2.5f && g_lit.cFastKen.prog)                { mainProg = &g_lit.cFastKen;    usedFast = true; }
		else if (g_lit.cFastBase.prog)                                               { mainProg = &g_lit.cFastBase;   usedFast = true; }
	}
	if (usedFast) bindTexUnit(0, fgTex, true); // bilinear sample 1536x896 art cleanly into 1280x720
	g_lit.lastOutW = usedFast ? 1280 : 1536;
	g_lit.lastOutH = usedFast ? 720 : 896;
	drawFullPass(g_lit.cRt, 0, 0, g_lit.lastOutW, g_lit.lastOutH, *mainProg, 91);

	// 5) Impact particles
	float mw = 0.0f, mh = 0.0f;
	if (refl) { auto sz = g_lit.cMapSz[g->pack]; mw = (float)sz.first; mh = (float)sz.second; }
	runFxPass(g_lit.cRt, g, auxTex, refl ? rowsTex : 0, refl ? mapIt->second : 0,
	          mw, mh, refl ? g->refl[0][2] : 0.0f, refl ? g->refl[0][1] : 0.0f);
	return g_lit.fxOut ? g_lit.fxOut : g_lit.cRt;
}

static const char* const kFxCompHalfPS = R"GLSL(
#version 330 core
uniform sampler2D sLit;
uniform sampler2D sAcc0;
uniform sampler2D sAcc1;
uniform sampler2D sRows;
uniform sampler2D sMap;
uniform vec4 uC[96];
#define cPar uC[0]
#define cMap uC[1]
layout(location=0) out vec4 FragColor0;

vec3 satura(vec3 e) {
	float m = max(e.r, max(e.g, e.b));
	return e * ((1.0 - exp(-m)) / max(m, 1e-6));
}
vec2 piso(vec2 h) {
	if (cPar.y > 1.5) {
		float rowf = (h.y + 0.5) * 0.25 - 0.5;
		float r0 = clamp(floor(rowf), 0.0, 223.0), r1 = min(r0 + 1.0, 223.0), t = clamp(rowf - r0, 0.0, 1.0);
		float x = mix(textureLod(sRows, vec2((r0 + 0.5) / 256.0, 0.5), 0.0).x,
		              textureLod(sRows, vec2((r1 + 0.5) / 256.0, 0.5), 0.0).x, t);
		vec2 uv = vec2(h.x + 4.0 * x, h.y + 4.0 * cMap.z);
		if (uv.x < 0.0 || uv.y < 0.0 || uv.x >= cMap.x || uv.y >= cMap.y) return vec2(0.0);
		return vec2(textureLod(sMap, (uv + 0.5) / cMap.xy, 0.0).r, 0.0);
	}
	float r = floor(h.y * 0.25);
	vec4 ri = textureLod(sRows, vec2((r + 0.5) / 256.0, 0.5), 0.0);
	if (ri.z < 0.5) return vec2(0.0);
	float u = h.x + 4.0 * ri.x; if (cMap.z > 0.0 && u >= cMap.z) u -= cMap.z;
	float v = 4.0 * ri.y + (h.y - 4.0 * r);
	if (u < 0.0 || u >= cMap.x || v < 0.0 || v >= cMap.y) return vec2(0.0);
	vec3 mk = textureLod(sMap, (vec2(u, v) + 0.5) / cMap.xy, 0.0).rgb;
	return vec2(mk.r * mk.b, mk.g);
}
void main() {
	vec2 p = floor(gl_FragCoord.xy);
	vec3 o = textureLod(sLit, (p + 0.5) / vec2(2048.0, 1024.0), 0.0).rgb;
	o = o * o;
	vec2 h = floor(gl_FragCoord.xy * vec2(1.2, 1.2444444444));
	int nd = int(cPar.w);
	for (int k = 0; k < 4; ++k) {
		if (k < nd) {
			vec4 dp = uC[2 + k];
			vec2 q = h + 0.5 - dp.xy;
			o *= 1.0 - dp.z * exp(-dot(q, q) * dp.w);
		}
	}
	vec2 huv = (gl_FragCoord.xy * vec2(0.6, 0.6222222222)) / vec2(1024.0, 512.0);
	vec4 a0 = textureLod(sAcc0, huv, 0.0);
	vec4 a1 = textureLod(sAcc1, huv, 0.0);
	if (cPar.y > 0.5 && h.y >= cPar.x) {
		vec2 mk = piso(h);
		if (mk.x > 0.0005) {
			vec3 rf = a1.rgb * 0.40
			        + (textureLod(sAcc1, huv + vec2(0.0, 2.0 / 512.0), 0.0).rgb
			         + textureLod(sAcc1, huv - vec2(0.0, 2.0 / 512.0), 0.0).rgb) * 0.30;
			o += (1.0 - clamp(o, 0.0, 1.0)) * satura(rf * (cPar.z * mk.x * (0.6 + 0.4 * mk.y)));
		}
	}
	o = clamp(o, 0.0, 1.0) * exp(-a0.a);
	o += (1.0 - o) * satura(a0.rgb);
	o += (1.0 - o) * (1.0 - exp(-a1.a));
	FragColor0 = vec4(sqrt(max(o, vec3(0.0))), 1.0);
}
)GLSL";

static bool initFx() {
	g_lit.fxAcc[0]     = createTex(2048, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.fxAcc[1]     = createTex(2048, 1024, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.fxAccHalf[0] = createTex(1024, 512,  GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.fxAccHalf[1] = createTex(1024, 512,  GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
	g_lit.fxRt         = createTex(2048, 1024, GL_RGBA8,   GL_RGBA, GL_UNSIGNED_BYTE);
	if (!buildCachedProgram("fx_ps",        kFxVS,   kSfGlsl_fx_fx_ps,   kSfSamplers_fx, g_lit.fxPs))       return false;
	if (!buildCachedProgram("fx_psB",       kFxVS,   kSfGlsl_fx_fxb_ps,  kSfSamplers_fx, g_lit.fxPsB))      return false;
	if (!buildCachedProgram("fx_comp",      kFullVS, kSfGlsl_fx_comp_ps, kSfSamplers_fx, g_lit.fxComp))     return false;
	buildCachedProgram("fx_comp_half",      kFullVS, kFxCompHalfPS,      kSfSamplers_fx, g_lit.fxCompHalf);

	gl_.GenVertexArrays(1, &g_lit.fxVao);
	gl_.BindVertexArray(g_lit.fxVao);
	gl_.GenBuffers(1, &g_lit.fxVbo);
	gl_.BindBuffer(GL_ARRAY_BUFFER, g_lit.fxVbo);
	gl_.GenBuffers(1, &g_lit.fxEbo);
	gl_.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_lit.fxEbo);
	for (int i = 0; i < 4; ++i) {
		gl_.EnableVertexAttribArray((GLuint)i);
		gl_.VertexAttribPointer((GLuint)i, 4, GL_FLOAT, GL_FALSE, 16 * sizeof(float), (void*)(size_t)(i * 16));
	}
	gl_.BindVertexArray(0);
	return true;
}

} // namespace

bool Sf2hdLitInitAll(void (*step)(int done, int total)) {
	if (g_lit.initialized) return g_lit.ready;
	const int n = Sf2hdLightPackCount();
	if (n <= 0) {
		return false;
	}
	g_lit.initialized = true;
	if (!gl_.load()) return false;

	const uint64_t t0 = litNowUs();

	// Shared FBO, fullscreen quad VAO/VBO, Sampler Objects, and fallback textures
	gl_.GenFramebuffers(1, &g_lit.fbo);
	gl_.GenSamplers(1, &g_lit.sampPoint);
	gl_.SamplerParameteri(g_lit.sampPoint, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	gl_.SamplerParameteri(g_lit.sampPoint, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	gl_.SamplerParameteri(g_lit.sampPoint, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	gl_.SamplerParameteri(g_lit.sampPoint, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	gl_.GenSamplers(1, &g_lit.sampLinear);
	gl_.SamplerParameteri(g_lit.sampLinear, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	gl_.SamplerParameteri(g_lit.sampLinear, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	gl_.SamplerParameteri(g_lit.sampLinear, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	gl_.SamplerParameteri(g_lit.sampLinear, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	static const float kQuad[8] = { -1.0f, -1.0f,  1.0f, -1.0f,  -1.0f, 1.0f,  1.0f, 1.0f };
	gl_.GenVertexArrays(1, &g_lit.fullVao);
	gl_.BindVertexArray(g_lit.fullVao);
	gl_.GenBuffers(1, &g_lit.fullVbo);
	gl_.BindBuffer(GL_ARRAY_BUFFER, g_lit.fullVbo);
	gl_.BufferData(GL_ARRAY_BUFFER, sizeof(kQuad), kQuad, GL_STATIC_DRAW);
	gl_.EnableVertexAttribArray(0);
	gl_.VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
	gl_.BindVertexArray(0);

	g_lit.cpuFg     = createTex(2048, 1024, GL_RGBA8,   GL_BGRA, GL_UNSIGNED_BYTE);
	g_lit.cpuAux    = createTex(2048, 1024, GL_RGBA8,   GL_BGRA, GL_UNSIGNED_BYTE);
	g_lit.cpuBehind = createTex(2048, 1024, GL_RGBA8,   GL_BGRA, GL_UNSIGNED_BYTE);
	for (int k = 0; k < 4; ++k) g_lit.rows[k] = createTex(256, 1, GL_RGBA32F, GL_RGBA, GL_FLOAT);

	int total = 0, done = 0;
	bool anyC = false;
	for (int i = 0; i < n; ++i) {
		if (!Sf2hdLightPackDirAt(i)) continue;
		if (strcmp(Sf2hdLightPackKind(i), "fighters") == 0) { if (!anyC) { anyC = true; ++total; } }
		else ++total;
	}
	if (Sf2hdLightFxShader()) ++total;
	if (step) step(0, total);

	bool all = true;
	bool triedC = false;
	g_lit.bisonPack = -1;
	for (int i = 0; i < n; ++i) {
		const char* dir = Sf2hdLightPackDirAt(i);
		if (!dir) continue;
		const char* kind = Sf2hdLightPackKind(i);
		if (strcmp(kind, "fighters") == 0) {
			if (!triedC) {
				triedC = true;
				g_lit.fightersOk = initFighters();
				if (!g_lit.fightersOk) all = false;
				if (step) step(++done, total);
			}
		} else if (strcmp(kind, "bison") == 0) {
			g_lit.bisonOk = initBison(dir);
			g_lit.bisonPack = i;
			if (!g_lit.bisonOk) all = false;
			if (step) step(++done, total);
		} else {
			g_lit.guileOk = initGuile(dir);
			if (!g_lit.guileOk) all = false;
			if (step) step(++done, total);
		}
	}

	if (Sf2hdLightFxShader()) {
		g_lit.fxOk = initFx();
		if (step) step(++done, total);
	}

	g_lit.ready = all && (g_lit.fightersOk || g_lit.guileOk || g_lit.bisonOk);
	if (g_lit.ready) {
		// Pre-warm ALL compiled lighting & FX shaders with REAL bound textures (RGBA8/RGBA16F/RGBA32F),
		// real FBO formats, and real additive blending so Mesa nouveau compiles 100% of GPU pipeline
		// variants right here at boot (eliminates first-fight & first-fireball shader stutter!).
		memset(g_lit.uC, 0, sizeof(g_lit.uC));
		g_lit.uC[0][0] = 1.0f; g_lit.uC[0][1] = 1.0f; g_lit.uC[0][2] = 1.0f; g_lit.uC[0][3] = 1.0f;
		g_lit.uC[1][0] = 2048.0f; g_lit.uC[1][1] = 1024.0f; g_lit.uC[1][2] = 1.0f; g_lit.uC[1][3] = 1.0f;
		gl_.Disable(GL_BLEND);
		gl_.Disable(GL_SCISSOR_TEST);
		gl_.Disable(GL_DEPTH_TEST);
		GLuint dummy16f = createTex(4, 4, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);
		for (int i = 0; i < 16; ++i) bindTexUnit(i, (i == 2 || i == 3) ? g_lit.rows[0] : g_lit.cpuFg, (i >= 4));
		auto warm1 = [&](GLuint rt, const LitProg& p, int nc) {
			if (rt && p.prog) drawFullPass(rt, 0, 0, 2, 2, p, nc);
		};
		auto warm2 = [&](GLuint rt0, GLuint rt1, const LitProg& p, int nc) {
			if (rt0 && rt1 && p.prog) drawFullPass(rt0, rt1, 0, 2, 2, p, nc);
		};
		auto warm3 = [&](GLuint rt0, GLuint rt1, GLuint rt2, const LitProg& p, int nc) {
			if (rt0 && rt1 && rt2 && p.prog) drawFullPass(rt0, rt1, rt2, 2, 2, p, nc);
		};
		if (g_lit.fightersOk) {
			warm1(g_lit.cRt, g_lit.cMain, 91);
			bindTexUnit(0, g_lit.cpuFg, true);
			warm1(g_lit.cRt, g_lit.cFastBase, 91);
			warm1(g_lit.cRt, g_lit.cFastHonda, 91);
			warm1(g_lit.cRt, g_lit.cFastBlanka, 91);
			warm1(g_lit.cRt, g_lit.cFastKen, 91);
			warm1(g_lit.cRt, g_lit.cFastSagat, 91);
			bindTexUnit(0, g_lit.cpuFg, false);
			if (g_lit.reflOk) {
				warm1(g_lit.cAxis, g_lit.cAxisP, 91);
				warm2(g_lit.cMir[0], g_lit.cMir[1], g_lit.cMirrorP, 91);
				warm2(g_lit.cTmp[0], g_lit.cTmp[1], g_lit.cBlurP, 91);
			}
			if (g_lit.sunOk) {
				warm1(g_lit.cSunSrc, g_lit.cSunSrcP, 91);
				warm1(g_lit.cSunRays, g_lit.cSunRaysP, 91);
				warm1(g_lit.cSunVis, g_lit.cSunVisP, 91);
			}
		}
		if (g_lit.guileOk) {
			warm1(g_lit.gSunVis, g_lit.gSun, 86);
			warm1(g_lit.gGlint, g_lit.gGlintP, 86);
			warm1(g_lit.gGlintHalf, g_lit.gFastGlintP, 86);
			for (int k = 0; k < 3; ++k) warm1(g_lit.gQ[k], g_lit.gQProg[k], 86);
			warm1(g_lit.gRt, g_lit.gMain, 86);
			warm1(g_lit.gRt, g_lit.gFastMain, 86);
		}
		if (g_lit.bisonOk) {
			warm1(g_lit.bScene, g_lit.bCompose, 86);
			warm3(g_lit.bScene, g_lit.bBg, g_lit.bObj, g_lit.bCompose, 86);
			warm1(g_lit.bAxis, g_lit.bAxisP, 86);
			warm3(g_lit.bTmp, g_lit.bTmp2, g_lit.bTmp3, g_lit.bBlurH, 86);
			warm3(g_lit.bBl[0], g_lit.bBgl[0], g_lit.bObjl[0], g_lit.bBlurV, 86);
			warm1(g_lit.bRt, g_lit.bMain, 86);
			warm1(g_lit.bRt, g_lit.bFastMain, 86);
		}
		if (g_lit.fxOk) {
			// Warm up fxPs and fxPsB with REAL additive GL_RGBA16F blending (eliminates first-fireball stutter!)
			const float wv[64] = {
				-1.0f,-1.0f,0,1, 4,4,2,2, 2,1,0,1, 1,0.5f,0.2f,1,
				 1.0f,-1.0f,0,1, 4,4,2,2, 2,1,0,1, 1,0.5f,0.2f,1,
				-1.0f, 1.0f,0,1, 4,4,2,2, 2,1,0,1, 1,0.5f,0.2f,1,
				 1.0f, 1.0f,0,1, 4,4,2,2, 2,1,0,1, 1,0.5f,0.2f,1
			};
			const uint16_t wi[6] = { 0, 1, 2, 2, 1, 3 };
			gl_.BindVertexArray(g_lit.fxVao);
			gl_.BindBuffer(GL_ARRAY_BUFFER, g_lit.fxVbo);
			gl_.BufferData(GL_ARRAY_BUFFER, sizeof(wv), wv, GL_STREAM_DRAW);
			gl_.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_lit.fxEbo);
			gl_.BufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(wi), wi, GL_STATIC_DRAW);
			gl_.Enable(GL_BLEND);
			gl_.BlendEquation(GL_FUNC_ADD);
			gl_.BlendFunc(GL_ONE, GL_ONE);
			GLuint accs[2] = { g_lit.fxAcc[0], g_lit.fxAccHalf[0] };
			for (GLuint acc : accs) {
				if (!acc) continue;
				gl_.BindFramebuffer(GL_FRAMEBUFFER, g_lit.fbo);
				gl_.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, acc, 0);
				gl_.Viewport(0, 0, 2, 2);
				gl_.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
				gl_.UseProgram(g_lit.fxPs.prog);
				gl_.DrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, nullptr);
				gl_.ColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);
				gl_.UseProgram(g_lit.fxPsB.prog);
				gl_.DrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, nullptr);
			}
			gl_.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
			gl_.Disable(GL_BLEND);
			bindTexUnit(1, dummy16f, true);
			bindTexUnit(2, dummy16f, true);
			warm1(g_lit.fxRt, g_lit.fxComp, 6);
			warm1(g_lit.fxRt, g_lit.fxCompHalf, 6);
		}
		delTex(dummy16f);
		gl_.BindFramebuffer(GL_FRAMEBUFFER, 0);
		gl_.BindVertexArray(0);
		gl_.UseProgram(0);
		for (int i = 0; i < 16; ++i) gl_.BindSampler((GLuint)i, 0);
		gl_.ActiveTexture(GL_TEXTURE0);
		if (gl_.Finish) gl_.Finish();
		Sf2hdSetLightGpuReady(1);
	}
	double ms = (double)(litNowUs() - t0) / 1000.0;
	printf("[SF2LIT] Dynamic lighting ready=%d (fighters=%d refl=%d sun=%d, guile=%d, bison=%d, fx=%d, binCache=%d) in %.0f ms\n",
	       (int)g_lit.ready, (int)g_lit.fightersOk, (int)g_lit.reflOk, (int)g_lit.sunOk,
	       (int)g_lit.guileOk, (int)g_lit.bisonOk, (int)g_lit.fxOk, (int)gl_.hasProgBin, ms);
	fflush(stdout);
	return g_lit.ready;
}

void Sf2hdLitShutdown() {
	if (!g_lit.initialized) return;
	Sf2hdSetLightGpuReady(0);
	for (int i = 0; i < 10; ++i) delTex(g_lit.gLayer[i]);
	delTex(g_lit.gRt); delTex(g_lit.gSunVis); delTex(g_lit.gGlint); delTex(g_lit.gGlintHalf);
	for (int k = 0; k < 3; ++k) delTex(g_lit.gQ[k]);
	delProg(g_lit.gMain); delProg(g_lit.gFastMain); delProg(g_lit.gSun); delProg(g_lit.gGlintP); delProg(g_lit.gFastGlintP);
	for (int k = 0; k < 3; ++k) delProg(g_lit.gQProg[k]);

	delTex(g_lit.bS2); delTex(g_lit.bRefl); delTex(g_lit.bRt);
	delTex(g_lit.bScene); delTex(g_lit.bBg); delTex(g_lit.bObj); delTex(g_lit.bAxis);
	delTex(g_lit.bTmp); delTex(g_lit.bTmp2); delTex(g_lit.bTmp3);
	for (int k = 0; k < 3; ++k) { delTex(g_lit.bBl[k]); delTex(g_lit.bBgl[k]); delTex(g_lit.bObjl[k]); }
	delProg(g_lit.bCompose); delProg(g_lit.bAxisP); delProg(g_lit.bBlurH); delProg(g_lit.bBlurV); delProg(g_lit.bMain); delProg(g_lit.bFastMain);

	delTex(g_lit.cRt); delTex(g_lit.cAxis);
	for (int k = 0; k < 2; ++k) {
		delTex(g_lit.cMir[k]); delTex(g_lit.cTmp[k]);
		for (int l = 0; l < 3; ++l) delTex(g_lit.cLev[l][k]);
	}
	delTex(g_lit.cSunSrc); delTex(g_lit.cSunRays); delTex(g_lit.cSunVis);
	for (auto& kv : g_lit.cMaps) delTex(kv.second);
	for (auto& kv : g_lit.cSunMaps) delTex(kv.second);
	for (auto& kv : g_lit.cSunLuts) delTex(kv.second);
	for (auto& kv : g_lit.cRayMaps) delTex(kv.second);
	g_lit.cMaps.clear(); g_lit.cSunMaps.clear(); g_lit.cSunLuts.clear(); g_lit.cRayMaps.clear();
	delProg(g_lit.cMain); delProg(g_lit.cFastBase); delProg(g_lit.cFastHonda);
	delProg(g_lit.cFastBlanka); delProg(g_lit.cFastKen); delProg(g_lit.cFastSagat);
	delProg(g_lit.cAxisP); delProg(g_lit.cMirrorP); delProg(g_lit.cBlurP);
	delProg(g_lit.cSunSrcP); delProg(g_lit.cSunRaysP); delProg(g_lit.cSunVisP);

	delTex(g_lit.fxAcc[0]); delTex(g_lit.fxAcc[1]); delTex(g_lit.fxAccHalf[0]); delTex(g_lit.fxAccHalf[1]); delTex(g_lit.fxRt);
	delProg(g_lit.fxPs); delProg(g_lit.fxPsB); delProg(g_lit.fxComp); delProg(g_lit.fxCompHalf);
	if (g_lit.fxVao) { gl_.DeleteVertexArrays(1, &g_lit.fxVao); g_lit.fxVao = 0; }
	if (g_lit.fxVbo) { gl_.DeleteBuffers(1, &g_lit.fxVbo); g_lit.fxVbo = 0; }
	if (g_lit.fxEbo) { gl_.DeleteBuffers(1, &g_lit.fxEbo); g_lit.fxEbo = 0; }

	delTex(g_lit.cpuFg); delTex(g_lit.cpuAux); delTex(g_lit.cpuBehind);
	for (int k = 0; k < 4; ++k) delTex(g_lit.rows[k]);
	if (g_lit.sampPoint)  { gl_.DeleteSamplers(1, &g_lit.sampPoint);  g_lit.sampPoint = 0; }
	if (g_lit.sampLinear) { gl_.DeleteSamplers(1, &g_lit.sampLinear); g_lit.sampLinear = 0; }
	if (g_lit.fullVao)    { gl_.DeleteVertexArrays(1, &g_lit.fullVao); g_lit.fullVao = 0; }
	if (g_lit.fullVbo)    { gl_.DeleteBuffers(1, &g_lit.fullVbo);      g_lit.fullVbo = 0; }
	if (g_lit.fbo)        { gl_.DeleteFramebuffers(1, &g_lit.fbo);     g_lit.fbo = 0; }

	g_lit.initialized = false;
	g_lit.ready = false;
}

bool Sf2hdLitIsReady() { return g_lit.ready; }
double Sf2hdLitLastMs() { return g_lit.lastMs; }
void Sf2hdLitOutputSize(int* outW, int* outH) {
	if (outW) *outW = g_lit.lastOutW;
	if (outH) *outH = g_lit.lastOutH;
}

extern const Sf2hdGpuLight* Sf2hdGetFx();

uint32_t Sf2hdLitPresent(const uint32_t* cpuFrame, int w, int h, bool paused) {
	if (!g_lit.ready || w != 1536 || h != 896) { g_lit.lastMs = 0.0; g_lit.lastOutTex = 0; return 0; }
	const Sf2hdGpuLight* g = Sf2hdGetLight();
	if (!g || !g->valid) {
		// Bloco 3: v1.0.7 2D-mode particles (efectos-2d/) even when Dynamic Lighting is OFF (Battery mode)
		const Sf2hdGpuLight* fx = Sf2hdGetFx();
		if (!fx || !g_lit.fxOk || (fx->fx_n <= 0 && fx->fx_ndips <= 0)) {
			g_lit.lastMs = 0.0; g_lit.lastOutTex = 0; return 0;
		}
		if (paused && g_lit.lastOutTex) { g_lit.lastMs = 0.0; return g_lit.lastOutTex; }
		const uint64_t t0 = litNowUs();
		const bool onGpu = Sf2hdFrameOnGpu() && Sf2hdGpuGetRt0();
		GLuint baseTex = onGpu ? Sf2hdGpuGetRt0() : g_lit.cpuFg;
		if (!onGpu) uploadCpuFallback(g_lit.cpuFg, cpuFrame, 1536, 896);
		gl_.Disable(GL_BLEND); gl_.Disable(GL_SCISSOR_TEST); gl_.Disable(GL_DEPTH_TEST); gl_.Disable(GL_CULL_FACE);
		runFxPass(baseTex, fx, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0.0f);
		const bool halfRes = (Sf2hdLightReflections() == 0 && g_lit.fxCompHalf.prog);
		g_lit.lastOutW = halfRes ? 1280 : 1536;
		g_lit.lastOutH = halfRes ? 720  : 896;
		gl_.BindFramebuffer(GL_FRAMEBUFFER, 0); gl_.BindVertexArray(0); gl_.UseProgram(0);
		gl_.Disable(GL_SCISSOR_TEST); gl_.Disable(GL_BLEND);
		for (int i = 0; i < 16; ++i) gl_.BindSampler((GLuint)i, 0);
		gl_.ActiveTexture(GL_TEXTURE0);
		g_lit.lastOutTex = g_lit.fxOut;
		g_lit.lastMs = (double)(litNowUs() - t0) / 1000.0;
		return g_lit.fxOut;
	}
	if (paused && g_lit.lastOutTex) { g_lit.lastMs = 0.0; return g_lit.lastOutTex; }

	const uint64_t t0 = litNowUs();
	g_lit.frameIdx++;
	GLuint outTex = 0;
	if (g_lit.bisonOk && g->pack == g_lit.bisonPack) {
		outTex = presentBison(cpuFrame, g);
	} else if (strcmp(Sf2hdLightPackKind(g->pack), "fighters") == 0) {
		if (g_lit.fightersOk) outTex = presentFighters(cpuFrame, g);
	} else if (g_lit.guileOk) {
		outTex = presentGuile(cpuFrame, g);
	}

	// Restore default framebuffer & unbind samplers cleanly
	gl_.BindFramebuffer(GL_FRAMEBUFFER, 0);
	gl_.BindVertexArray(0);
	gl_.UseProgram(0);
	gl_.Disable(GL_SCISSOR_TEST);
	gl_.Disable(GL_BLEND);
	for (int i = 0; i < 16; ++i) gl_.BindSampler((GLuint)i, 0);
	gl_.ActiveTexture(GL_TEXTURE0);

	g_lit.lastOutTex = outTex;
	g_lit.lastMs = (double)(litNowUs() - t0) / 1000.0;
	return outTex;
}
