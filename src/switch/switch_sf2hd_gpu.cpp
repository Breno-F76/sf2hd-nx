// Nintendo Switch OpenGL 4.5 Core GPU Texture Store & Hardware Compositor for SF2HD v1.0.5.
// Direct port of Alex Cruz's sf2hd_store_gpu.h + sf2hd_paint_gpu.h to OpenGL 3.3+ Core (switch-mesa).
#include "switch_sf2hd_gpu.h"
#include "switch_stage3d.h"
#include "core/sf2hd_gpu_list.h"

#ifdef __SWITCH__
#include <EGL/egl.h>
#include <switch.h>
#ifndef APIENTRY
#define APIENTRY
#endif
#endif
#include <GL/gl.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

// Exports from sf2hd_fbneo.cpp
extern bool Sf2hdStoreOn();
extern void Sf2hdStoreAccess(sf2hd::store_fn fn, void* user);
extern void Sf2hdStoreLog(const char* text);
extern int  Sf2hdGpuWanted();
extern void Sf2hdGpuPainter(const sf2hd::gpu_painter* p);
extern bool Sf2hdFrameOnGpu();
extern int  Sf2hdLightReflections();

// GL constants not always in minimal <GL/gl.h>
#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_ARRAY_BUFFER 0x8892
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#define GL_DYNAMIC_DRAW 0x88E8
#define GL_STREAM_DRAW 0x88E0
#define GL_STATIC_DRAW 0x88E4
#define GL_MAP_WRITE_BIT 0x0002
#define GL_MAP_UNSYNCHRONIZED_BIT 0x0020
#define GL_MAP_PERSISTENT_BIT 0x0040
#define GL_MAP_COHERENT_BIT 0x0080
#define GL_DYNAMIC_STORAGE_BIT 0x0100
#define GL_TEXTURE0 0x84C0
#define GL_TEXTURE1 0x84C1
#define GL_TEXTURE2 0x84C2
#define GL_TEXTURE3 0x84C3
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_BGRA 0x80E1
#define GL_RGBA8 0x8058
#endif
#ifndef GL_FRAMEBUFFER
#define GL_FRAMEBUFFER 0x8D40
#define GL_READ_FRAMEBUFFER 0x8CA8
#define GL_DRAW_FRAMEBUFFER 0x8CA9
#define GL_RENDERBUFFER 0x8D41
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_DEPTH_STENCIL_ATTACHMENT 0x821A
#define GL_DEPTH24_STENCIL8 0x88F0
#define GL_FUNC_ADD 0x8006
#define GL_STENCIL_TEST 0x0B90
#define GL_STENCIL_BUFFER_BIT 0x00000400
#define GL_DEPTH_BUFFER_BIT 0x00000100
#define GL_KEEP 0x1E00
#define GL_REPLACE 0x1E01
#endif

namespace {

// GL function pointers resolved via eglGetProcAddress
using PFN_BindTexture = void (APIENTRY*)(GLenum, GLuint);
using PFN_GenTextures = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_DeleteTextures = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_TexImage2D = void (APIENTRY*)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
using PFN_TexSubImage2D = void (APIENTRY*)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void*);
using PFN_TexParameteri = void (APIENTRY*)(GLenum, GLenum, GLint);
using PFN_ActiveTexture = void (APIENTRY*)(GLenum);
using PFN_Viewport = void (APIENTRY*)(GLint, GLint, GLsizei, GLsizei);
using PFN_ClearColor = void (APIENTRY*)(GLfloat, GLfloat, GLfloat, GLfloat);
using PFN_ClearStencil = void (APIENTRY*)(GLint);
using PFN_Clear = void (APIENTRY*)(GLbitfield);
using PFN_Enable = void (APIENTRY*)(GLenum);
using PFN_Disable = void (APIENTRY*)(GLenum);
using PFN_BlendEquationSeparate = void (APIENTRY*)(GLenum, GLenum);
using PFN_BlendFuncSeparate = void (APIENTRY*)(GLenum, GLenum, GLenum, GLenum);
using PFN_StencilFunc = void (APIENTRY*)(GLenum, GLint, GLuint);
using PFN_StencilOp = void (APIENTRY*)(GLenum, GLenum, GLenum);
using PFN_StencilMask = void (APIENTRY*)(GLuint);
using PFN_ColorMask = void (APIENTRY*)(GLboolean, GLboolean, GLboolean, GLboolean);
using PFN_DrawElements = void (APIENTRY*)(GLenum, GLsizei, GLenum, const void*);
using PFN_DrawElementsBaseVertex = void (APIENTRY*)(GLenum, GLsizei, GLenum, const void*, GLint);
using PFN_Scissor = void (APIENTRY*)(GLint, GLint, GLsizei, GLsizei);
using PFN_MapBufferRange = void* (APIENTRY*)(GLenum, ptrdiff_t, ptrdiff_t, GLbitfield);
using PFN_UnmapBuffer = GLboolean (APIENTRY*)(GLenum);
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
using PFN_Uniform4f = void (APIENTRY*)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
using PFN_Uniform4fv = void (APIENTRY*)(GLint, GLsizei, const GLfloat*);
using PFN_GenVertexArrays = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_BindVertexArray = void (APIENTRY*)(GLuint);
using PFN_DeleteVertexArrays = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_GenBuffers = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_BindBuffer = void (APIENTRY*)(GLenum, GLuint);
using PFN_BufferData = void (APIENTRY*)(GLenum, ptrdiff_t, const void*, GLenum);
using PFN_BufferSubData = void (APIENTRY*)(GLenum, ptrdiff_t, ptrdiff_t, const void*);
using PFN_BufferStorage = void (APIENTRY*)(GLenum, ptrdiff_t, const void*, GLbitfield);
using PFN_Finish = void (APIENTRY*)();
using PFN_DeleteBuffers = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_EnableVertexAttribArray = void (APIENTRY*)(GLuint);
using PFN_VertexAttribPointer = void (APIENTRY*)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
using PFN_GenFramebuffers = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_BindFramebuffer = void (APIENTRY*)(GLenum, GLuint);
using PFN_DeleteFramebuffers = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_FramebufferTexture2D = void (APIENTRY*)(GLenum, GLenum, GLenum, GLuint, GLint);
using PFN_FramebufferRenderbuffer = void (APIENTRY*)(GLenum, GLenum, GLenum, GLuint);
using PFN_GenRenderbuffers = void (APIENTRY*)(GLsizei, GLuint*);
using PFN_BindRenderbuffer = void (APIENTRY*)(GLenum, GLuint);
using PFN_RenderbufferStorage = void (APIENTRY*)(GLenum, GLenum, GLsizei, GLsizei);
using PFN_DeleteRenderbuffers = void (APIENTRY*)(GLsizei, const GLuint*);
using PFN_BlitFramebuffer = void (APIENTRY*)(GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum);

struct GL {
	PFN_BindTexture BindTexture = nullptr;
	PFN_GenTextures GenTextures = nullptr;
	PFN_DeleteTextures DeleteTextures = nullptr;
	PFN_TexImage2D TexImage2D = nullptr;
	PFN_TexSubImage2D TexSubImage2D = nullptr;
	PFN_TexParameteri TexParameteri = nullptr;
	PFN_ActiveTexture ActiveTexture = nullptr;
	PFN_Viewport Viewport = nullptr;
	PFN_ClearColor ClearColor = nullptr;
	PFN_ClearStencil ClearStencil = nullptr;
	PFN_Clear Clear = nullptr;
	PFN_Enable Enable = nullptr;
	PFN_Disable Disable = nullptr;
	PFN_BlendEquationSeparate BlendEquationSeparate = nullptr;
	PFN_BlendFuncSeparate BlendFuncSeparate = nullptr;
	PFN_StencilFunc StencilFunc = nullptr;
	PFN_StencilOp StencilOp = nullptr;
	PFN_StencilMask StencilMask = nullptr;
	PFN_ColorMask ColorMask = nullptr;
	PFN_DrawElements DrawElements = nullptr;
	PFN_DrawElementsBaseVertex DrawElementsBaseVertex = nullptr;
	PFN_Scissor Scissor = nullptr;
	PFN_MapBufferRange MapBufferRange = nullptr;
	PFN_UnmapBuffer UnmapBuffer = nullptr;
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
	PFN_Uniform4f Uniform4f = nullptr;
	PFN_Uniform4fv Uniform4fv = nullptr;
	PFN_GenVertexArrays GenVertexArrays = nullptr;
	PFN_BindVertexArray BindVertexArray = nullptr;
	PFN_DeleteVertexArrays DeleteVertexArrays = nullptr;
	PFN_GenBuffers GenBuffers = nullptr;
	PFN_BindBuffer BindBuffer = nullptr;
	PFN_BufferData BufferData = nullptr;
	PFN_BufferSubData BufferSubData = nullptr;
	PFN_BufferStorage BufferStorage = nullptr;
	PFN_Finish Finish = nullptr;
	PFN_DeleteBuffers DeleteBuffers = nullptr;
	PFN_EnableVertexAttribArray EnableVertexAttribArray = nullptr;
	PFN_VertexAttribPointer VertexAttribPointer = nullptr;
	PFN_GenFramebuffers GenFramebuffers = nullptr;
	PFN_BindFramebuffer BindFramebuffer = nullptr;
	PFN_DeleteFramebuffers DeleteFramebuffers = nullptr;
	PFN_FramebufferTexture2D FramebufferTexture2D = nullptr;
	PFN_FramebufferRenderbuffer FramebufferRenderbuffer = nullptr;
	PFN_GenRenderbuffers GenRenderbuffers = nullptr;
	PFN_BindRenderbuffer BindRenderbuffer = nullptr;
	PFN_RenderbufferStorage RenderbufferStorage = nullptr;
	PFN_DeleteRenderbuffers DeleteRenderbuffers = nullptr;
	PFN_BlitFramebuffer BlitFramebuffer = nullptr;

