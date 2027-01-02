// SF2HD for macOS: window, OpenGL context, controllers and keyboard on SDL2.
// It implements the small part of libnx and EGL that the Switch port by Breno calls.
#include "switch.h"
#include <EGL/egl.h>

#include <SDL.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

extern unsigned char CpsInp000[8], CpsInp001[8], CpsInp018[8], CpsInp177[8];
int Sf2hdMain(int argc, char** argv); // main() of main_nx.cpp, renamed by build.py

namespace {
constexpr double kGameHz = 59.637405; // CPS-1 refresh rate
constexpr int kMaxPads = 2;

SDL_Window* g_win = nullptr;
SDL_GLContext g_ctx = nullptr;
SDL_GameController* g_pad[kMaxPads] = {};
bool g_quit = false;
bool g_escPulse = false;
uint64_t g_nextFrame = 0;

void openPads() {
	for (int i = 0; i < SDL_NumJoysticks(); ++i) {
		if (!SDL_IsGameController(i)) continue;
		const SDL_JoystickID id = SDL_JoystickGetDeviceInstanceID(i);
		bool known = false;
		for (auto* p : g_pad)
			if (p && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(p)) == id) known = true;
		if (known) continue;
		for (auto*& p : g_pad)
			if (!p) {
				p = SDL_GameControllerOpen(i);
				if (p) printf("[mac] controller: %s\n", SDL_GameControllerName(p));
				break;
			}
	}
}

void closePad(SDL_JoystickID id) {
	for (auto*& p : g_pad)
		if (p && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(p)) == id) {
			SDL_GameControllerClose(p);
			p = nullptr;
		}
}

// ------------------------------------------------------------------ 16:9 canvas
// The game draws on a 16:9 canvas in place of the window. Each frame the canvas is scaled to the
// window and centred, with black bars where the screen has another shape.
constexpr int kMaxW = 1920, kMaxH = 1080; // largest size the upstream layout is made for
constexpr const char* kFullscreenFile = "sf2hd_mac_fullscreen"; // exists when the last session was full screen

struct CanvasGl {
	void (*BindFramebuffer)(unsigned, unsigned);
	void (*GenFramebuffers)(int, unsigned*);
	void (*GenTextures)(int, unsigned*);
	void (*BindTexture)(unsigned, unsigned);
	void (*GetIntegerv)(unsigned, int*);
	void (*TexImage2D)(unsigned, int, int, int, int, int, unsigned, unsigned, const void*);
	void (*TexParameteri)(unsigned, unsigned, int);
	void (*FramebufferTexture2D)(unsigned, unsigned, unsigned, unsigned, int);
	unsigned (*CheckFramebufferStatus)(unsigned);
	void (*BlitFramebuffer)(int, int, int, int, int, int, int, int, unsigned, unsigned);
	void (*Disable)(unsigned);
	void (*Enable)(unsigned);
	unsigned char (*IsEnabled)(unsigned);
	void (*ClearColor)(float, float, float, float);
	void (*Clear)(unsigned);
} g_gl;
unsigned g_canvasFbo = 0, g_canvasTex = 0;
int g_canvasW = 0, g_canvasH = 0;

// Largest 16:9 rectangle centred in w x h.
SDL_Rect fit169(int w, int h) {
	SDL_Rect r{ 0, 0, w, h };
	if ((int64_t)w * 9 > (int64_t)h * 16) r.w = (int)((int64_t)h * 16 / 9);
	else r.h = (int)((int64_t)w * 9 / 16);
	r.x = (w - r.w) / 2;
	r.y = (h - r.h) / 2;
	return r;
}

bool canvasResize(int w, int h) {
	if (w == g_canvasW && h == g_canvasH) return true;
	int oldTex = 0;
	g_gl.GetIntegerv(0x8069 /* TEXTURE_BINDING_2D */, &oldTex);
	g_gl.BindTexture(0x0DE1, g_canvasTex);
	g_gl.TexImage2D(0x0DE1, 0, 0x8058 /* RGBA8 */, w, h, 0, 0x1908, 0x1401, nullptr);
	g_gl.TexParameteri(0x0DE1, 0x2801, 0x2601); // linear
	g_gl.TexParameteri(0x0DE1, 0x2800, 0x2601);
	g_gl.BindTexture(0x0DE1, (unsigned)oldTex);
	g_canvasW = w;
	g_canvasH = h;
	return true;
}

