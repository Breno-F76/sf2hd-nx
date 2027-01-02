// Nintendo Switch OpenGL 4.5 Core (EGL + switch-mesa) presenter for SF2CE HD + Dear ImGui.
#include "switch_gl.h"
#include "switch_sf2hd_gpu.h"
#include "switch_sf2hd_light.h"
#include "switch_globo.h"
#include "switch_hud_v107.h"
#include "switch_cine_v107.h"
#include "switch_stage3d.h"
#include "switch_vfs.h"
#include "sf2hd_globo.h"

#ifdef __SWITCH__
#include <EGL/egl.h>
#include <EGL/eglext.h>
extern "C" {
#include <switch/display/native_window.h>
}
#ifndef APIENTRY
#define APIENTRY
#endif
#endif
#include <GL/gl.h>

#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "stb_image.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

// SF2HD view/camera exports from sf2hd_fbneo.cpp
extern int  Sf2hdWideView();
extern unsigned Sf2hdTituloFondo();
extern void Sf2hdZoomGeometry(float* zoom, float* anchor, float* phase);
extern float Sf2hdPresentAnchor(float crop);
extern void Sf2hdReportPresented(int uploaded);
extern bool Sf2hdFrameOnGpu();

#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_ARRAY_BUFFER 0x8892
#define GL_DYNAMIC_DRAW 0x88E8
#define GL_TEXTURE0 0x84C0
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_BGRA 0x80E1
#define GL_RGBA8 0x8058
#endif

namespace {
// Minimal GL 4.5 function pointers resolved via eglGetProcAddress (including GL 1.1 core for Switch Mesa)
using PFNGLBINDTEXTUREPROC = void (APIENTRY*)(GLenum, GLuint);
using PFNGLBLENDFUNCPROC = void (APIENTRY*)(GLenum, GLenum);
using PFNGLCLEARPROC = void (APIENTRY*)(GLbitfield);
using PFNGLCLEARCOLORPROC = void (APIENTRY*)(GLfloat, GLfloat, GLfloat, GLfloat);
using PFNGLDELETETEXTURESPROC = void (APIENTRY*)(GLsizei, const GLuint*);
using PFNGLDISABLEPROC = void (APIENTRY*)(GLenum);
using PFNGLDRAWARRAYSPROC = void (APIENTRY*)(GLenum, GLint, GLsizei);
using PFNGLENABLEPROC = void (APIENTRY*)(GLenum);
using PFNGLGENTEXTURESPROC = void (APIENTRY*)(GLsizei, GLuint*);
using PFNGLGETSTRINGPROC = const GLubyte* (APIENTRY*)(GLenum);
using PFNGLSCISSORPROC = void (APIENTRY*)(GLint, GLint, GLsizei, GLsizei);
using PFNGLTEXIMAGE2DPROC = void (APIENTRY*)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
using PFNGLTEXPARAMETERIPROC = void (APIENTRY*)(GLenum, GLenum, GLint);
using PFNGLTEXSUBIMAGE2DPROC = void (APIENTRY*)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void*);
using PFNGLVIEWPORTPROC = void (APIENTRY*)(GLint, GLint, GLsizei, GLsizei);
using PFNGLCREATESHADERPROC = GLuint (APIENTRY*)(GLenum);
using PFNGLSHADERSOURCEPROC = void (APIENTRY*)(GLuint, GLsizei, const char* const*, const GLint*);
using PFNGLCOMPILESHADERPROC = void (APIENTRY*)(GLuint);
using PFNGLGETSHADERIVPROC = void (APIENTRY*)(GLuint, GLenum, GLint*);
using PFNGLGETSHADERINFOLOGPROC = void (APIENTRY*)(GLuint, GLsizei, GLsizei*, char*);
using PFNGLDELETESHADERPROC = void (APIENTRY*)(GLuint);
using PFNGLCREATEPROGRAMPROC = GLuint (APIENTRY*)();
using PFNGLATTACHSHADERPROC = void (APIENTRY*)(GLuint, GLuint);
using PFNGLLINKPROGRAMPROC = void (APIENTRY*)(GLuint);
using PFNGLGETPROGRAMIVPROC = void (APIENTRY*)(GLuint, GLenum, GLint*);
using PFNGLDELETEPROGRAMPROC = void (APIENTRY*)(GLuint);
using PFNGLUSEPROGRAMPROC = void (APIENTRY*)(GLuint);
using PFNGLGETUNIFORMLOCATIONPROC = GLint (APIENTRY*)(GLuint, const char*);
using PFNGLUNIFORM1IPROC = void (APIENTRY*)(GLint, GLint);
using PFNGLUNIFORM4FPROC = void (APIENTRY*)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
using PFNGLGENVERTEXARRAYSPROC = void (APIENTRY*)(GLsizei, GLuint*);
using PFNGLBINDVERTEXARRAYPROC = void (APIENTRY*)(GLuint);
using PFNGLDELETEVERTEXARRAYSPROC = void (APIENTRY*)(GLsizei, const GLuint*);
using PFNGLGENBUFFERSPROC = void (APIENTRY*)(GLsizei, GLuint*);
using PFNGLBINDBUFFERPROC = void (APIENTRY*)(GLenum, GLuint);
using PFNGLBUFFERDATAPROC = void (APIENTRY*)(GLenum, ptrdiff_t, const void*, GLenum);
using PFNGLBUFFERSUBDATAPROC = void (APIENTRY*)(GLenum, ptrdiff_t, ptrdiff_t, const void*);
using PFNGLDELETEBUFFERSPROC = void (APIENTRY*)(GLsizei, const GLuint*);
using PFNGLENABLEVERTEXATTRIBARRAYPROC = void (APIENTRY*)(GLuint);
using PFNGLVERTEXATTRIBPOINTERPROC = void (APIENTRY*)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
using PFNGLACTIVETEXTUREPROC = void (APIENTRY*)(GLenum);