	bool load() {
#ifdef __SWITCH__
		auto get = [](const char* n) -> void* { return (void*)eglGetProcAddress(n); };
#define LD(x) x = reinterpret_cast<decltype(x)>(get("gl" #x)); if (!x) { printf("[SF2GPU] Missing gl%s\n", #x); return false; }
		LD(BindTexture); LD(GenTextures); LD(DeleteTextures); LD(TexImage2D); LD(TexSubImage2D);
		LD(TexParameteri); LD(ActiveTexture); LD(Viewport); LD(ClearColor); LD(ClearStencil); LD(Clear);
		LD(Enable); LD(Disable); LD(BlendEquationSeparate); LD(BlendFuncSeparate);
		LD(StencilFunc); LD(StencilOp); LD(StencilMask); LD(ColorMask); LD(DrawElements);
		LD(DrawElementsBaseVertex); LD(Scissor); LD(MapBufferRange); LD(UnmapBuffer);
		LD(CreateShader); LD(ShaderSource); LD(CompileShader); LD(GetShaderiv); LD(GetShaderInfoLog); LD(DeleteShader);
		LD(CreateProgram); LD(AttachShader); LD(LinkProgram); LD(GetProgramiv); LD(GetProgramInfoLog); LD(DeleteProgram);
		LD(UseProgram); LD(GetUniformLocation); LD(Uniform1i); LD(Uniform4f); LD(Uniform4fv);
		LD(GenVertexArrays); LD(BindVertexArray); LD(DeleteVertexArrays);
		LD(GenBuffers); LD(BindBuffer); LD(BufferData); LD(BufferSubData); LD(DeleteBuffers);
		BufferStorage = reinterpret_cast<PFN_BufferStorage>(get("glBufferStorage"));
		Finish = reinterpret_cast<PFN_Finish>(get("glFinish"));
		LD(EnableVertexAttribArray); LD(VertexAttribPointer);
		LD(GenFramebuffers); LD(BindFramebuffer); LD(DeleteFramebuffers);
		LD(FramebufferTexture2D); LD(FramebufferRenderbuffer);
		LD(GenRenderbuffers); LD(BindRenderbuffer); LD(RenderbufferStorage); LD(DeleteRenderbuffers);
		LD(BlitFramebuffer);
#undef LD
		return true;
#else
		return false;
#endif
	}
} g_gl;

// =========================================================================
// GLSL 330 Core shaders — direct 1:1 port of sfPaintHlsl (sf2hd_paint_gpu.h)
// =========================================================================
static const char* kPaintVS = R"GLSL(
#version 330 core
layout(location = 0) in vec4 aVert; // xy = dst px, zw = src px/uv
uniform vec4 uScr; // (2/w, 2/h, -1, -1) -> row 0 at bottom of FBO = v 0.0 (top-down exact match!)
uniform vec4 uInv; // (1/sw, 1/sh, 0, 0) or (1, 1, 0, 0)
out vec2 vT;
void main() {
    gl_Position = vec4(aVert.xy * uScr.xy + uScr.zw, 0.0, 1.0);
    vT = aVert.zw * uInv.xy;
}
)GLSL";

static const char* kPaintCommonFS = R"GLSL(
#version 330 core
in vec2 vT;
out vec4 FragColor;

uniform sampler2D uTex;   // s0
uniform sampler2D uTab;   // s1
uniform sampler2D uCube;  // s2
uniform sampler2D uMap;   // s3

uniform vec4 uOpt; // c0: x = opaque silhouette, y = row in color LUT, z = desat 0..255
uniform vec4 uSd;  // c4: sw, dw, sh, dh  (or ns: 1/bw, 1/bh for tint)
uniform vec4 uSo;  // c5: sx, sy, flipx, flipy (or gs: 1/gw, 1/gh for tint)
uniform vec4 uSz;  // c6: 1/w, 1/h
uniform vec4 uAm;  // c7: mat/255, flipx, div, s3
uniform vec4 uAd;  // c8: mw, mh, tw, th
uniform vec4 uSt;  // c9: stepHi, stepLo, 1/mw, 1/mh
uniform vec4 uAt;  // c10: 1/w, 1/h, minA, maxA

vec4 whole(vec4 p) { return floor(p * 255.0 + 0.5); }

vec4 finish(vec4 p) {
    vec3 c = whole(p).rgb;
    float l = floor((dot(c, vec3(77.0, 150.0, 29.0)) + 128.5) / 256.0);
    c = floor((c * (255.0 - uOpt.z) + l * uOpt.z + 127.5) / 255.0);
    c = (c + 0.5) / 256.0;
    float a = uOpt.x > 0.0 ? (p.a > 0.0 ? 1.0 : 0.0) : p.a;
    return vec4(
        textureLod(uTab, vec2(c.r, uOpt.y), 0.0).r,
        textureLod(uTab, vec2(c.g, uOpt.y), 0.0).r,
        textureLod(uTab, vec2(c.b, uOpt.y), 0.0).r,
        a
    );
}

float pick(float i, float s, float d) {
    float q = floor((i * s + 0.5) / d);
    float r = i * s - q * d;
    return q + (r >= d ? 1.0 : 0.0) - (r < 0.0 ? 1.0 : 0.0);
}

vec2 scaledPos(vec2 t) {
    vec2 i = floor(t);
    vec2 q = vec2(pick(i.x, uSd.x, uSd.y), pick(i.y, uSd.z, uSd.w));
    if (uSo.z > 0.0) q.x = uSd.x - 1.0 - q.x;
    if (uSo.w > 0.0) q.y = uSd.z - 1.0 - q.y;
    return uSo.xy + q;
}

void coverCheck(vec2 p) {
    float a = textureLod(uTex, (p + 0.5) * uAt.xy, 0.0).a;
    if (min(a - uAt.z, uAt.w - a) < 0.0) discard;
}

vec4 auxValue(vec2 p) {
    coverCheck(p);
    vec2 m = vec2(
        uAm.z > 0.0 ? pick(p.x, uAd.x, uAd.z) : floor((p.x * uSt.x + floor(p.x * uSt.y / 256.0)) / 256.0),
        pick(p.y, uAd.y, uAd.w)
    );
    vec4 q = textureLod(uMap, (min(m, uAd.xy - 1.0) + 0.5) * uSt.zw, 0.0);
    float mat = (uAm.w > 0.0 && q.b * 255.0 < 63.5) ? (7.0 / 255.0) : uAm.x;
    return uAd.x > 0.0
        ? vec4(uAm.y > 0.0 ? 1.0 - q.r : q.r, q.g, q.a, mat)
        : vec4(128.0 / 255.0, 128.0 / 255.0, 179.0 / 255.0, uAm.x);
}

vec4 underBg(vec2 v) {
    return vec4(textureLod(uMap, (v + 0.5) / vec2(2048.0, 1024.0), 0.0).rgb, 1.0);
}

vec4 overBlend(vec2 p, vec2 v) {
    vec4 c = textureLod(uTex, (p + 0.5) * uAt.xy, 0.0);
    if (c.a < 0.5 / 255.0) discard;
    vec4 s = whole(finish(c));
    vec4 d = whole(textureLod(uMap, (v + 0.5) / vec2(2048.0, 1024.0), 0.0));
    vec3 o = floor((s.rgb * s.a + d.rgb * (255.0 - s.a) + 127.5) / 255.0);
    float a = s.a + floor((d.a * (255.0 - s.a) + 127.5) / 255.0);
    if (a > 254.5 && s.a < 254.5 && d.a < 254.5) a = 254.0;
    return s.a > 254.5 ? vec4(s.rgb, 255.0) / 255.0 : vec4(min(o, vec3(a)), a) / 255.0;
}

vec4 guidePx(vec2 g) { return whole(textureLod(uTab, (g + 0.5) * uSo.xy, 0.0)).bgra; }
vec3 cellPx(float x, float y) { return whole(textureLod(uCube, vec2((x + 0.5) / 1024.0, (y + 0.5) / 128.0), 0.0)).rgb; }
vec3 bluePx(float x, float y, float f) { return floor((cellPx(x, y) * (128.0 - f) + cellPx(x + 1.0, y) * f + 0.5) / 8.0); }
vec3 mixf3(vec3 a, vec3 b, float f) { return a + floor(((b - a) * f + 0.5) / 128.0); }
)GLSL";

static const char* kFsBodies[10] = {
	// 0: plain
	"void main() { FragColor = textureLod(uTex, vT, 0.0); }\n",
	// 1: color
	"void main() { FragColor = finish(textureLod(uTex, vT, 0.0)); }\n",
	// 2: scale
	"void main() { vec2 p = scaledPos(vT); FragColor = finish(textureLod(uTex, (p + 0.5) * uSz.xy, 0.0)); }\n",
	// 3: tint
	R"GLSL(
void main() {
    vec2 p = floor(vT);
    vec4 c = textureLod(uTex, (p + 0.5) * uSd.xy, 0.0);
    if (c.a <= 0.0) { FragColor = vec4(0.0); return; }
    vec3 q = floor((whole(c).rgb * 3968.0 + 127.5) / 255.0);
    vec3 i = min(floor((q + 0.5) / 128.0), vec3(30.0));
    vec3 f = q - i * 128.0;
    vec2 g = floor(p / 4.0);
    vec2 m = 2.0 * (p - 4.0 * g) + 1.0;
    vec4 w = (guidePx(g) * (8.0 - m.x) + guidePx(g + vec2(1.0, 0.0)) * m.x) * (8.0 - m.y)
           + (guidePx(g + vec2(0.0, 1.0)) * (8.0 - m.x) + guidePx(g + vec2(1.0, 1.0)) * m.x) * m.y;
    float x = 32.0 * i.g + i.b;
    vec3 sum = vec3(0.0);
    for (int z = 0; z < 4; ++z) {
        float y = 32.0 * float(z) + i.r;
        vec3 v = mixf3(
            mixf3(bluePx(x, y, f.b), bluePx(x + 32.0, y, f.b), f.g),
            mixf3(bluePx(x, y + 1.0, f.b), bluePx(x + 32.0, y + 1.0, f.b), f.g),
            f.r
        );
        float wz = w[z];
        float a = floor((wz + 0.5) / 64.0);
        float b = wz - 64.0 * a;
        sum += floor((v * a + floor((v * b + 0.5) / 64.0) + 0.5) / 64.0);
    }
    vec3 o = min(vec3(255.0), floor(((sum + 32.0) * 1028.0 + 0.5) / 65536.0));
    FragColor = vec4(o / 255.0, c.a);
}
)GLSL",
	// 4: mark
	"void main() { FragColor = auxValue(floor(vT)); }\n",
	// 5: marks
	"void main() { FragColor = auxValue(scaledPos(vT)); }\n",
	// 6: keep
	"void main() { coverCheck(floor(vT)); FragColor = underBg(floor(gl_FragCoord.xy)); }\n",
	// 7: keeps
	"void main() { coverCheck(scaledPos(vT)); FragColor = underBg(floor(gl_FragCoord.xy)); }\n",
	// 8: over
	"void main() { FragColor = overBlend(floor(vT), floor(gl_FragCoord.xy)); }\n",
	// 9: overs
	"void main() { FragColor = overBlend(scaledPos(vT), floor(gl_FragCoord.xy)); }\n",
};