bool canvasCreate() {
#define LOAD(n) if (!(*(void**)&g_gl.n = SDL_GL_GetProcAddress("gl" #n))) return false
	LOAD(BindFramebuffer); LOAD(GenFramebuffers); LOAD(GenTextures); LOAD(BindTexture); LOAD(GetIntegerv);
	LOAD(TexImage2D); LOAD(TexParameteri); LOAD(FramebufferTexture2D); LOAD(CheckFramebufferStatus);
	LOAD(BlitFramebuffer); LOAD(Disable); LOAD(Enable); LOAD(IsEnabled); LOAD(ClearColor); LOAD(Clear);
#undef LOAD
	unsigned fbo = 0;
	g_gl.GenTextures(1, &g_canvasTex);
	canvasResize(1280, 720);
	g_gl.GenFramebuffers(1, &fbo);
	g_gl.BindFramebuffer(0x8D40, fbo);
	g_gl.FramebufferTexture2D(0x8D40, 0x8CE0, 0x0DE1, g_canvasTex, 0);
	if (g_gl.CheckFramebufferStatus(0x8D40) != 0x8CD5) { g_gl.BindFramebuffer(0x8D40, 0); return false; }
	g_canvasFbo = fbo;
	return true;
}

// Handed to the game in place of glBindFramebuffer: "the window" means the canvas.
void canvasBind(unsigned target, unsigned fbo) { g_gl.BindFramebuffer(target, fbo ? fbo : g_canvasFbo); }

void canvasPresent() {
	if (!g_canvasFbo) return;
	int w = 0, h = 0;
	SDL_GL_GetDrawableSize(g_win, &w, &h);
	const SDL_Rect r = fit169(w, h);
	const bool scissor = g_gl.IsEnabled(0x0C11) != 0;
	g_gl.Disable(0x0C11);
	g_gl.BindFramebuffer(0x8CA9, 0);
	g_gl.ClearColor(0, 0, 0, 1);
	g_gl.Clear(0x4000);
	g_gl.BindFramebuffer(0x8CA8, g_canvasFbo);
	g_gl.BlitFramebuffer(0, 0, g_canvasW, g_canvasH, r.x, r.y, r.x + r.w, r.y + r.h, 0x4000,
	                     r.w == g_canvasW && r.h == g_canvasH ? 0x2600 : 0x2601);
	if (scissor) g_gl.Enable(0x0C11);
}

// ------------------------------------------------------------------ full screen
bool isFullscreen() { return g_win && (SDL_GetWindowFlags(g_win) & SDL_WINDOW_FULLSCREEN) != 0; }

void setFullscreen(bool on) {
	if (SDL_SetWindowFullscreen(g_win, on ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0) != 0) {
		printf("[mac] full screen: %s\n", SDL_GetError());
		return;
	}
	if (!on) remove(kFullscreenFile);
	else if (FILE* f = fopen(kFullscreenFile, "w")) fclose(f);
}

// In full screen the pointer hides after two seconds without moving, so menus can still be clicked.
void updateCursor() {
	static int lx = -1, ly = -1;
	static uint32_t moved = 0;
	int x = 0, y = 0;
	const uint32_t b = SDL_GetMouseState(&x, &y), now = SDL_GetTicks();
	if (x != lx || y != ly || b) { lx = x; ly = y; moved = now; }
	const int want = isFullscreen() && now - moved > 2000 ? SDL_DISABLE : SDL_ENABLE;
	if (SDL_ShowCursor(SDL_QUERY) != want) SDL_ShowCursor(want);
}

void pumpEvents() {
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		switch (e.type) {
		case SDL_QUIT: g_quit = true; break;
		case SDL_CONTROLLERDEVICEADDED: openPads(); break;
		case SDL_CONTROLLERDEVICEREMOVED: closePad(e.cdevice.which); break;
		case SDL_KEYDOWN:
			if (e.key.repeat) break;
			if (e.key.keysym.sym == SDLK_ESCAPE) g_escPulse = true;
			if (e.key.keysym.sym == SDLK_F11 ||
			    (e.key.keysym.sym == SDLK_f && (e.key.keysym.mod & KMOD_GUI)) ||
			    (e.key.keysym.sym == SDLK_RETURN && (e.key.keysym.mod & KMOD_ALT)))
				setFullscreen(!isFullscreen());
			break;
		}
	}
}