struct GlFns {
	PFNGLBINDTEXTUREPROC BindTexture = nullptr;
	PFNGLBLENDFUNCPROC BlendFunc = nullptr;
	PFNGLCLEARPROC Clear = nullptr;
	PFNGLCLEARCOLORPROC ClearColor = nullptr;
	PFNGLDELETETEXTURESPROC DeleteTextures = nullptr;
	PFNGLDISABLEPROC Disable = nullptr;
	PFNGLDRAWARRAYSPROC DrawArrays = nullptr;
	PFNGLENABLEPROC Enable = nullptr;
	PFNGLGENTEXTURESPROC GenTextures = nullptr;
	PFNGLGETSTRINGPROC GetString = nullptr;
	PFNGLSCISSORPROC Scissor = nullptr;
	PFNGLTEXIMAGE2DPROC TexImage2D = nullptr;
	PFNGLTEXPARAMETERIPROC TexParameteri = nullptr;
	PFNGLTEXSUBIMAGE2DPROC TexSubImage2D = nullptr;
	PFNGLVIEWPORTPROC Viewport = nullptr;
	PFNGLCREATESHADERPROC CreateShader = nullptr;
	PFNGLSHADERSOURCEPROC ShaderSource = nullptr;
	PFNGLCOMPILESHADERPROC CompileShader = nullptr;
	PFNGLGETSHADERIVPROC GetShaderiv = nullptr;
	PFNGLGETSHADERINFOLOGPROC GetShaderInfoLog = nullptr;
	PFNGLDELETESHADERPROC DeleteShader = nullptr;
	PFNGLCREATEPROGRAMPROC CreateProgram = nullptr;
	PFNGLATTACHSHADERPROC AttachShader = nullptr;
	PFNGLLINKPROGRAMPROC LinkProgram = nullptr;
	PFNGLGETPROGRAMIVPROC GetProgramiv = nullptr;
	PFNGLDELETEPROGRAMPROC DeleteProgram = nullptr;
	PFNGLUSEPROGRAMPROC UseProgram = nullptr;
	PFNGLGETUNIFORMLOCATIONPROC GetUniformLocation = nullptr;
	PFNGLUNIFORM1IPROC Uniform1i = nullptr;
	PFNGLUNIFORM4FPROC Uniform4f = nullptr;
	PFNGLGENVERTEXARRAYSPROC GenVertexArrays = nullptr;
	PFNGLBINDVERTEXARRAYPROC BindVertexArray = nullptr;
	PFNGLDELETEVERTEXARRAYSPROC DeleteVertexArrays = nullptr;
	PFNGLGENBUFFERSPROC GenBuffers = nullptr;
	PFNGLBINDBUFFERPROC BindBuffer = nullptr;
	PFNGLBUFFERDATAPROC BufferData = nullptr;
	PFNGLBUFFERSUBDATAPROC BufferSubData = nullptr;
	PFNGLDELETEBUFFERSPROC DeleteBuffers = nullptr;
	PFNGLENABLEVERTEXATTRIBARRAYPROC EnableVertexAttribArray = nullptr;
	PFNGLVERTEXATTRIBPOINTERPROC VertexAttribPointer = nullptr;
	PFNGLACTIVETEXTUREPROC ActiveTexture = nullptr;

	bool load() {
#ifdef __SWITCH__
		auto get = [](const char* n) -> void* { return (void*)eglGetProcAddress(n); };
#define LOAD(x) x = reinterpret_cast<decltype(x)>(get("gl" #x)); if (!x) return false
		LOAD(BindTexture); LOAD(BlendFunc); LOAD(Clear); LOAD(ClearColor);
		LOAD(DeleteTextures); LOAD(Disable); LOAD(DrawArrays); LOAD(Enable);
		LOAD(GenTextures); LOAD(GetString); LOAD(Scissor); LOAD(TexImage2D);
		LOAD(TexParameteri); LOAD(TexSubImage2D); LOAD(Viewport);
		LOAD(CreateShader); LOAD(ShaderSource); LOAD(CompileShader);
		LOAD(GetShaderiv); LOAD(GetShaderInfoLog); LOAD(DeleteShader);
		LOAD(CreateProgram); LOAD(AttachShader); LOAD(LinkProgram);
		LOAD(GetProgramiv); LOAD(DeleteProgram); LOAD(UseProgram);
		LOAD(GetUniformLocation); LOAD(Uniform1i); LOAD(Uniform4f);
		LOAD(GenVertexArrays); LOAD(BindVertexArray); LOAD(DeleteVertexArrays);
		LOAD(GenBuffers); LOAD(BindBuffer); LOAD(BufferData); LOAD(BufferSubData);
		LOAD(DeleteBuffers); LOAD(EnableVertexAttribArray); LOAD(VertexAttribPointer);
		LOAD(ActiveTexture);
#undef LOAD
		return true;
#else
		return false;
#endif
	}
};