enum ProgId {
	PR_PLAIN = 0, PR_COLOR = 1, PR_SCALE = 2, PR_TINT = 3,
	PR_MARK = 4, PR_MARKS = 5, PR_KEEP = 6, PR_KEEPS = 7,
	PR_OVER = 8, PR_OVERS = 9, PR_COUNT = 10
};

struct ProgInfo {
	GLuint prog = 0;
	GLint uScr = -1, uInv = -1, uOpt = -1, uSd = -1, uSo = -1, uSz = -1;
	GLint uAm = -1, uAd = -1, uSt = -1, uAt = -1;
};

enum { SFPT_W = 2048, SFPT_H = 1024, SFPT_VW = 1536, SFPT_VH = 896, SFPT_PH = 512, SFPT_ROWS = 64, SFPT_TINTS = 24, SFPT_QUADS = 4096, SFPT_VBO_QUADS = 65536 };

struct RowKey { int level, levels, zone; };

struct StoreTex {
	GLuint tex = 0;
	uint32_t gen = 0;
	int w = 0, h = 0;
	size_t bytes = 0;
	bool seen = false;
};

struct TintSlot {
	sf2hd::store_ref guide{}, base{}, table{};
	GLuint tex = 0;
	int tw = 0, th = 0;
	uint32_t used = 0;
};

struct PaintSrc {
	GLuint tex = 0;
	int w = 0, h = 0, ox = 0, oy = 0, row = 0, tint = -1, mw = 0, mh = 0;
};

struct PaintVert { float x, y, u, v; };
struct RectI { int l, t, r, b; };

struct GpuState {
	bool ready = false;
	bool painterRegistered = false;
	unsigned storeEpoch = ~0u;
	std::unordered_map<uint32_t, StoreTex> store;
	std::unordered_map<uint32_t, size_t> epochIdx;
	size_t prefetchCursor = 0;
	size_t storeBytes = 0;

	ProgInfo progs[PR_COUNT];
	GLuint fbo = 0, fboRead = 0, depthRb = 0;
	GLuint vao = 0, vbo = 0, ebo = 0;
	PaintVert* vboMapped = nullptr; // persistent coherent mapped ring VBO (zero Map/Unmap IOCTLs!)
	size_t vboCursor = 0;           // in vertices (multiple of 4)
	GLuint rt[2] = {0, 0};
	GLuint aux = 0, behind = 0, snap = 0;
	GLuint atlas[4] = {0, 0, 0, 0};
	GLuint rows[4] = {0, 0, 0, 0};
	int lastRowsUsed[4] = {0, 0, 0, 0};
	RowKey lastRowKeys[4][SFPT_ROWS] = {};
	uint32_t frameIdx = 0;
	bool litReady = false;
	double lastPaintMs = 0.0;

	TintSlot tints[SFPT_TINTS];
	uint32_t clock = 0;
	int lastQuads = 0;
	int lastWhy = -1;

	std::vector<PaintVert> verts;
	std::vector<PaintSrc> srcs;
	std::vector<GLuint> maps;
	std::vector<RectI> boxes;
	std::vector<uint32_t> rowBuf;
	std::vector<uint32_t> atlasBuf;

	// Current shader uniform cache per pass
	int curProg = -1;
	float curScr[4] = {};
	float curInv[4] = {1, 1, 0, 0};
	float curOpt[4] = {};
	float curSd[4] = {}, curSo[4] = {}, curSz[4] = {};
	float curAm[4] = {}, curAd[4] = {}, curSt[4] = {}, curAt[4] = {};
} g_gpu;

GLuint createTex2D(int w, int h, const void* bgra = nullptr) {
	GLuint t = 0;
	g_gl.GenTextures(1, &t);
	g_gl.BindTexture(GL_TEXTURE_2D, t);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	g_gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	g_gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_BGRA, GL_UNSIGNED_BYTE, bgra);
	g_gl.BindTexture(GL_TEXTURE_2D, 0);
	return t;
}

GLuint compileShader(GLenum type, const char* src, const char* tag) {
	GLuint s = g_gl.CreateShader(type);
	g_gl.ShaderSource(s, 1, &src, nullptr);
	g_gl.CompileShader(s);
	GLint ok = 0;
	g_gl.GetShaderiv(s, GL_COMPILE_STATUS, &ok);
	if (!ok) {
		char log[1024] = {};
		g_gl.GetShaderInfoLog(s, sizeof(log) - 1, nullptr, log);
		printf("[SF2GPU] Shader compile fail (%s): %s\n", tag, log);
		g_gl.DeleteShader(s);
		return 0;
	}
	return s;
}

bool buildProgram(int idx, GLuint vs) {
	std::string fsSrc = std::string(kPaintCommonFS) + kFsBodies[idx];
	GLuint fs = compileShader(GL_FRAGMENT_SHADER, fsSrc.c_str(), "paint_fs");
	if (!fs) return false;
	GLuint p = g_gl.CreateProgram();
	g_gl.AttachShader(p, vs);
	g_gl.AttachShader(p, fs);
	g_gl.LinkProgram(p);
	g_gl.DeleteShader(fs);
	GLint ok = 0;
	g_gl.GetProgramiv(p, GL_LINK_STATUS, &ok);
	if (!ok) {
		char log[512] = {};
		g_gl.GetProgramInfoLog(p, sizeof(log) - 1, nullptr, log);
		printf("[SF2GPU] Program link fail (%d): %s\n", idx, log);
		g_gl.DeleteProgram(p);
		return false;
	}
	ProgInfo& pi = g_gpu.progs[idx];
	pi.prog = p;
	g_gl.UseProgram(p);
	GLint loc;
	if ((loc = g_gl.GetUniformLocation(p, "uTex"))  >= 0) g_gl.Uniform1i(loc, 0);
	if ((loc = g_gl.GetUniformLocation(p, "uTab"))  >= 0) g_gl.Uniform1i(loc, 1);
	if ((loc = g_gl.GetUniformLocation(p, "uCube")) >= 0) g_gl.Uniform1i(loc, 2);
	if ((loc = g_gl.GetUniformLocation(p, "uMap"))  >= 0) g_gl.Uniform1i(loc, 3);
	pi.uScr = g_gl.GetUniformLocation(p, "uScr");
	pi.uInv = g_gl.GetUniformLocation(p, "uInv");
	pi.uOpt = g_gl.GetUniformLocation(p, "uOpt");
	pi.uSd  = g_gl.GetUniformLocation(p, "uSd");
	pi.uSo  = g_gl.GetUniformLocation(p, "uSo");
	pi.uSz  = g_gl.GetUniformLocation(p, "uSz");
	pi.uAm  = g_gl.GetUniformLocation(p, "uAm");
	pi.uAd  = g_gl.GetUniformLocation(p, "uAd");
	pi.uSt  = g_gl.GetUniformLocation(p, "uSt");
	pi.uAt  = g_gl.GetUniformLocation(p, "uAt");
	return true;
}

void useProg(int idx) {
	if (g_gpu.curProg == idx) return;
	g_gpu.curProg = idx;
	const ProgInfo& pi = g_gpu.progs[idx];
	g_gl.UseProgram(pi.prog);
	if (pi.uScr >= 0) g_gl.Uniform4fv(pi.uScr, 1, g_gpu.curScr);
	if (pi.uInv >= 0) g_gl.Uniform4fv(pi.uInv, 1, g_gpu.curInv);
	if (pi.uOpt >= 0) g_gl.Uniform4fv(pi.uOpt, 1, g_gpu.curOpt);
	if (pi.uSd  >= 0) g_gl.Uniform4fv(pi.uSd,  1, g_gpu.curSd);
	if (pi.uSo  >= 0) g_gl.Uniform4fv(pi.uSo,  1, g_gpu.curSo);
	if (pi.uSz  >= 0) g_gl.Uniform4fv(pi.uSz,  1, g_gpu.curSz);
	if (pi.uAm  >= 0) g_gl.Uniform4fv(pi.uAm,  1, g_gpu.curAm);
	if (pi.uAd  >= 0) g_gl.Uniform4fv(pi.uAd,  1, g_gpu.curAd);
	if (pi.uSt  >= 0) g_gl.Uniform4fv(pi.uSt,  1, g_gpu.curSt);
	if (pi.uAt  >= 0) g_gl.Uniform4fv(pi.uAt,  1, g_gpu.curAt);
}