#ifdef SF2_TEST
// Automated test build: SF2_TEST_SCRIPT holds "first-last:Key" and "shot:frame" items.
struct TestItem { int a, b; SDL_Scancode k; int x, y; };
TestItem g_items[256]; int g_nItems = 0, g_frame = 0;
void testLoad() {
	const char* s = getenv("SF2_TEST_SCRIPT");
	char buf[8192]; snprintf(buf, sizeof buf, "%s", s ? s : "");
	for (char* t = strtok(buf, " "); t; t = strtok(nullptr, " ")) {
		TestItem& i = g_items[g_nItems]; char name[32] = {};
		if (sscanf(t, "shot:%d", &i.a) == 1) { i.b = -1; ++g_nItems; }
		else if (sscanf(t, "click:%d:%d:%d", &i.a, &i.x, &i.y) == 3) { i.b = -2; ++g_nItems; }
		else if (sscanf(t, "%d-%d:%31s", &i.a, &i.b, name) == 3) { i.k = SDL_GetScancodeFromName(name); ++g_nItems; }
	}
}
int testW() { const char* s = getenv("SF2_TEST_W"); return s ? atoi(s) : 1280; }
int testH() { const char* s = getenv("SF2_TEST_H"); return s ? atoi(s) : 720; }
bool testKey(SDL_Scancode c) { for (int i = 0; i < g_nItems; ++i) if (g_items[i].b >= 0 && g_items[i].k == c && g_frame >= g_items[i].a && g_frame <= g_items[i].b) return true; return false; }
void testFrame() {
	++g_frame;
	for (int i = 0; i < g_nItems; ++i) if (g_items[i].b == -1 && g_items[i].a == g_frame) {
		int w, h; SDL_GL_GetDrawableSize(g_win, &w, &h);
		g_gl.BindFramebuffer(0x8CA8, 0);
		auto rd = (void (*)(int, int, int, int, unsigned, unsigned, void*))SDL_GL_GetProcAddress("glReadPixels");
		std::string px((size_t)w * h * 4, 0); rd(0, 0, w, h, 0x1908, 0x1401, &px[0]);
		char n[64]; snprintf(n, sizeof n, "shot-%05d.ppm", g_frame);
		if (FILE* f = fopen(n, "wb")) { fprintf(f, "P6 %d %d 255\n", w, h); for (int y = h - 1; y >= 0; --y) for (int x = 0; x < w; ++x) fwrite(&px[((size_t)y * w + x) * 4], 1, 3, f); fclose(f); }
		auto er = (unsigned (*)())SDL_GL_GetProcAddress("glGetError"); unsigned e = er();
		printf("[test] frame %d saved, glGetError=0x%x\n", g_frame, e); fflush(stdout);
		bool more = false; for (int j = 0; j < g_nItems; ++j) more |= g_items[j].b == -1 && g_items[j].a > g_frame;
		if (!more) g_quit = true;
	}
}
bool testClick(HidTouchState* t) { for (int i = 0; i < g_nItems; ++i) if (g_items[i].b == -2 && g_frame >= g_items[i].a && g_frame < g_items[i].a + 4) { t->x = g_items[i].x; t->y = g_items[i].y; return true; } return false; }
bool key(SDL_Scancode c) { return testKey(c) || SDL_GetKeyboardState(nullptr)[c] != 0; }
#else
void testLoad() {}
int testW() { return 1280; }
int testH() { return 720; }
void testFrame() {}
bool testClick(HidTouchState*) { return false; }
bool key(SDL_Scancode c) { return SDL_GetKeyboardState(nullptr)[c] != 0; }
#endif
bool keyCombo() { return (SDL_GetModState() & (KMOD_GUI | KMOD_ALT | KMOD_CTRL)) != 0; }