static const char* kQuadVS = R"GLSL(
#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
out vec2 vUV;
void main() {
    gl_Position = vec4(aPos, 0.0, 1.0);
    vUV = aUV;
}
)GLSL";

static const char* kQuadFS = R"GLSL(
#version 330 core
in vec2 vUV;
uniform sampler2D uTex;
uniform int uForceOpaque;
out vec4 FragColor;
void main() {
    vec4 c = texture(uTex, vUV);
    FragColor = uForceOpaque != 0 ? vec4(c.rgb, 1.0) : c;
}
)GLSL";

} // namespace

struct SwitchGL::Impl {
#ifdef __SWITCH__
	EGLDisplay dpy = EGL_NO_DISPLAY;
	EGLSurface surf = EGL_NO_SURFACE;
	EGLContext ctx = EGL_NO_CONTEXT;
	NWindow* nwin = nullptr;
#endif
	GlFns gl;
	GLuint prog = 0;
	GLint uTex = -1, uForceOpaque = -1;
	GLuint vao = 0, vbo = 0;
	GLuint hdTex = 0, hudTex = 0, natTex = 0;
	GLuint uiBgTex = 0, uiLogoTex = 0;
	int uiBgW = 0, uiBgH = 0, uiLogoW = 0, uiLogoH = 0;
	ImFont* fontBody = nullptr;
	ImFont* fontTitle = nullptr;
	ImFont* fontSmall = nullptr;
	int hdTexW = 0, hdTexH = 0;
	int natTexW = 0, natTexH = 0;
	std::vector<uint32_t> hudCache;
	uint8_t hudRowsCache[896] = {};
	bool imguiReady = false;
	bool lastVsync = true;

	GLuint compileShader(GLenum type, const char* src) {
		GLuint s = gl.CreateShader(type);
		gl.ShaderSource(s, 1, &src, nullptr);
		gl.CompileShader(s);
		GLint ok = 0;
		gl.GetShaderiv(s, GL_COMPILE_STATUS, &ok);
		if (!ok) {
			char log[512] = {};
			gl.GetShaderInfoLog(s, sizeof(log) - 1, nullptr, log);
			printf("[SwitchGL] shader error: %s\n", log);
			gl.DeleteShader(s);
			return 0;
		}
		return s;
	}

	void drawQuadPx(float x0, float y0, float x1, float y1, int fbW, int fbH, float u1, float v1, int forceOpaque) {
		// Convert top-left pixel coords to NDC (-1..+1, +Y up)
		float lx0 = (x0 / (float)fbW) * 2.0f - 1.0f;
		float lx1 = (x1 / (float)fbW) * 2.0f - 1.0f;
		float ly0 = 1.0f - (y0 / (float)fbH) * 2.0f;
		float ly1 = 1.0f - (y1 / (float)fbH) * 2.0f;
		const float verts[4 * 4] = {
			lx0, ly0, 0.0f, 0.0f,
			lx1, ly0, u1,   0.0f,
			lx0, ly1, 0.0f, v1,
			lx1, ly1, u1,   v1,
		};
		gl.UseProgram(prog);
		gl.Uniform1i(uTex, 0);
		gl.Uniform1i(uForceOpaque, forceOpaque);
		gl.BindVertexArray(vao);
		gl.BindBuffer(GL_ARRAY_BUFFER, vbo);
		gl.BufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verts), verts);
		gl.DrawArrays(GL_TRIANGLE_STRIP, 0, 4);
		gl.BindVertexArray(0);
	}
};