void setInv(float a, float b) {
	g_gpu.curInv[0] = a; g_gpu.curInv[1] = b; g_gpu.curInv[2] = 0; g_gpu.curInv[3] = 0;
	if (g_gpu.curProg >= 0 && g_gpu.progs[g_gpu.curProg].uInv >= 0)
		g_gl.Uniform4fv(g_gpu.progs[g_gpu.curProg].uInv, 1, g_gpu.curInv);
}
void setOpt(float a, float b, float c) {
	g_gpu.curOpt[0] = a; g_gpu.curOpt[1] = b; g_gpu.curOpt[2] = c; g_gpu.curOpt[3] = 0;
	if (g_gpu.curProg >= 0 && g_gpu.progs[g_gpu.curProg].uOpt >= 0)
		g_gl.Uniform4fv(g_gpu.progs[g_gpu.curProg].uOpt, 1, g_gpu.curOpt);
}
void setScaleUniforms(const float sd[4], const float so[4], const float sz[4]) {
	memcpy(g_gpu.curSd, sd, 16); memcpy(g_gpu.curSo, so, 16); memcpy(g_gpu.curSz, sz, 16);
	if (g_gpu.curProg >= 0) {
		const ProgInfo& pi = g_gpu.progs[g_gpu.curProg];
		if (pi.uSd >= 0) g_gl.Uniform4fv(pi.uSd, 1, g_gpu.curSd);
		if (pi.uSo >= 0) g_gl.Uniform4fv(pi.uSo, 1, g_gpu.curSo);
		if (pi.uSz >= 0) g_gl.Uniform4fv(pi.uSz, 1, g_gpu.curSz);
	}
}
void setAt(float a, float b, float c, float d) {
	g_gpu.curAt[0] = a; g_gpu.curAt[1] = b; g_gpu.curAt[2] = c; g_gpu.curAt[3] = d;
	if (g_gpu.curProg >= 0 && g_gpu.progs[g_gpu.curProg].uAt >= 0)
		g_gl.Uniform4fv(g_gpu.progs[g_gpu.curProg].uAt, 1, g_gpu.curAt);
}
void setAuxUniforms(const float am[4], const float ad[4], const float st[4], const float at[4]) {
	memcpy(g_gpu.curAm, am, 16); memcpy(g_gpu.curAd, ad, 16);
	memcpy(g_gpu.curSt, st, 16); memcpy(g_gpu.curAt, at, 16);
	if (g_gpu.curProg >= 0) {
		const ProgInfo& pi = g_gpu.progs[g_gpu.curProg];
		if (pi.uAm >= 0) g_gl.Uniform4fv(pi.uAm, 1, g_gpu.curAm);
		if (pi.uAd >= 0) g_gl.Uniform4fv(pi.uAd, 1, g_gpu.curAd);
		if (pi.uSt >= 0) g_gl.Uniform4fv(pi.uSt, 1, g_gpu.curSt);
		if (pi.uAt >= 0) g_gl.Uniform4fv(pi.uAt, 1, g_gpu.curAt);
	}
}

void bindTarget(GLuint tex, int w, int h, bool withDepthStencil) {
	g_gl.BindFramebuffer(GL_FRAMEBUFFER, g_gpu.fbo);
	g_gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);
	g_gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER,
	                             withDepthStencil ? g_gpu.depthRb : 0);
	g_gl.Viewport(0, 0, w, h);
	g_gpu.curScr[0] = 2.0f / (float)w;
	g_gpu.curScr[1] = 2.0f / (float)h;
	g_gpu.curScr[2] = -1.0f;
	g_gpu.curScr[3] = -1.0f;
	if (g_gpu.curProg >= 0 && g_gpu.progs[g_gpu.curProg].uScr >= 0)
		g_gl.Uniform4fv(g_gpu.progs[g_gpu.curProg].uScr, 1, g_gpu.curScr);
}

void pushQuad(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1) {
	PaintVert v[4] = { {x0, y0, u0, v0}, {x1, y0, u1, v0}, {x0, y1, u0, v1}, {x1, y1, u1, v1} };
	g_gpu.verts.insert(g_gpu.verts.end(), v, v + 4);
}

static inline size_t uploadVerts(const PaintVert* src, size_t nv) {
	constexpr size_t kMaxVerts = (size_t)SFPT_VBO_QUADS * 4u;
	constexpr ptrdiff_t kVboBytes = (ptrdiff_t)(kMaxVerts * sizeof(PaintVert));
	if (g_gpu.vboMapped) {
		if (g_gpu.vboCursor + nv > kMaxVerts) g_gpu.vboCursor = 0;
		const size_t baseV = g_gpu.vboCursor;
		memcpy(g_gpu.vboMapped + baseV, src, nv * sizeof(PaintVert));
		g_gpu.vboCursor += nv;
		return baseV;
	}
	g_gl.BindBuffer(GL_ARRAY_BUFFER, g_gpu.vbo);
	if (g_gpu.vboCursor + nv > kMaxVerts) {
		g_gl.BufferData(GL_ARRAY_BUFFER, kVboBytes, nullptr, GL_STREAM_DRAW);
		g_gpu.vboCursor = 0;
	}
	const size_t baseV = g_gpu.vboCursor;
	const ptrdiff_t byteOff = (ptrdiff_t)(baseV * sizeof(PaintVert));
	const ptrdiff_t byteLen = (ptrdiff_t)(nv * sizeof(PaintVert));
	g_gl.BufferSubData(GL_ARRAY_BUFFER, byteOff, byteLen, src);
	g_gpu.vboCursor += nv;
	return baseV;
}

void flushQuads() {
	if (g_gpu.verts.empty()) return;
	g_gl.BindVertexArray(g_gpu.vao);
	for (size_t at = 0, n = g_gpu.verts.size() / 4; at < n; at += SFPT_QUADS) {
		size_t k = std::min(n - at, (size_t)SFPT_QUADS);
		size_t baseV = uploadVerts(&g_gpu.verts[at * 4], k * 4u);
		g_gl.DrawElementsBaseVertex(GL_TRIANGLES, (GLsizei)(k * 6), GL_UNSIGNED_SHORT, nullptr, (GLint)baseV);
		g_gpu.lastQuads += (int)k;
	}
	g_gpu.verts.clear();
}

template <class F>
void flushQuadsDual(F afterFirst) {
	if (g_gpu.verts.empty()) return;
	g_gl.BindVertexArray(g_gpu.vao);
	for (size_t at = 0, n = g_gpu.verts.size() / 4; at < n; at += SFPT_QUADS) {
		size_t k = std::min(n - at, (size_t)SFPT_QUADS);
		size_t baseV = uploadVerts(&g_gpu.verts[at * 4], k * 4u);
		g_gl.DrawElementsBaseVertex(GL_TRIANGLES, (GLsizei)(k * 6), GL_UNSIGNED_SHORT, nullptr, (GLint)baseV);
		afterFirst();
		g_gl.DrawElementsBaseVertex(GL_TRIANGLES, (GLsizei)(k * 6), GL_UNSIGNED_SHORT, nullptr, (GLint)baseV);
		g_gpu.lastQuads += (int)(k * 2);
	}
	g_gpu.verts.clear();
}

void blitTexRect(GLuint srcTex, const RectI& r, GLuint dstTex) {
	if (r.l >= r.r || r.t >= r.b) return;
	g_gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_gpu.fboRead);
	g_gl.FramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, srcTex, 0);
	g_gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_gpu.fbo);
	g_gl.FramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, dstTex, 0);
	g_gl.BlitFramebuffer(r.l, r.t, r.r, r.b, r.l, r.t, r.r, r.b, GL_COLOR_BUFFER_BIT, GL_NEAREST);
	g_gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
}

const StoreTex* findTex(const sf2hd::store_ref& r) {
	auto it = g_gpu.store.find(r.id);
	if (it == g_gpu.store.end() || it->second.gen != r.gen || !it->second.tex) return nullptr;
	return &it->second;
}

bool sameRef(const sf2hd::store_ref& a, const sf2hd::store_ref& b) {
	return a.id == b.id && a.gen == b.gen;
}

int allocTintSlot(int w, int h, uint32_t now) {
	int fit = -1, empty = -1, old = -1;
	for (int i = 0; i < SFPT_TINTS; ++i) {
		TintSlot& e = g_gpu.tints[i];
		if (!e.tex) { if (empty < 0) empty = i; continue; }
		if (e.used == now) continue;
		if (old < 0 || e.used < g_gpu.tints[old].used) old = i;
		if (e.tw >= w && e.th >= h && (size_t)e.tw * e.th <= (size_t)w * h * 2 &&
		    (fit < 0 || e.used < g_gpu.tints[fit].used))
			fit = i;
	}
	int k = empty >= 0 ? empty : (fit >= 0 ? fit : old);
	if (k < 0) return -1;
	TintSlot& e = g_gpu.tints[k];
	if (e.tex && k != fit) { g_gl.DeleteTextures(1, &e.tex); e.tex = 0; }
	if (!e.tex) {
		e.tw = (w + 127) & ~127;
		e.th = (h + 127) & ~127;
		e.tex = createTex2D(e.tw, e.th, nullptr);
	}
	e.guide.id = 0;
	return k;
}

void ensureLitTargets() {
	if (g_gpu.litReady) return;
	g_gpu.aux    = createTex2D(SFPT_W, SFPT_H, nullptr);
	g_gpu.behind = createTex2D(SFPT_W, SFPT_H, nullptr);
	g_gpu.snap   = createTex2D(SFPT_W, SFPT_H, nullptr);
	g_gl.GenRenderbuffers(1, &g_gpu.depthRb);
	g_gl.BindRenderbuffer(GL_RENDERBUFFER, g_gpu.depthRb);
	g_gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, SFPT_W, SFPT_H);
	g_gl.BindRenderbuffer(GL_RENDERBUFFER, 0);
	g_gpu.litReady = true;
}