u64 controllerBits(SDL_GameController* c, HidAnalogStickState* stick) {
	// By position: the bottom button is B and the right one is A, as on a Switch controller.
	static const struct { SDL_GameControllerButton from; u64 to; } map[] = {
		{ SDL_CONTROLLER_BUTTON_A, HidNpadButton_B }, { SDL_CONTROLLER_BUTTON_B, HidNpadButton_A },
		{ SDL_CONTROLLER_BUTTON_X, HidNpadButton_Y }, { SDL_CONTROLLER_BUTTON_Y, HidNpadButton_X },
		{ SDL_CONTROLLER_BUTTON_LEFTSHOULDER, HidNpadButton_L }, { SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, HidNpadButton_R },
		{ SDL_CONTROLLER_BUTTON_LEFTSTICK, HidNpadButton_StickL }, { SDL_CONTROLLER_BUTTON_RIGHTSTICK, HidNpadButton_StickR },
		{ SDL_CONTROLLER_BUTTON_START, HidNpadButton_Plus }, { SDL_CONTROLLER_BUTTON_BACK, HidNpadButton_Minus },
		{ SDL_CONTROLLER_BUTTON_DPAD_LEFT, HidNpadButton_Left }, { SDL_CONTROLLER_BUTTON_DPAD_RIGHT, HidNpadButton_Right },
		{ SDL_CONTROLLER_BUTTON_DPAD_UP, HidNpadButton_Up }, { SDL_CONTROLLER_BUTTON_DPAD_DOWN, HidNpadButton_Down },
	};
	u64 b = 0;
	for (const auto& m : map)
		if (SDL_GameControllerGetButton(c, m.from)) b |= m.to;
	if (SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 12000) b |= HidNpadButton_ZL;
	if (SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 12000) b |= HidNpadButton_ZR;
	stick->x = SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_LEFTX);
	stick->y = -(s32)SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_LEFTY);
	if (stick->x < -16000) b |= HidNpadButton_StickLLeft;
	if (stick->x > 16000) b |= HidNpadButton_StickLRight;
	if (stick->y > 16000) b |= HidNpadButton_StickLUp;
	if (stick->y < -16000) b |= HidNpadButton_StickLDown;
	return b;
}
} // namespace

// ------------------------------------------------------------------ controllers and keyboard
void padConfigureInput(u32, u32) { openPads(); }
void padInitializeDefault(PadState* p) { *p = {}; p->player = 0; }
void padInitialize(PadState* p, HidNpadIdType id) { *p = {}; p->player = (int)id; }

void padUpdate(PadState* p) {
	p->old = p->cur;
	p->cur = 0;
	p->stick = {};
	SDL_GameController* c = g_pad[p->player];
	p->connected = c != nullptr || p->player == 0;
	if (c) p->cur = controllerBits(c, &p->stick);
	if (p->player != 0 || keyCombo()) return;

	// Keys that also drive the menus. Attack keys are handled in PlatformKeyboardToCps.
	static const struct { SDL_Scancode k; u64 to; } keys[] = {
		{ SDL_SCANCODE_LEFT, HidNpadButton_Left }, { SDL_SCANCODE_RIGHT, HidNpadButton_Right },
		{ SDL_SCANCODE_UP, HidNpadButton_Up }, { SDL_SCANCODE_DOWN, HidNpadButton_Down },
		{ SDL_SCANCODE_RETURN, HidNpadButton_A }, { SDL_SCANCODE_BACKSPACE, HidNpadButton_B },
	};
	for (const auto& k : keys)
		if (key(k.k)) p->cur |= k.to;
	// ESC opens and closes the pause menu (the Switch shortcut is L3 + R3).
	if (g_escPulse) {
		g_escPulse = false;
		p->cur |= HidNpadButton_StickL | HidNpadButton_StickR;
		p->old &= ~(u64)(HidNpadButton_StickL | HidNpadButton_StickR);
	}
}

// Attack, start and coin keys, independent of the controller layout. Same keys as the PC version.
void PlatformKeyboardToCps(bool menuOpen) {
	if (menuOpen || keyCombo()) return;
	static const struct { SDL_Scancode k; unsigned char* to; } keys[] = {
		{ SDL_SCANCODE_Q, &CpsInp001[4] }, { SDL_SCANCODE_W, &CpsInp001[5] }, { SDL_SCANCODE_E, &CpsInp001[6] },
		{ SDL_SCANCODE_A, &CpsInp177[0] }, { SDL_SCANCODE_S, &CpsInp177[1] }, { SDL_SCANCODE_D, &CpsInp177[2] },
		{ SDL_SCANCODE_1, &CpsInp018[4] }, { SDL_SCANCODE_5, &CpsInp018[0] },
		{ SDL_SCANCODE_KP_6, &CpsInp000[0] }, { SDL_SCANCODE_KP_4, &CpsInp000[1] },
		{ SDL_SCANCODE_KP_5, &CpsInp000[2] }, { SDL_SCANCODE_KP_8, &CpsInp000[3] },
		{ SDL_SCANCODE_U, &CpsInp000[4] }, { SDL_SCANCODE_I, &CpsInp000[5] }, { SDL_SCANCODE_O, &CpsInp000[6] },
		{ SDL_SCANCODE_J, &CpsInp177[4] }, { SDL_SCANCODE_K, &CpsInp177[5] }, { SDL_SCANCODE_L, &CpsInp177[6] },
		{ SDL_SCANCODE_2, &CpsInp018[5] }, { SDL_SCANCODE_6, &CpsInp018[1] },
	};
	for (const auto& k : keys)
		if (key(k.k)) *k.to = 1;
}