bool SwitchGL::init(int width, int height) {
	shutdown();
	m_w = width;
	m_h = height;
	m_impl = new Impl();

#ifdef __SWITCH__
	m_impl->nwin = nwindowGetDefault();
	nwindowSetDimensions(m_impl->nwin, (uint32_t)width, (uint32_t)height);

	m_impl->dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
	if (m_impl->dpy == EGL_NO_DISPLAY) { printf("[SwitchGL] eglGetDisplay failed\n"); return false; }
	if (!eglInitialize(m_impl->dpy, nullptr, nullptr)) { printf("[SwitchGL] eglInitialize failed\n"); return false; }
	if (!eglBindAPI(EGL_OPENGL_API)) { printf("[SwitchGL] eglBindAPI failed\n"); return false; }

	static const EGLint fbAttribs[] = {
		EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT,
		EGL_SURFACE_TYPE,    EGL_WINDOW_BIT,
		EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8,
		EGL_NONE
	};
	EGLConfig cfg{};
	EGLint numCfg = 0;
	if (!eglChooseConfig(m_impl->dpy, fbAttribs, &cfg, 1, &numCfg) || numCfg == 0) {
		printf("[SwitchGL] eglChooseConfig failed\n");
		return false;
	}
	m_impl->surf = eglCreateWindowSurface(m_impl->dpy, cfg, m_impl->nwin, nullptr);
	if (m_impl->surf == EGL_NO_SURFACE) { printf("[SwitchGL] eglCreateWindowSurface failed\n"); return false; }

	static const EGLint ctx45[] = {
		EGL_CONTEXT_OPENGL_PROFILE_MASK_KHR, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT_KHR,
		EGL_CONTEXT_MAJOR_VERSION_KHR, 4, EGL_CONTEXT_MINOR_VERSION_KHR, 5, EGL_NONE
	};
	static const EGLint ctx33[] = {
		EGL_CONTEXT_OPENGL_PROFILE_MASK_KHR, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT_KHR,
		EGL_CONTEXT_MAJOR_VERSION_KHR, 3, EGL_CONTEXT_MINOR_VERSION_KHR, 3, EGL_NONE
	};
	static const EGLint ctxDef[] = { EGL_NONE };
	const EGLint* tries[] = { ctx45, ctx33, ctxDef };
	for (const EGLint* a : tries) {
		m_impl->ctx = eglCreateContext(m_impl->dpy, cfg, EGL_NO_CONTEXT, a);
		if (m_impl->ctx != EGL_NO_CONTEXT) break;
	}
	if (m_impl->ctx == EGL_NO_CONTEXT) { printf("[SwitchGL] eglCreateContext failed\n"); return false; }
	if (!eglMakeCurrent(m_impl->dpy, m_impl->surf, m_impl->surf, m_impl->ctx)) {
		printf("[SwitchGL] eglMakeCurrent failed\n");
		return false;
	}
	eglSwapInterval(m_impl->dpy, 1);
#endif

	if (!m_impl->gl.load()) {
		printf("[SwitchGL] failed to load GL function pointers\n");
		return false;
	}

	GLuint vs = m_impl->compileShader(GL_VERTEX_SHADER, kQuadVS);
	GLuint fs = m_impl->compileShader(GL_FRAGMENT_SHADER, kQuadFS);
	if (!vs || !fs) return false;
	m_impl->prog = m_impl->gl.CreateProgram();
	m_impl->gl.AttachShader(m_impl->prog, vs);
	m_impl->gl.AttachShader(m_impl->prog, fs);
	m_impl->gl.LinkProgram(m_impl->prog);
	m_impl->gl.DeleteShader(vs);
	m_impl->gl.DeleteShader(fs);
	m_impl->uTex = m_impl->gl.GetUniformLocation(m_impl->prog, "uTex");
	m_impl->uForceOpaque = m_impl->gl.GetUniformLocation(m_impl->prog, "uForceOpaque");

	m_impl->gl.GenVertexArrays(1, &m_impl->vao);
	m_impl->gl.BindVertexArray(m_impl->vao);
	m_impl->gl.GenBuffers(1, &m_impl->vbo);
	m_impl->gl.BindBuffer(GL_ARRAY_BUFFER, m_impl->vbo);
	m_impl->gl.BufferData(GL_ARRAY_BUFFER, 4 * 4 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
	m_impl->gl.EnableVertexAttribArray(0);
	m_impl->gl.VertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	m_impl->gl.EnableVertexAttribArray(1);
	m_impl->gl.VertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
	m_impl->gl.BindVertexArray(0);

	m_impl->gl.GenTextures(1, &m_impl->hdTex);
	m_impl->gl.GenTextures(1, &m_impl->hudTex);
	m_impl->gl.GenTextures(1, &m_impl->natTex);
	for (GLuint t : {m_impl->hdTex, m_impl->hudTex, m_impl->natTex}) {
		m_impl->gl.BindTexture(GL_TEXTURE_2D, t);
		m_impl->gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		m_impl->gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		m_impl->gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		m_impl->gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}
	m_impl->gl.BindTexture(GL_TEXTURE_2D, m_impl->hudTex);
	m_impl->gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1536, 896, 0, GL_BGRA, GL_UNSIGNED_BYTE, nullptr);
	m_impl->gl.BindTexture(GL_TEXTURE_2D, 0);

	// Initialize Dear ImGui on our OpenGL 3.3+ core context with official SF2HD PC Launcher theme & BarlowCondensed fonts
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.IniFilename = nullptr;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
	io.BackendFlags |= ImGuiBackendFlags_HasGamepad;

	// Load official SF2HD BarlowCondensed fonts with Portuguese/Spanish Latin-1 accents
	static const ImWchar kLatinRanges[] = { 0x0020, 0x00FF, 0x2013, 0x2026, 0 };
	auto tryFont = [&](const char* path, float sz) -> ImFont* {
		std::string rp = Sf2hdResolvePath(path);
		FILE* f = fopen(rp.c_str(), "rb");
		if (!f) return nullptr;
		fclose(f);
		return io.Fonts->AddFontFromFileTTF(rp.c_str(), sz, nullptr, kLatinRanges);
	};
	m_impl->fontBody  = tryFont("sf2hd/lanzador/fuentes/BarlowCondensed-SemiBold.ttf", 25.0f);
	m_impl->fontTitle = tryFont("sf2hd/lanzador/fuentes/BarlowCondensed-ExtraBoldItalic.ttf", 36.0f);
	m_impl->fontSmall = tryFont("sf2hd/lanzador/fuentes/BarlowCondensed-Medium.ttf", 21.0f);
	if (!m_impl->fontBody) {
		io.Fonts->AddFontDefault();
		io.FontGlobalScale = 1.45f;
	} else {
		io.FontDefault = m_impl->fontBody;
		io.FontGlobalScale = 1.0f;
	}

	// Official SF2HD PC palette (from sf2hd/lanzador/mascara/mascara.js):
	// Obsidian #06080e / #10151f / #1e2735, border #46546a, cream text #ece7dc, signature gold-amber #ffbe48 / #ff9a3c
	ImGui::StyleColorsDark();
	ImGuiStyle& st = ImGui::GetStyle();
	st.WindowRounding    = 8.0f;
	st.ChildRounding     = 6.0f;
	st.FrameRounding     = 5.0f;
	st.PopupRounding     = 6.0f;
	st.ScrollbarRounding = 6.0f;
	st.GrabRounding      = 5.0f;
	st.WindowBorderSize  = 1.5f;
	st.FrameBorderSize   = 1.0f;
	st.WindowPadding     = ImVec2(18.0f, 16.0f);
	st.FramePadding      = ImVec2(12.0f, 8.0f);
	st.ItemSpacing       = ImVec2(10.0f, 9.0f);

	ImVec4* col = st.Colors;
	col[ImGuiCol_Text]                 = ImVec4(0.925f, 0.906f, 0.863f, 1.00f); // #ece7dc
	col[ImGuiCol_TextDisabled]         = ImVec4(0.620f, 0.640f, 0.680f, 0.85f);
	col[ImGuiCol_WindowBg]             = ImVec4(0.063f, 0.082f, 0.122f, 0.94f); // #10151f
	col[ImGuiCol_ChildBg]              = ImVec4(0.035f, 0.047f, 0.075f, 0.78f); // #090c12
	col[ImGuiCol_PopupBg]              = ImVec4(0.055f, 0.075f, 0.115f, 0.97f);
	col[ImGuiCol_Border]               = ImVec4(0.275f, 0.329f, 0.416f, 0.65f); // #46546a
	col[ImGuiCol_FrameBg]              = ImVec4(0.118f, 0.153f, 0.208f, 0.92f); // #1e2735
	col[ImGuiCol_FrameBgHovered]       = ImVec4(0.190f, 0.240f, 0.320f, 0.96f);
	col[ImGuiCol_FrameBgActive]        = ImVec4(0.250f, 0.210f, 0.120f, 0.98f);
	col[ImGuiCol_TitleBg]              = ImVec4(0.035f, 0.047f, 0.075f, 0.98f);
	col[ImGuiCol_TitleBgActive]        = ImVec4(0.063f, 0.082f, 0.122f, 0.98f);
	col[ImGuiCol_CheckMark]            = ImVec4(1.000f, 0.745f, 0.282f, 1.00f); // #ffbe48
	col[ImGuiCol_SliderGrab]           = ImVec4(1.000f, 0.745f, 0.282f, 0.95f);
	col[ImGuiCol_SliderGrabActive]     = ImVec4(1.000f, 0.604f, 0.235f, 1.00f); // #ff9a3c
	col[ImGuiCol_Button]               = ImVec4(0.118f, 0.153f, 0.208f, 0.92f);
	col[ImGuiCol_ButtonHovered]        = ImVec4(0.850f, 0.600f, 0.180f, 0.38f);
	col[ImGuiCol_ButtonActive]         = ImVec4(1.000f, 0.745f, 0.282f, 0.55f);
	col[ImGuiCol_Header]               = ImVec4(1.000f, 0.745f, 0.282f, 0.22f);
	col[ImGuiCol_HeaderHovered]        = ImVec4(1.000f, 0.745f, 0.282f, 0.38f);
	col[ImGuiCol_HeaderActive]         = ImVec4(1.000f, 0.604f, 0.235f, 0.52f);
	col[ImGuiCol_Separator]            = ImVec4(0.275f, 0.329f, 0.416f, 0.55f);
	col[ImGuiCol_PlotHistogram]        = ImVec4(1.000f, 0.745f, 0.282f, 1.00f); // Gold progress bar
	col[ImGuiCol_NavHighlight]         = ImVec4(1.000f, 0.745f, 0.282f, 0.95f);

	// Load official SF2HD launcher background & logo textures
	auto loadUiImg = [&](const char* path, GLuint& outTex, int& outW, int& outH) -> bool {
		int w = 0, h = 0, ch = 0;
		std::string rp = Sf2hdResolvePath(path);
		unsigned char* px = stbi_load(rp.c_str(), &w, &h, &ch, 4);
		if (!px || w <= 0 || h <= 0) return false;
		m_impl->gl.GenTextures(1, &outTex);
		m_impl->gl.BindTexture(GL_TEXTURE_2D, outTex);
		m_impl->gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		m_impl->gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		m_impl->gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		m_impl->gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		m_impl->gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
		stbi_image_free(px);
		outW = w; outH = h;
		return true;
	};
	if (!loadUiImg("sf2hd/lanzador/poster-menu-1.jpg", m_impl->uiBgTex, m_impl->uiBgW, m_impl->uiBgH)) {
		loadUiImg("sf2hd/lanzador/fondo-carga.jpg", m_impl->uiBgTex, m_impl->uiBgW, m_impl->uiBgH);
	}
	loadUiImg("sf2hd/lanzador/logo.png", m_impl->uiLogoTex, m_impl->uiLogoW, m_impl->uiLogoH);

	ImGui_ImplOpenGL3_Init("#version 330 core");
	m_impl->imguiReady = true;

	printf("[SwitchGL] OpenGL ready (%dx%d), renderer=%s\n", width, height, (const char*)m_impl->gl.GetString(GL_RENDERER));
	return true;
}