void cmdBox(const sf2hd::gpu_list& L, const sf2hd::gpu_cmd& c, RectI& b) {
	auto grow = [&b](int x0, int y0, int x1, int y1) {
		x0 = std::max(x0, 0); y0 = std::max(y0, 0);
		x1 = std::min(x1, (int)SFPT_VW); y1 = std::min(y1, (int)SFPT_VH);
		if (x0 >= x1 || y0 >= y1) return;
		b.l = std::min(b.l, x0); b.t = std::min(b.t, y0);
		b.r = std::max(b.r, x1); b.b = std::max(b.b, y1);
	};
	if (c.kind != sf2hd::CMD_IMAGE) {
		int z = c.kind == sf2hd::CMD_NATIVE ? 4 : 1;
		grow(c.x * z, c.y * z, (c.x + c.w) * z, (c.y + c.h) * z);
	} else {
		for (unsigned j = 0; j < c.rects; ++j) {
			const auto& r = L.rects[c.first + j];
			grow(r.dx, r.dy, r.dx + r.dw, r.dy + r.dh);
		}
	}
}

bool rectsOverlap(const RectI& a, const RectI& b) {
	return a.l < b.r && a.r > b.l && a.t < b.b && a.b > b.t;
}

template <class F>
void emitGeometry(const sf2hd::gpu_list& L, const sf2hd::gpu_cmd& c, const PaintSrc& s, F draw, bool deferFlush = false) {
	using namespace sf2hd;
	if (c.kind != CMD_IMAGE) {
		const float z = c.kind == CMD_NATIVE ? 4.0f : 1.0f;
		pushQuad(c.x * z, c.y * z, (c.x + c.w) * z, (c.y + c.h) * z,
		         (float)s.ox, (float)s.oy, (float)(s.ox + c.w), (float)(s.oy + c.h));
	} else {
		for (unsigned j = 0; j < c.rects; ++j) {
			const cmd_rect& r = L.rects[c.first + j];
			const float x0 = (float)r.dx, y0 = (float)r.dy;
			const float x1 = (float)(r.dx + r.dw), y1 = (float)(r.dy + r.dh);
			if (c.scaled) {
				if (!g_gpu.verts.empty()) draw();
				const float sd[4] = { (float)r.sw, (float)r.dw, (float)r.sh, (float)r.dh };
				const float so[4] = { (float)r.sx, (float)r.sy, c.flip_x ? 1.0f : 0.0f, c.flip_y ? 1.0f : 0.0f };
				const float sz[4] = { 1.0f / s.w, 1.0f / s.h, 0.0f, 0.0f };
				setScaleUniforms(sd, so, sz);
				pushQuad(x0, y0, x1, y1, 0.0f, 0.0f, (float)r.dw, (float)r.dh);
				draw();
				continue;
			}
			const float u0 = (float)r.sx, v0 = (float)r.sy;
			const float u1 = (float)(r.sx + r.sw), v1 = (float)(r.sy + r.sh);
			pushQuad(x0, y0, x1, y1, c.flip_x ? u1 : u0, c.flip_y ? v1 : v0,
			         c.flip_x ? u0 : u1, c.flip_y ? v0 : v1);
		}
	}
	if (!g_gpu.verts.empty() && (!deferFlush || g_gpu.verts.size() >= 2048u)) draw();
}

// =========================================================================
// Texture Store Sync (FASE 3) — runs inside Sf2hdStoreAccess
// =========================================================================
void storeStepCb(void*, const sf2hd::store_view& v) {
	// 1. Reconcile deletions / generation changes & rebuild persistent lookup index ONLY when epoch changes
	if (v.epoch != g_gpu.storeEpoch) {
		for (auto& kv : g_gpu.store) kv.second.seen = false;
		g_gpu.epochIdx.clear();
		g_gpu.epochIdx.reserve(v.items_n);
		for (size_t i = 0; i < v.items_n; ++i) {
			const auto& it = v.items[i];
			g_gpu.epochIdx[it.id] = i;
			auto f = g_gpu.store.find(it.id);
			if (f != g_gpu.store.end()) {
				if (f->second.gen == it.gen) {
					f->second.seen = true;
				} else {
					if (f->second.tex) g_gl.DeleteTextures(1, &f->second.tex);
					g_gpu.storeBytes -= f->second.bytes;
					g_gpu.store.erase(f);
				}
			}
		}
		for (auto it = g_gpu.store.begin(); it != g_gpu.store.end(); ) {
			if (!it->second.seen) {
				if (it->second.tex) g_gl.DeleteTextures(1, &it->second.tex);
				g_gpu.storeBytes -= it->second.bytes;
				it = g_gpu.store.erase(it);
			} else {
				++it;
			}
		}
		g_gpu.storeEpoch = v.epoch;
		g_gpu.prefetchCursor = 0;
	}

	auto uploadItem = [&](const sf2hd::store_item& item) -> size_t {
		if (!item.px || item.w <= 0 || item.h <= 0) return 0;
		auto f = g_gpu.store.find(item.id);
		if (f != g_gpu.store.end() && f->second.gen == item.gen && f->second.tex) return 0;
		if (f != g_gpu.store.end()) {
			if (f->second.tex) g_gl.DeleteTextures(1, &f->second.tex);
			g_gpu.storeBytes -= f->second.bytes;
		}
		StoreTex st;
		st.tex = createTex2D(item.w, item.h, item.px);
		st.gen = item.gen;
		st.w = item.w;
		st.h = item.h;
		st.bytes = (size_t)item.w * (size_t)item.h * 4u;
		st.seen = true;
		g_gpu.store[item.id] = st;
		g_gpu.storeBytes += st.bytes;
		return st.bytes;
	};

	// Fast O(frame_n) frame-required uploads using persistent epochIdx (zero per-frame heap alloc!)
	for (size_t k = 0; k < v.frame_n; ++k) {
		const auto& ref = v.frame[k];
		if (findTex(ref)) continue;
		auto it = g_gpu.epochIdx.find(ref.id);
		if (it != g_gpu.epochIdx.end() && it->second < v.items_n && v.items[it->second].gen == ref.gen) {
			uploadItem(v.items[it->second]);
		}
	}

	// Background prefetch up to 512 KB / max 4 textures per frame (keeps Character Select smooth at 60 FPS!)
	constexpr size_t kBudgetPerFrame = 512u * 1024u;
	constexpr int kMaxPrefetchTex = 4;
	size_t uploaded = 0;
	int upCount = 0;
	while (g_gpu.prefetchCursor < v.items_n && uploaded < kBudgetPerFrame && upCount < kMaxPrefetchTex) {
		const auto& it = v.items[g_gpu.prefetchCursor++];
		auto f = g_gpu.store.find(it.id);
		if (f != g_gpu.store.end() && f->second.gen == it.gen && f->second.tex) continue;
		size_t b = uploadItem(it);
		if (b) { uploaded += b; ++upCount; }
	}
}

// =========================================================================
// GPU Compositor (FASE 4 & 5) — runs inside sf2hd_core::compose()
// =========================================================================
static inline uint64_t gpuNowUs() {
#ifdef __SWITCH__
	return armTicksToNs(armGetSystemTick()) / 1000ULL;
#else
	return 0;
#endif
}