// ------------------------------------------------------------------ mouse as touch screen
void hidInitializeTouchScreen() {}
size_t hidGetTouchScreenStates(HidTouchScreenState* st, size_t) {
	int x = 0, y = 0, w = 1, h = 1;
	*st = {};
	SDL_GetWindowSize(g_win, &w, &h);
	const SDL_Rect r = fit169(w, h);
	const SDL_Point m{ (SDL_GetMouseState(&x, &y), x), y };
	if ((SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON_LMASK) && SDL_PointInRect(&m, &r)) {
		st->count = 1;
		st->touches[0].x = (u32)((x - r.x) * 1280 / r.w); // the Switch reports touches in 1280x720
		st->touches[0].y = (u32)((y - r.y) * 720 / r.h);
	}
	else if (testClick(&st->touches[0])) st->count = 1;
	return 1;
}

// ------------------------------------------------------------------ application loop
bool appletMainLoop() { pumpEvents(); updateCursor(); return !g_quit; }
bool PlatformIsFullscreen() { return isFullscreen(); }
void PlatformSetFullscreen(bool on) { setFullscreen(on); }
void PlatformDrawableSize(int* w, int* h) {
	// A window gets a canvas of its own size, so text keeps its size. Full screen always gets 1080p.
	int ww = kMaxW, wh = kMaxH;
	if (!isFullscreen()) SDL_GetWindowSize(g_win, &ww, &wh);
	const SDL_Rect r = fit169(ww, wh);
	*w = r.w < 640 ? 640 : r.w > kMaxW ? kMaxW : r.w;
	*h = *w * 9 / 16;
	canvasResize(*w, *h);
}