void SwitchGL::resize(int width, int height) {
	if (!m_impl || (width == m_w && height == m_h)) return;
	m_w = width;
	m_h = height;
#ifdef __SWITCH__
	if (m_impl->nwin) nwindowSetDimensions(m_impl->nwin, (uint32_t)width, (uint32_t)height);
#endif
}

void SwitchGL::shutdown() {
	if (!m_impl) return;
	Sf2hdHudV107Shutdown();
	Sf2hdCineV107Shutdown();
	if (m_impl->imguiReady) {
		ImGui_ImplOpenGL3_Shutdown();
		ImGui::DestroyContext();
		m_impl->imguiReady = false;
	}
	if (m_impl->hdTex) m_impl->gl.DeleteTextures(1, &m_impl->hdTex);
	if (m_impl->hudTex) m_impl->gl.DeleteTextures(1, &m_impl->hudTex);
	if (m_impl->natTex) m_impl->gl.DeleteTextures(1, &m_impl->natTex);
	if (m_impl->uiBgTex) m_impl->gl.DeleteTextures(1, &m_impl->uiBgTex);
	if (m_impl->uiLogoTex) m_impl->gl.DeleteTextures(1, &m_impl->uiLogoTex);
	if (m_impl->vbo) m_impl->gl.DeleteBuffers(1, &m_impl->vbo);
	if (m_impl->vao) m_impl->gl.DeleteVertexArrays(1, &m_impl->vao);
	if (m_impl->prog) m_impl->gl.DeleteProgram(m_impl->prog);
#ifdef __SWITCH__
	if (m_impl->dpy != EGL_NO_DISPLAY) {
		eglMakeCurrent(m_impl->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
		if (m_impl->ctx != EGL_NO_CONTEXT) eglDestroyContext(m_impl->dpy, m_impl->ctx);
		if (m_impl->surf != EGL_NO_SURFACE) eglDestroySurface(m_impl->dpy, m_impl->surf);
		eglTerminate(m_impl->dpy);
	}
#endif
	delete m_impl;
	m_impl = nullptr;
}

void SwitchGL::beginFrame() {
	if (!m_impl) return;
	m_impl->gl.Disable(GL_SCISSOR_TEST);
	m_impl->gl.Disable(GL_DEPTH_TEST);
	m_impl->gl.Disable(GL_BLEND);
	m_impl->gl.Viewport(0, 0, m_w, m_h);
	m_impl->gl.ClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	m_impl->gl.Clear(GL_COLOR_BUFFER_BIT);
}

void SwitchGL::drawGame(const uint32_t* hdFrame, int hdW, int hdH,
                        const uint32_t* hdHud, const uint8_t* hudRows,
                        const uint32_t* nativeFrame, int natW, int natH,
                        const SwitchGlOptions& opt) {
	if (!m_impl) return;
	const GLenum filt = opt.bilinear ? GL_LINEAR : GL_NEAREST;
	auto& gl = m_impl->gl;

	// Base 4:3 centered rect inside m_w x m_h
	float bh = (float)m_h;
	float bw = bh * (4.0f / 3.0f);
	if (bw > (float)m_w) { bw = (float)m_w; bh = bw * (3.0f / 4.0f); }
	float bx0 = ((float)m_w - bw) * 0.5f;
	float by0 = ((float)m_h - bh) * 0.5f;
	float bx1 = bx0 + bw;
	float by1 = by0 + bh;

	const bool onGpu = Sf2hdFrameOnGpu() && Sf2hdGpuIsReady() && Sf2hdGpuGetRt0() != 0;
	if ((onGpu || (hdFrame && hdW > 0 && hdH > 0))) {
		// v1.0.6 3D Earth Globe + Honeycomb Character Select (replaces flat 2D map when active!)
		const Sf2hdGlobo* globo = Sf2hdGloboGet();
		if (globo && globo->on && Sf2hdGloboIsReady()) {
			GLuint uiTex = 0;
			float uiU = 1.0f, uiV = 1.0f;
			if (onGpu && Sf2hdGpuGetRt0() != 0) {
				uiTex = Sf2hdGpuGetRt0();
				uiU = 1536.0f / 2048.0f;
				uiV = 896.0f / 1024.0f;
			} else if (hdFrame && hdW > 0 && hdH > 0) {
				gl.ActiveTexture(GL_TEXTURE0);
				gl.BindTexture(GL_TEXTURE_2D, m_impl->hdTex);
				if (m_impl->hdTexW != hdW || m_impl->hdTexH != hdH) {
					gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, hdW, hdH, 0, GL_BGRA, GL_UNSIGNED_BYTE, hdFrame);
					m_impl->hdTexW = hdW;
					m_impl->hdTexH = hdH;
				} else {
					gl.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, hdW, hdH, GL_BGRA, GL_UNSIGNED_BYTE, hdFrame);
				}
				uiTex = m_impl->hdTex;
			}
			const bool wideGlb = (globo->wide != 0) || opt.wideFillMenus;
			const int gx = wideGlb ? 0 : (int)bx0;
			const int gy = wideGlb ? 0 : (int)by0;
			const int gw = wideGlb ? m_w : (int)bw;
			const int gh = wideGlb ? m_h : (int)bh;
			if (Sf2hdGloboDraw(*globo, gx, gy, gw, gh, uiTex, uiU, uiV)) {
				gl.Viewport(0, 0, m_w, m_h);
				Sf2hdReportPresented(1);
				return;
			}
		}

		const GLuint litTex = Sf2hdLitPresent(hdFrame, hdW > 0 ? hdW : 1536, hdH > 0 ? hdH : 896, opt.paused);
		if (litTex) {
			// Restore default framebuffer viewport after lighting FBO passes
			gl.Viewport(0, 0, m_w, m_h);
		}
		float maxU = 1.0f, maxV = 1.0f;
		gl.ActiveTexture(GL_TEXTURE0);
		GLuint gpuPresentTex = litTex ? litTex : (onGpu ? Sf2hdGpuGetRt0() : 0);
		if (gpuPresentTex) {
			gl.BindTexture(GL_TEXTURE_2D, gpuPresentTex);
			gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt);
			gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filt);
			int pw = 1536, ph = 896;
			if (litTex) Sf2hdLitOutputSize(&pw, &ph);
			maxU = (float)pw / 2048.0f;
			maxV = (float)ph / 1024.0f;
		} else {
			gl.BindTexture(GL_TEXTURE_2D, m_impl->hdTex);
			gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt);
			gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filt);
			if (m_impl->hdTexW != hdW || m_impl->hdTexH != hdH) {
				gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, hdW, hdH, 0, GL_BGRA, GL_UNSIGNED_BYTE, hdFrame);
				m_impl->hdTexW = hdW;
				m_impl->hdTexH = hdH;
			} else {
				gl.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, hdW, hdH, GL_BGRA, GL_UNSIGNED_BYTE, hdFrame);
			}
		}
		Sf2hdReportPresented(1);

		float x0 = bx0, y0 = by0, x1 = bx1, y1 = by1;
		int vL = (int)std::lround(bx0), vT = (int)std::lround(by0);
		int vR = (int)std::lround(bx1), vB = (int)std::lround(by1);
		const bool clip = Sf2hdWideView() != 0;
		if (!clip && opt.wideFillMenus) {
			x0 = 0.0f; y0 = 0.0f; x1 = (float)m_w; y1 = (float)m_h;
			vL = 0; vT = 0; vR = m_w; vB = m_h;
		}
		if (clip) {
			float vw = (float)m_w, vh = vw * (9.0f / 16.0f);
			if (vh > (float)m_h) { vh = (float)m_h; vw = vh * (16.0f / 9.0f); }
			float vx = ((float)m_w - vw) * 0.5f;
			float vy = ((float)m_h - vh) * 0.5f;

			float zoom = 0.0f, anchor = 0.5f, t = 1.0f;
			Sf2hdZoomGeometry(&zoom, &anchor, &t);
			if (zoom == 0.0f) zoom = std::max(vw / bw, vh / bh);
			anchor = Sf2hdPresentAnchor(std::max(0.0f, 224.0f - 224.0f * vh / (bh * zoom)));

			float tw = bw * zoom, th = bh * zoom;
			float tx = vx + (vw - tw) * 0.5f;
			float ty = vy - (th - vh) * anchor;

			x0 = bx0 + (tx - bx0) * t;
			y0 = by0 + (ty - by0) * t;
			x1 = bx1 + ((tx + tw) - bx1) * t;
			y1 = by1 + ((ty + th) - by1) * t;

			int cl = std::max(0, (int)std::lround(bx0 + (vx - bx0) * t));
			int ct = std::max(0, (int)std::lround(by0 + (vy - by0) * t));
			int cr = std::min(m_w, (int)std::lround(bx1 + (vx + vw - bx1) * t));
			int cb = std::min(m_h, (int)std::lround(by1 + (vy + vh - by1) * t));
			vL = cl; vT = ct; vR = cr; vB = cb;
			gl.Enable(GL_SCISSOR_TEST);
			gl.Scissor(cl, m_h - cb, std::max(0, cr - cl), std::max(0, cb - ct));
		}

		// v1.0.7 Title Screen 16:9 matched blue backdrop fill (sf2hd_ancha.h)
		if (const unsigned tf = Sf2hdTituloFondo()) {
			gl.ClearColor(((tf >> 16) & 0xFF) / 255.0f, ((tf >> 8) & 0xFF) / 255.0f, (tf & 0xFF) / 255.0f, 1.0f);
			gl.Clear(GL_COLOR_BUFFER_BIT);
		}

		gl.Disable(GL_BLEND);
		m_impl->drawQuadPx(x0, y0, x1, y1, m_w, m_h, maxU, maxV, 1);
		// v1.0.7 3D Stage foreground elements (q.front == true: Zangief fence/winch, Ken chain) over fighters, under HUD
		if (Sf2hdStage3dHasFront() && Sf2hdStage3dFrontTex() != 0) {
			int fw = 1536, fh = 896;
			Sf2hdStage3dRenderSize(&fw, &fh);
			gl.ActiveTexture(GL_TEXTURE0);
			gl.BindTexture(GL_TEXTURE_2D, Sf2hdStage3dFrontTex());
			gl.Enable(GL_BLEND);
			gl.BlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			m_impl->drawQuadPx(x0, y0, x1, y1, m_w, m_h, (float)fw / 1536.0f, (float)fh / 896.0f, 0);
			gl.Disable(GL_BLEND);
		}
		gl.Disable(GL_SCISSOR_TEST);
		if (gpuPresentTex) {
			// Restore NEAREST so GPU compositor/lighting sampling stays point-exact
			gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		}

		// Premultiplied HUD overlay in wide mode
		if (hdHud) {
			float hudU = 1.0f, hudV = 1.0f;
			if (onGpu && Sf2hdGpuGetRt1() != 0) {
				gl.BindTexture(GL_TEXTURE_2D, Sf2hdGpuGetRt1());
				gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt);
				gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filt);
				hudU = 1536.0f / 2048.0f;
				hudV = 896.0f / 1024.0f;
			} else {
				const size_t pixels = 1536u * 896u;
				bool needUp = m_impl->hudCache.size() != pixels;
				if (!needUp) {
					if (!hudRows) {
						needUp = memcmp(m_impl->hudCache.data(), hdHud, pixels * 4) != 0;
					} else {
						for (int y = 0; y < 896 && !needUp; ++y) {
							if (hudRows[y] || m_impl->hudRowsCache[y]) {
								needUp = memcmp(m_impl->hudCache.data() + (size_t)y * 1536, hdHud + (size_t)y * 1536, 1536 * 4) != 0;
							}
						}
					}
				}
				gl.BindTexture(GL_TEXTURE_2D, m_impl->hudTex);
				if (needUp) {
					gl.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 1536, 896, GL_BGRA, GL_UNSIGNED_BYTE, hdHud);
					m_impl->hudCache.assign(hdHud, hdHud + pixels);
				}
				if (hudRows) memcpy(m_impl->hudRowsCache, hudRows, 896);
				else memset(m_impl->hudRowsCache, 1, 896);
			}

			gl.Enable(GL_BLEND);
			gl.BlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
			m_impl->drawQuadPx(bx0, by0, bx1, by1, m_w, m_h, hudU, hudV, 0);
			gl.Disable(GL_BLEND);
			if (onGpu && Sf2hdGpuGetRt1() != 0) {
				gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
				gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			}
		}

		// v1.0.7 HD Scoreboard + Fighter Portraits + Plated Combo Counter + ROUND/FIGHT banners
		Sf2hdHudV107Draw(bx0, by0, bx1, by1, vL, vT, vR, vB, m_w, m_h);

		// v1.0.7 Fullscreen 16:9/4:3 Cinematics: VS "Miradas", Defeat Quote, 48-Bulb Continue & Game Over
		Sf2hdCineV107Draw(m_w, m_h);
	} else if (nativeFrame && natW > 0 && natH > 0) {
		Sf2hdReportPresented(0);
		gl.ActiveTexture(GL_TEXTURE0);
		gl.BindTexture(GL_TEXTURE_2D, m_impl->natTex);
		gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt);
		gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filt);
		if (m_impl->natTexW != natW || m_impl->natTexH != natH) {
			gl.TexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, natW, natH, 0, GL_BGRA, GL_UNSIGNED_BYTE, nativeFrame);
			m_impl->natTexW = natW;
			m_impl->natTexH = natH;
		} else {
			gl.TexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, natW, natH, GL_BGRA, GL_UNSIGNED_BYTE, nativeFrame);
		}
		gl.Disable(GL_BLEND);
		if (opt.wideFillMenus) {
			m_impl->drawQuadPx(0.0f, 0.0f, (float)m_w, (float)m_h, m_w, m_h, 1.0f, 1.0f, 1);
		} else {
			m_impl->drawQuadPx(bx0, by0, bx1, by1, m_w, m_h, 1.0f, 1.0f, 1);
		}
	}
}