sf2hd::gpu_why paintListCb(void*, const sf2hd::gpu_list& L) {
	using namespace sf2hd;
	if (!g_gpu.ready) { g_gpu.lastWhy = GPU_NOT_READY; return GPU_NOT_READY; }
	const uint64_t tPaint0 = gpuNowUs();
	g_gpu.lastQuads = 0;

	const int bi = (int)(g_gpu.frameIdx++ & 3u);
	GLuint curAtlas = g_gpu.atlas[bi];
	GLuint curRows  = g_gpu.rows[bi];

	size_t n = 0;
	for (int i = 0; i < L.passes; ++i) n = std::max(n, (size_t)L.pass[i].first + L.pass[i].count);
	const bool lit = (L.passes && L.pass[0].aux) || L.behind;
	if (L.passes > 1 && L.pass[1].aux) { g_gpu.lastWhy = GPU_STEP; return GPU_STEP; }

	g_gpu.maps.assign(n, 0u);
	g_gpu.srcs.assign(n, PaintSrc{});
	const uint32_t now = ++g_gpu.clock;
	bool tintWork = false;

	RowKey keys[SFPT_ROWS] = { { 15, 0, 256 } };
	int rowsUsed = 1, ax = 0, ay = 0, shelf = 0, patchW = 0;
	bool anyPatch = false;

	// 1) Verify every texture is resident & pack patches/rows
	for (size_t k = 0; k < n; ++k) {
		const gpu_cmd& c = L.cmds[k];
		PaintSrc& s = g_gpu.srcs[k];
		s.tint = -1; s.mw = s.mh = 0;
		if (c.map.id) {
			const StoreTex* e = findTex(c.map);
			if (!e) { g_gpu.lastWhy = GPU_MISSING; return GPU_MISSING; }
			g_gpu.maps[k] = e->tex;
			s.mw = e->w; s.mh = e->h;
		}
		if (c.kind != CMD_IMAGE) {
			if (c.w > SFPT_W) { g_gpu.lastWhy = GPU_NO_ROOM; return GPU_NO_ROOM; }
			if (ax + c.w > SFPT_W) { ax = 0; ay += shelf; shelf = 0; }
			if (ay + c.h > SFPT_PH) { g_gpu.lastWhy = GPU_NO_ROOM; return GPU_NO_ROOM; }
			s.tex = curAtlas; s.w = SFPT_W; s.h = SFPT_PH; s.ox = ax; s.oy = ay;
			ax += c.w; patchW = std::max(patchW, ax); shelf = std::max(shelf, (int)c.h); anyPatch = true;
			continue;
		}
		if (c.level != 15 || c.levels || c.zone < 256) {
			int r = 1;
			while (r < rowsUsed && (keys[r].level != c.level || keys[r].levels != (int)c.levels || keys[r].zone != c.zone)) ++r;
			if (r == rowsUsed) {
				if (r == SFPT_ROWS) { g_gpu.lastWhy = GPU_NO_ROOM; return GPU_NO_ROOM; }
				keys[r] = { c.level, (int)c.levels, c.zone };
				++rowsUsed;
			}
			s.row = r;
		}
		if (c.how == IMG_TINT) {
			for (int i = 0; i < SFPT_TINTS && s.tint < 0; ++i) {
				TintSlot& e = g_gpu.tints[i];
				if (e.tex && sameRef(e.guide, c.tex) && sameRef(e.base, c.base) && sameRef(e.table, c.table)) {
					s.tint = i; e.used = now;
				}
			}
			if (s.tint < 0) {
				if (!findTex(c.tex) || !findTex(c.base) || !findTex(c.table)) { g_gpu.lastWhy = GPU_MISSING; return GPU_MISSING; }
				tintWork = true;
			}
		} else {
			const StoreTex* e = findTex(c.tex);
			if (!e) { g_gpu.lastWhy = GPU_MISSING; return GPU_MISSING; }
			s.tex = e->tex; s.w = e->w; s.h = e->h;
		}
	}

	if (lit) ensureLitTargets();

	// 2) Upload color LUT rows ONLY if keys changed for this buffer (ping-ponged rows[bi]!)
	bool rowsDirty = (rowsUsed != g_gpu.lastRowsUsed[bi]) || (L.levels != nullptr);
	if (!rowsDirty) {
		for (int r = 0; r < rowsUsed; ++r) {
			if (keys[r].level != g_gpu.lastRowKeys[bi][r].level ||
			    keys[r].levels != g_gpu.lastRowKeys[bi][r].levels ||
			    keys[r].zone != g_gpu.lastRowKeys[bi][r].zone) {
				rowsDirty = true;
				break;
			}
		}
	}
	if (rowsDirty) {
		g_gpu.rowBuf.resize((size_t)rowsUsed * 256u);
		for (int r = 0; r < rowsUsed; ++r) {
			uint32_t* o = &g_gpu.rowBuf[(size_t)r * 256u];
			for (int v = 0; v < 256; ++v) {
				uint32_t q = keys[r].level != 15 ? (uint32_t)(v * (0x0f + 2 * keys[r].level) / 0x2d) : (uint32_t)v;
				if (keys[r].levels && L.levels) q = L.levels[q];
				if (keys[r].zone < 256) q = (q * (uint32_t)keys[r].zone) >> 8;
				o[v] = (q & 255u) * 0x01010101u;
			}
			g_gpu.lastRowKeys[bi][r] = keys[r];
		}
		g_gpu.lastRowsUsed[bi] = rowsUsed;
		g_gl.BindTexture(GL_TEXTURE_2D, curRows);
		g_gl.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, rowsUsed, GL_RGBA, GL_UNSIGNED_BYTE, g_gpu.rowBuf.data());
	}

	if (anyPatch) {
		// Pack all patches tightly into a patchW x patchH RGBA staging buffer and upload ONLY the used rectangle!
		const int patchH = ay + shelf;
		const size_t stripPx = (size_t)patchW * (size_t)patchH;
		if (g_gpu.atlasBuf.size() < stripPx) g_gpu.atlasBuf.resize(stripPx);
		uint32_t* base = g_gpu.atlasBuf.data();
		for (size_t k = 0; k < n; ++k) {
			const gpu_cmd& c = L.cmds[k];
			if (c.kind == CMD_IMAGE || c.w <= 0 || c.h <= 0) continue;
			const PaintSrc& s = g_gpu.srcs[k];
			if (c.kind == CMD_NATIVE) {
				const uint32_t* in = L.pixels + c.data;
				for (int y = 0; y < c.h; ++y) {
					uint32_t* dst = base + (size_t)(s.oy + y) * (size_t)patchW + s.ox;
					const uint32_t* src = in + (size_t)y * c.w;
					for (int x = 0; x < c.w; ++x) {
						uint32_t p = src[x];
						if (p >> 24) {
							// ARGB (0xAARRGGBB) -> little-endian RGBA (0xAABBGGRR)
							dst[x] = 0xff000000u | ((p & 0x00ff0000u) >> 16) | (p & 0x0000ff00u) | ((p & 0x000000ffu) << 16);
						} else {
							dst[x] = 0u;
						}
					}
				}
			} else {
				const uint8_t* in = L.alpha + c.data;
				const uint32_t rgbSwiz = ((c.rgb & 0x00ff0000u) >> 16) | (c.rgb & 0x0000ff00u) | ((c.rgb & 0x000000ffu) << 16);
				for (int y = 0; y < c.h; ++y) {
					uint32_t* dst = base + (size_t)(s.oy + y) * (size_t)patchW + s.ox;
					const uint8_t* src = in + (size_t)y * c.w;
					for (int x = 0; x < c.w; ++x) dst[x] = ((uint32_t)src[x] << 24) | rgbSwiz;
				}
			}
		}
		g_gl.ActiveTexture(GL_TEXTURE0);
		g_gl.BindTexture(GL_TEXTURE_2D, curAtlas);
		g_gl.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, patchW, patchH, GL_RGBA, GL_UNSIGNED_BYTE, base);
	}

	// 3) Render GPU passes
	g_gl.Disable(GL_SCISSOR_TEST);
	g_gl.Disable(GL_DEPTH_TEST);
	g_gl.Disable(GL_CULL_FACE);
	g_gl.Disable(GL_STENCIL_TEST);
	g_gl.Disable(GL_BLEND);
	g_gl.ColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	g_gl.BlendEquationSeparate(GL_FUNC_ADD, GL_FUNC_ADD);
	g_gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
	g_gl.StencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	g_gpu.curProg = -1;
	g_gpu.verts.clear();

	// 3a) Procedural alt-color tinting (cached in tints[24])
	if (tintWork) {
		useProg(PR_TINT);
		setInv(1.0f, 1.0f);
		for (size_t k = 0; k < n; ++k) {
			const gpu_cmd& c = L.cmds[k];
			if (c.kind != CMD_IMAGE || c.how != IMG_TINT || g_gpu.srcs[k].tint >= 0) continue;
			for (size_t j = 0; j < k && g_gpu.srcs[k].tint < 0; ++j)
				if (g_gpu.srcs[j].tint >= 0 && sameRef(L.cmds[j].tex, c.tex) && sameRef(L.cmds[j].base, c.base) && sameRef(L.cmds[j].table, c.table))
					g_gpu.srcs[k].tint = g_gpu.srcs[j].tint;
			if (g_gpu.srcs[k].tint >= 0) continue;
			const StoreTex *g = findTex(c.tex), *b = findTex(c.base), *t = findTex(c.table);
			int slot = (g && b && t) ? allocTintSlot(b->w, b->h, now) : -1;
			if (slot < 0) return GPU_ERROR;
			TintSlot& e = g_gpu.tints[slot];
			bindTarget(e.tex, b->w, b->h, false);
			g_gl.ActiveTexture(GL_TEXTURE0); g_gl.BindTexture(GL_TEXTURE_2D, b->tex);
			g_gl.ActiveTexture(GL_TEXTURE1); g_gl.BindTexture(GL_TEXTURE_2D, g->tex);
			g_gl.ActiveTexture(GL_TEXTURE2); g_gl.BindTexture(GL_TEXTURE_2D, t->tex);
			const float sd[4] = { 1.0f / b->w, 1.0f / b->h, 0, 0 };
			const float so[4] = { 1.0f / g->w, 1.0f / g->h, 0, 0 };
			const float sz[4] = { 0, 0, 0, 0 };
			setScaleUniforms(sd, so, sz);
			pushQuad(0, 0, (float)b->w, (float)b->h, 0, 0, (float)b->w, (float)b->h);
			flushQuads();
			e.guide = c.tex; e.base = c.base; e.table = c.table; e.used = now;
			g_gpu.srcs[k].tint = slot;
		}
	}

	g_gl.ActiveTexture(GL_TEXTURE1);
	g_gl.BindTexture(GL_TEXTURE_2D, curRows);
	g_gl.Enable(GL_BLEND);

	auto where = [&](size_t k) {
		PaintSrc s = g_gpu.srcs[k];
		if (s.tint >= 0) {
			s.tex = g_gpu.tints[s.tint].tex;
			s.w   = g_gpu.tints[s.tint].tw;
			s.h   = g_gpu.tints[s.tint].th;
		}
		return s;
	};

	auto scissoredClear = [&](GLbitfield mask) {
		g_gl.Enable(GL_SCISSOR_TEST);
		g_gl.Scissor(0, 0, SFPT_VW, SFPT_VH);
		g_gl.Clear(mask);
		g_gl.Disable(GL_SCISSOR_TEST);
	};

	if (lit) {
		bindTarget(g_gpu.behind, SFPT_VW, SFPT_VH, true);
		g_gl.ClearColor(0.0f, 0.0f, 0.0f, 0.0f);
		g_gl.ClearStencil(0);
		g_gl.StencilMask(0xFF);
		scissoredClear((L.behind ? GL_COLOR_BUFFER_BIT : 0) | GL_STENCIL_BUFFER_BIT);
	}

	// 3a.5) v1.0.7 3D Stage rendered into offscreen FBO below fighters
	const bool hasStage3d = (L.stage3d != nullptr) && Sf2hdStage3dDraw(*L.stage3d);
	if (hasStage3d) {
		g_gpu.curProg = -1;
		// CRITICAL: Sf2hdStage3dDraw disables GL_BLEND; restore alpha blending for fighters/props!
		g_gl.Enable(GL_BLEND);
		g_gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
		g_gl.Disable(GL_DEPTH_TEST);
		g_gl.Disable(GL_CULL_FACE);
		g_gl.Disable(GL_SCISSOR_TEST);
	}

	// 3b) Main + HUD passes
	for (int i = 0; i < L.passes; ++i) {
		const cmd_pass& pass = L.pass[i];
		GLuint canvas = g_gpu.rt[pass.hud ? 1 : 0];
		bindTarget(canvas, SFPT_VW, SFPT_VH, lit);
		const float ca = ((pass.clear >> 24) & 0xFF) / 255.0f;
		const float cr = ((pass.clear >> 16) & 0xFF) / 255.0f;
		const float cg = ((pass.clear >>  8) & 0xFF) / 255.0f;
		const float cb = ((pass.clear      ) & 0xFF) / 255.0f;
		g_gl.ClearColor(cr, cg, cb, ca);
		scissoredClear(GL_COLOR_BUFFER_BIT);
		if (hasStage3d && !pass.hud) {
			int s3w = SFPT_VW, s3h = SFPT_VH;
			Sf2hdStage3dRenderSize(&s3w, &s3h);
			g_gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_gpu.fboRead);
			g_gl.FramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, Sf2hdStage3dColorTex(), 0);
			g_gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_gpu.fbo);
			g_gl.FramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, canvas, 0);
			g_gl.BlitFramebuffer(0, 0, s3w, s3h, 0, 0, SFPT_VW, SFPT_VH, GL_COLOR_BUFFER_BIT,
			                     (s3w == SFPT_VW && s3h == SFPT_VH) ? GL_NEAREST : GL_LINEAR);
			g_gl.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
			bindTarget(canvas, SFPT_VW, SFPT_VH, lit);
		}

		const size_t end = (size_t)pass.first + pass.count;
		const size_t none = ~size_t(0);
		size_t run = none;
		g_gpu.boxes.clear();

		GLuint curTex = 0;
		auto keepRun = [&](size_t to) {
			g_gl.Disable(GL_BLEND);
			g_gl.Enable(GL_STENCIL_TEST);
			g_gl.StencilFunc(GL_NOTEQUAL, 2, 2);
			g_gl.StencilMask(2);
			bindTarget(g_gpu.behind, SFPT_VW, SFPT_VH, true);
			g_gl.ActiveTexture(GL_TEXTURE3);
			g_gl.BindTexture(GL_TEXTURE_2D, g_gpu.snap);
			setInv(1.0f, 1.0f);
			for (size_t k = run; k < to; ++k) {
				const gpu_cmd& c = L.cmds[k];
				const PaintSrc s = where(k);
				g_gl.ActiveTexture(GL_TEXTURE0);
				g_gl.BindTexture(GL_TEXTURE_2D, s.tex);
				useProg(c.kind == CMD_IMAGE && c.scaled ? PR_KEEPS : PR_KEEP);
				setAt(1.0f / s.w, 1.0f / s.h, 0.5f / 255.0f, 2.0f);
				emitGeometry(L, c, s, flushQuads);
			}
			g_gl.Disable(GL_STENCIL_TEST);
			g_gl.Enable(GL_BLEND);
			bindTarget(canvas, SFPT_VW, SFPT_VH, lit);
			curTex = 0;
			run = none;
		};

		float lastOpt0 = -1.0f, lastOpt1 = -1.0f, lastOpt2 = -1.0f;
		for (size_t k = pass.first; k < end; ++k) {
			const gpu_cmd& c = L.cmds[k];
			const PaintSrc s = where(k);
			if (run != none && !c.keep) { flushQuads(); keepRun(k); lastOpt0 = -1.0f; }
			if (run == none && c.keep) {
				flushQuads();
				RectI b = { SFPT_VW, SFPT_VH, 0, 0 };
				for (size_t j = k; j < end && L.cmds[j].keep; ++j) cmdBox(L, L.cmds[j], b);
				blitTexRect(canvas, b, g_gpu.snap);
				bindTarget(canvas, SFPT_VW, SFPT_VH, lit);
				run = k;
			}
			const bool scaled = c.kind == CMD_IMAGE && c.scaled;
			int want = (c.kind != CMD_IMAGE ? PR_PLAIN
			         : (c.scaled ? PR_SCALE
			         : ((c.opaque || s.row || c.desat) ? PR_COLOR : PR_PLAIN)));

			const bool needTex  = (s.tex != curTex || scaled);
			const bool needProg = (g_gpu.curProg != want);
			const float opt0 = c.opaque ? 1.0f : 0.0f;
			const float opt1 = (s.row + 0.5f) / (float)SFPT_ROWS;
			const float opt2 = (float)c.desat;
			const bool needOpt = (want != PR_PLAIN) &&
			                     (needProg || opt0 != lastOpt0 || opt1 != lastOpt1 || opt2 != lastOpt2);

			if (needTex || needProg || needOpt) {
				flushQuads();
			}
			if (needTex) {
				g_gl.ActiveTexture(GL_TEXTURE0);
				g_gl.BindTexture(GL_TEXTURE_2D, s.tex);
				setInv(scaled ? 1.0f : 1.0f / s.w, scaled ? 1.0f : 1.0f / s.h);
				curTex = scaled ? 0 : s.tex;
			}
			if (needProg) useProg(want);
			if (needOpt) {
				setOpt(opt0, opt1, opt2);
				lastOpt0 = opt0; lastOpt1 = opt1; lastOpt2 = opt2;
			}
			emitGeometry(L, c, s, flushQuads, !scaled);
		}
		flushQuads();
		if (run != none) keepRun(end);

		// 3c) FASE 5 aux pass (normal/material/depth) when dynamic lighting is enabled
		if (!pass.aux) continue;
		const bool fastAux = (Sf2hdLightReflections() == 0);
		bindTarget(g_gpu.aux, SFPT_VW, SFPT_VH, !fastAux);
		const float aa = ((pass.aux_clear >> 24) & 0xFF) / 255.0f;
		const float ar = ((pass.aux_clear >> 16) & 0xFF) / 255.0f;
		const float ag = ((pass.aux_clear >>  8) & 0xFF) / 255.0f;
		const float ab = ((pass.aux_clear      ) & 0xFF) / 255.0f;
		g_gl.ClearColor(ar, ag, ab, aa);
		if (!fastAux && pass.aux_clear) {
			g_gl.ClearStencil(1);
			g_gl.StencilMask(0xFF);
			scissoredClear(GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		} else {
			scissoredClear(GL_COLOR_BUFFER_BIT);
		}
		g_gl.Disable(GL_BLEND);
		if (fastAux) g_gl.Disable(GL_STENCIL_TEST);
		else         g_gl.Enable(GL_STENCIL_TEST);
		setInv(1.0f, 1.0f);
		GLuint relief = 0;
		curTex = 0;
		for (size_t k = pass.first; k < end; ++k) {
			const gpu_cmd& c = L.cmds[k];
			if (!c.aux) continue;
			const PaintSrc s = where(k);
			const bool image = c.kind == CMD_IMAGE;
			const bool solid = c.kind == CMD_NATIVE || (image && c.opaque);
			if (s.tex != curTex) { g_gl.ActiveTexture(GL_TEXTURE0); g_gl.BindTexture(GL_TEXTURE_2D, curTex = s.tex); }
			if (g_gpu.maps[k] != relief) { g_gl.ActiveTexture(GL_TEXTURE3); g_gl.BindTexture(GL_TEXTURE_2D, relief = g_gpu.maps[k]); }
			useProg(image && c.scaled ? PR_MARKS : PR_MARK);
			const uint32_t step = (s.mw && c.tw) ? (uint32_t)(((uint64_t)(uint32_t)s.mw * 65536ULL) / (uint32_t)c.tw) : 0u;
			const float am[4] = { c.mat / 255.0f, (image && c.flip_x) ? 1.0f : 0.0f, c.div ? 1.0f : 0.0f, c.s3 ? 1.0f : 0.0f };
			const float ad[4] = { (float)s.mw, (float)s.mh, (float)std::max((int)c.tw, 1), (float)std::max((int)c.th, 1) };
			const float st[4] = { (float)(step >> 8), (float)(step & 255u), s.mw ? 1.0f / s.mw : 0.0f, s.mh ? 1.0f / s.mh : 0.0f };
			const float at[4] = { 1.0f / s.w, 1.0f / s.h, (solid ? 0.5f : (fastAux ? 64.0f : 127.5f)) / 255.0f, 2.0f };
			setAuxUniforms(am, ad, st, at);
			const GLint some = c.mat ? 1 : 0;
			emitGeometry(L, c, s, [&]() {
				if (fastAux) { flushQuads(); return; }
				g_gl.StencilFunc(GL_ALWAYS, some, 1);
				g_gl.StencilMask(1);
				if (solid) { flushQuads(); return; }
				flushQuadsDual([&]() {
					setAt(at[0], at[1], 0.5f / 255.0f, 127.5f / 255.0f);
					g_gl.StencilFunc(GL_NOTEQUAL, 1, 1);
					g_gl.StencilMask(some ? 1 : 0);
				});
				setAt(at[0], at[1], at[2], at[3]);
			});
		}
		g_gl.Disable(GL_STENCIL_TEST);
		g_gl.Enable(GL_BLEND);
	}

	// Restore default framebuffer & state cleanly
	g_gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
	g_gl.BindVertexArray(0);
	g_gl.UseProgram(0);
	g_gl.Disable(GL_STENCIL_TEST);
	g_gl.Disable(GL_BLEND);
	g_gl.ActiveTexture(GL_TEXTURE0);
	g_gpu.lastWhy = GPU_DONE;
	g_gpu.lastPaintMs = (double)(gpuNowUs() - tPaint0) / 1000.0;
	return GPU_DONE;
}

} // namespace