// ------------------------------------------------------------------ EGL on an SDL window
extern "C" {
struct NWindow { int unused; };
static NWindow g_nwin;
NWindow* nwindowGetDefault(void) { return &g_nwin; }
uint32_t nwindowSetDimensions(NWindow*, uint32_t, uint32_t) { return 0; } // the user sizes the window

EGLDisplay eglGetDisplay(void*) { return (EGLDisplay)1; }
EGLBoolean eglInitialize(EGLDisplay, EGLint*, EGLint*) { return 1; }
EGLBoolean eglBindAPI(EGLenum) { return 1; }
EGLBoolean eglChooseConfig(EGLDisplay, const EGLint*, EGLConfig* c, EGLint, EGLint* n) { *c = (EGLConfig)1; *n = 1; return 1; }

EGLSurface eglCreateWindowSurface(EGLDisplay, EGLConfig, EGLNativeWindowType, const EGLint*) {
	// macOS stops at OpenGL 4.1 and only offers core contexts above 2.1.
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
	g_win = SDL_CreateWindow("Street Fighter II' CE HD", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, testW(), testH(),
	                         SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
	if (!g_win) { printf("[mac] window: %s\n", SDL_GetError()); return nullptr; }
	SDL_SetWindowMinimumSize(g_win, 640, 360);
	if (access(kFullscreenFile, F_OK) == 0) setFullscreen(true);
	return (EGLSurface)g_win;
}
EGLContext eglCreateContext(EGLDisplay, EGLConfig, EGLContext, const EGLint*) {
	if (!g_ctx) g_ctx = SDL_GL_CreateContext(g_win);
	if (!g_ctx) printf("[mac] OpenGL context: %s\n", SDL_GetError());
	return (EGLContext)g_ctx;
}
EGLBoolean eglMakeCurrent(EGLDisplay, EGLSurface, EGLSurface, EGLContext c) {
	if (SDL_GL_MakeCurrent(g_win, (SDL_GLContext)c) != 0) return 0;
	if (c && !g_canvasFbo && !canvasCreate()) { printf("[mac] could not create the canvas\n"); return 0; }
	return 1;
}
EGLBoolean eglSwapInterval(EGLDisplay, EGLint i) { return SDL_GL_SetSwapInterval(i) == 0; }

EGLBoolean eglSwapBuffers(EGLDisplay, EGLSurface) {
	canvasPresent();
	testFrame();
	SDL_GL_SwapWindow(g_win);
	canvasBind(0x8D40, 0);
	// stdout goes to the log file, so tell the Terminal what is happening.
	static int shown = 0;
	if (shown < 3 && ++shown == 3) {
		SDL_ShowWindow(g_win);
		SDL_RaiseWindow(g_win);
		fprintf(stderr, "SF2HD is running: look for its window (Cmd+Tab). Log: sf2hd_mac.log in the data folder.\n");
		printf("[mac] launcher on screen\n");
	}
	// The Switch relies on a 60 Hz display for its speed. Macs may run at 120 Hz, so keep time here.
	static const bool unlimited = getenv("SF2HD_MAC_UNLIMITED") != nullptr;
	if (unlimited) return 1;
	const uint64_t freq = SDL_GetPerformanceFrequency();
	const uint64_t step = (uint64_t)((double)freq / kGameHz);
	uint64_t now = SDL_GetPerformanceCounter();
	if (g_nextFrame == 0 || now > g_nextFrame + step * 4) g_nextFrame = now; // first frame, or after a long pause
	g_nextFrame += step;
	while (now < g_nextFrame) {
		const double ms = (double)(g_nextFrame - now) * 1000.0 / (double)freq;
		if (ms > 1.5) SDL_Delay((Uint32)(ms - 1.0));
		now = SDL_GetPerformanceCounter();
	}
	return 1;
}
EGLBoolean eglDestroyContext(EGLDisplay, EGLContext) { SDL_GL_DeleteContext(g_ctx); g_ctx = nullptr; return 1; }
EGLBoolean eglDestroySurface(EGLDisplay, EGLSurface) { SDL_DestroyWindow(g_win); g_win = nullptr; return 1; }
EGLBoolean eglTerminate(EGLDisplay) { return 1; }

EGLProc eglGetProcAddress(const char* name) {
	// Not in OpenGL 4.1. Upstream falls back to ordinary buffer uploads when it is missing.
	if (!strcmp(name, "glBufferStorage")) return nullptr;
	if (!strcmp(name, "glBindFramebuffer")) return (EGLProc)canvasBind;
	return (EGLProc)SDL_GL_GetProcAddress(name);
}
} // extern "C"

// ------------------------------------------------------------------ start
static bool exists(const std::string& p) { struct stat s; return stat(p.c_str(), &s) == 0; }

int main(int argc, char** argv) {
	// The game reads and writes relative to its data folder: the one that holds sf2hd/ and roms/.
	// As an app: the folder that holds SF2HD.app, else ~/Downloads/SF2HD.
	const auto isData = [](const std::string& d) { return exists(d + "/sf2hd") && exists(d + "/roms/sf2ce.zip"); };
	std::string dir = argc > 1 ? argv[1] : ".";
	if (argc <= 1 && !isData(dir)) {
		if (char* base = SDL_GetBasePath()) { dir = std::string(base) + "../../.."; SDL_free(base); }
		if (const char* home = getenv("HOME"); home && !isData(dir)) dir = std::string(home) + "/Downloads/SF2HD";
	}
	if (!isData(dir) || chdir(dir.c_str()) != 0) {
		fprintf(stderr, "Usage: %s <folder that contains sf2hd/ and roms/sf2ce.zip>\n", argv[0]);
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SF2HD", "Game data not found. Keep SF2HD.app inside the SF2HD folder, and put that folder in Downloads.", nullptr);
		return 2;
	}
	SDL_SetHint(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, "0");
	SDL_SetHint(SDL_HINT_VIDEO_MAC_FULLSCREEN_SPACES, "1");
	fprintf(stderr, "Starting SF2HD...\n");
	SDL_SetMainReady();
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER | SDL_INIT_AUDIO) != 0) {
		fprintf(stderr, "SDL: %s\n", SDL_GetError());
		return 1;
	}
	testLoad();
	const int rc = Sf2hdMain(argc, argv);
	SDL_Quit();
	return rc;
}