void SwitchGL::imguiNewFrame() {
	if (!m_impl || !m_impl->imguiReady) return;
	ImGuiIO& io = ImGui::GetIO();
	io.DisplaySize = ImVec2((float)m_w, (float)m_h);
	io.DeltaTime = 1.0f / 60.0f;
	ImGui_ImplOpenGL3_NewFrame();
	ImGui::NewFrame();
}

void SwitchGL::imguiRender() {
	if (!m_impl || !m_impl->imguiReady) return;
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void SwitchGL::endFrame(bool vsync) {
	if (!m_impl) return;
#ifdef __SWITCH__
	if (vsync != m_impl->lastVsync) {
		eglSwapInterval(m_impl->dpy, vsync ? 1 : 0);
		m_impl->lastVsync = vsync;
	}
	eglSwapBuffers(m_impl->dpy, m_impl->surf);
#else
	(void)vsync;
#endif
}

uint32_t SwitchGL::uiBgTex() const   { return m_impl ? (uint32_t)m_impl->uiBgTex : 0u; }
int      SwitchGL::uiBgW() const     { return m_impl ? m_impl->uiBgW : 0; }
int      SwitchGL::uiBgH() const     { return m_impl ? m_impl->uiBgH : 0; }
uint32_t SwitchGL::uiLogoTex() const { return m_impl ? (uint32_t)m_impl->uiLogoTex : 0u; }
int      SwitchGL::uiLogoW() const   { return m_impl ? m_impl->uiLogoW : 0; }
int      SwitchGL::uiLogoH() const   { return m_impl ? m_impl->uiLogoH : 0; }
void*    SwitchGL::titleFont() const { return m_impl ? (void*)m_impl->fontTitle : nullptr; }
void*    SwitchGL::smallFont() const { return m_impl ? (void*)m_impl->fontSmall : nullptr; }