bool Sf2hdGpuInit() {
	if (g_gpu.ready) return true;
	if (!g_gl.load()) return false;

	GLuint vs = compileShader(GL_VERTEX_SHADER, kPaintVS, "paint_vs");
	if (!vs) return false;
	for (int i = 0; i < PR_COUNT; ++i) {
		if (!buildProgram(i, vs)) {
			g_gl.DeleteShader(vs);
			Sf2hdGpuShutdown();
			return false;
		}
	}
	g_gl.DeleteShader(vs);

	g_gl.GenFramebuffers(1, &g_gpu.fbo);
	g_gl.GenFramebuffers(1, &g_gpu.fboRead);

	g_gpu.rt[0] = createTex2D(SFPT_W, SFPT_H, nullptr);
	g_gpu.rt[1] = createTex2D(SFPT_W, SFPT_H, nullptr);
	for (int i = 0; i < 4; ++i) {
		g_gpu.atlas[i] = createTex2D(SFPT_W, SFPT_PH, nullptr);
		g_gpu.rows[i]  = createTex2D(256, SFPT_ROWS, nullptr);
		g_gpu.lastRowsUsed[i] = 0;
	}

	// Pre-clear rt[0] (opaque black margin) & rt[1] (transparent margin)
	g_gl.BindFramebuffer(GL_FRAMEBUFFER, g_gpu.fbo);
	g_gl.Viewport(0, 0, SFPT_W, SFPT_H);
	g_gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_gpu.rt[0], 0);
	g_gl.ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	g_gl.Clear(GL_COLOR_BUFFER_BIT);
	g_gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_gpu.rt[1], 0);
	g_gl.ClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	g_gl.Clear(GL_COLOR_BUFFER_BIT);
	g_gl.BindFramebuffer(GL_FRAMEBUFFER, 0);

	// Static quad index buffer & streaming ring vertex buffer (16384 quads = 1 MB)
	std::vector<uint16_t> idx(SFPT_QUADS * 6);
	static const uint16_t kO[6] = { 0, 1, 2, 2, 1, 3 };
	for (int i = 0; i < SFPT_QUADS; ++i)
		for (int k = 0; k < 6; ++k)
			idx[i * 6 + k] = (uint16_t)(i * 4 + kO[k]);

	g_gl.GenVertexArrays(1, &g_gpu.vao);
	g_gl.BindVertexArray(g_gpu.vao);
	g_gl.GenBuffers(1, &g_gpu.vbo);
	g_gl.BindBuffer(GL_ARRAY_BUFFER, g_gpu.vbo);
	const ptrdiff_t kVboBytes = (ptrdiff_t)((size_t)SFPT_VBO_QUADS * 4u * sizeof(PaintVert));
	g_gpu.vboMapped = nullptr;
	if (g_gl.BufferStorage) {
		const GLbitfield flags = GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;
		g_gl.BufferStorage(GL_ARRAY_BUFFER, kVboBytes, nullptr, flags);
		g_gpu.vboMapped = (PaintVert*)g_gl.MapBufferRange(GL_ARRAY_BUFFER, 0, kVboBytes, flags);
	}
	if (!g_gpu.vboMapped) {
		g_gl.BufferData(GL_ARRAY_BUFFER, kVboBytes, nullptr, GL_STREAM_DRAW);
	}
	g_gpu.vboCursor = 0;
	g_gl.GenBuffers(1, &g_gpu.ebo);
	g_gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_gpu.ebo);
	g_gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, (ptrdiff_t)(idx.size() * sizeof(uint16_t)), idx.data(), GL_STATIC_DRAW);
	g_gl.EnableVertexAttribArray(0);
	g_gl.VertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(PaintVert), (void*)0);
	g_gl.BindVertexArray(0);

	// Pre-warm all compositor shader programs with BOTH blend ON/OFF & stencil ON/OFF so Mesa
	// compiles every GPU pipeline state variant at boot (zero runtime compilation stutter!).
	ensureLitTargets();
	bindTarget(g_gpu.rt[0], 2, 2, true);
	for (int u = 0; u < 4; ++u) { g_gl.ActiveTexture(GL_TEXTURE0 + u); g_gl.BindTexture(GL_TEXTURE_2D, g_gpu.rows[0]); }
	g_gpu.curProg = -1;
	for (int blendMode = 0; blendMode < 2; ++blendMode) {
		if (blendMode) {
			g_gl.Enable(GL_BLEND);
			g_gl.BlendEquationSeparate(GL_FUNC_ADD, GL_FUNC_ADD);
			g_gl.BlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
		} else {
			g_gl.Disable(GL_BLEND);
		}
		for (int p = 0; p < PR_COUNT; ++p) {
			useProg(p);
			pushQuad(0, 0, 2, 2, 0, 0, 1, 1);
			flushQuads();
		}
	}
	g_gl.Disable(GL_BLEND);
	g_gl.BindFramebuffer(GL_FRAMEBUFFER, 0);
	g_gl.BindVertexArray(0);
	g_gl.UseProgram(0);
	g_gl.ActiveTexture(GL_TEXTURE0);
	if (g_gl.Finish) g_gl.Finish();

	g_gpu.ready = true;
	printf("[SF2GPU] OpenGL 4.5 GPU Store + Hardware Compositor initialized (persistentVBO=%d)!\n", g_gpu.vboMapped ? 1 : 0);
	return true;
}

void Sf2hdGpuShutdown() {
	if (g_gpu.painterRegistered) {
		Sf2hdGpuPainter(nullptr);
		g_gpu.painterRegistered = false;
	}
	for (auto& kv : g_gpu.store)
		if (kv.second.tex) g_gl.DeleteTextures(1, &kv.second.tex);
	g_gpu.store.clear();
	g_gpu.storeBytes = 0;
	for (int i = 0; i < SFPT_TINTS; ++i) {
		if (g_gpu.tints[i].tex) { g_gl.DeleteTextures(1, &g_gpu.tints[i].tex); g_gpu.tints[i].tex = 0; }
	}
	GLuint texs[] = { g_gpu.rt[0], g_gpu.rt[1], g_gpu.aux, g_gpu.behind, g_gpu.snap,
	                  g_gpu.atlas[0], g_gpu.atlas[1], g_gpu.atlas[2], g_gpu.atlas[3],
	                  g_gpu.rows[0], g_gpu.rows[1], g_gpu.rows[2], g_gpu.rows[3] };
	for (GLuint t : texs) if (t) g_gl.DeleteTextures(1, &t);
	g_gpu.rt[0] = g_gpu.rt[1] = g_gpu.aux = g_gpu.behind = g_gpu.snap = 0;
	for (int i = 0; i < 4; ++i) { g_gpu.atlas[i] = 0; g_gpu.rows[i] = 0; }
	g_gpu.epochIdx.clear();
	g_gpu.prefetchCursor = 0;
	g_gpu.storeEpoch = ~0u;
	if (g_gpu.depthRb) { g_gl.DeleteRenderbuffers(1, &g_gpu.depthRb); g_gpu.depthRb = 0; }
	if (g_gpu.fbo) { g_gl.DeleteFramebuffers(1, &g_gpu.fbo); g_gpu.fbo = 0; }
	if (g_gpu.fboRead) { g_gl.DeleteFramebuffers(1, &g_gpu.fboRead); g_gpu.fboRead = 0; }
	if (g_gpu.vbo) {
		if (g_gpu.vboMapped) { g_gl.BindBuffer(GL_ARRAY_BUFFER, g_gpu.vbo); g_gl.UnmapBuffer(GL_ARRAY_BUFFER); g_gpu.vboMapped = nullptr; }
		g_gl.DeleteBuffers(1, &g_gpu.vbo); g_gpu.vbo = 0;
	}
	if (g_gpu.ebo) { g_gl.DeleteBuffers(1, &g_gpu.ebo); g_gpu.ebo = 0; }
	if (g_gpu.vao) { g_gl.DeleteVertexArrays(1, &g_gpu.vao); g_gpu.vao = 0; }
	for (int i = 0; i < PR_COUNT; ++i) {
		if (g_gpu.progs[i].prog) { g_gl.DeleteProgram(g_gpu.progs[i].prog); g_gpu.progs[i].prog = 0; }
	}
	g_gpu.ready = false;
	g_gpu.litReady = false;
	for (int i = 0; i < 4; ++i) g_gpu.lastRowsUsed[i] = 0;
}

void Sf2hdGpuTick() {
	if (!g_gpu.ready) return;
	if (Sf2hdStoreOn()) {
		Sf2hdStoreAccess(storeStepCb, nullptr);
	}
	if (Sf2hdGpuWanted()) {
		if (!g_gpu.painterRegistered) {
			sf2hd::gpu_painter gp{};
			gp.paint = paintListCb;
			gp.check = nullptr;
			Sf2hdGpuPainter(&gp);
			g_gpu.painterRegistered = true;
			printf("[SF2GPU] Registered OpenGL hardware painter with sf2hd_core!\n");
		}
	} else if (g_gpu.painterRegistered) {
		Sf2hdGpuPainter(nullptr);
		g_gpu.painterRegistered = false;
	}
}

bool Sf2hdGpuIsReady()       { return g_gpu.ready; }
uint32_t Sf2hdGpuGetRt0()    { return g_gpu.rt[0]; }
uint32_t Sf2hdGpuGetRt1()    { return g_gpu.rt[1]; }
uint32_t Sf2hdGpuGetAux()    { return g_gpu.aux; }
uint32_t Sf2hdGpuGetBehind() { return g_gpu.behind; }

void Sf2hdGpuStats(int* texCount, float* vramMB, int* lastQuads, bool* frameOnGpu, int* lastWhy) {
	if (texCount)   *texCount   = (int)g_gpu.store.size();
	if (vramMB)     *vramMB     = (float)g_gpu.storeBytes / (1024.0f * 1024.0f);
	if (lastQuads)  *lastQuads  = g_gpu.lastQuads;
	if (frameOnGpu) *frameOnGpu = Sf2hdFrameOnGpu();
	if (lastWhy)    *lastWhy    = g_gpu.lastWhy;
}

double Sf2hdGpuLastPaintMs() { return g_gpu.lastPaintMs; }
