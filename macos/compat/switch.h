// Minimal stand-in for libnx, implemented on SDL2 in sdl_platform.cpp.
// Only the calls that src/switch/ uses are provided.
#pragma once
#include <cstdint>
#include <cstddef>

typedef int32_t s32;
typedef uint32_t u32;
typedef uint64_t u64;
typedef uint32_t Handle;
typedef uint32_t Result;
#ifndef BIT
#define BIT(n) (1u << (n))
#endif

#include "switch/arm/counter.h"
#include "switch/kernel/svc.h"
#include "switch/display/native_window.h"

// ---- Controllers (same bit layout as libnx, so saved bindings keep their meaning)
enum HidNpadButton : u64 {
	HidNpadButton_A = 1ull << 0, HidNpadButton_B = 1ull << 1, HidNpadButton_X = 1ull << 2, HidNpadButton_Y = 1ull << 3,
	HidNpadButton_StickL = 1ull << 4, HidNpadButton_StickR = 1ull << 5,
	HidNpadButton_L = 1ull << 6, HidNpadButton_R = 1ull << 7, HidNpadButton_ZL = 1ull << 8, HidNpadButton_ZR = 1ull << 9,
	HidNpadButton_Plus = 1ull << 10, HidNpadButton_Minus = 1ull << 11,
	HidNpadButton_Left = 1ull << 12, HidNpadButton_Up = 1ull << 13, HidNpadButton_Right = 1ull << 14, HidNpadButton_Down = 1ull << 15,
	HidNpadButton_StickLLeft = 1ull << 16, HidNpadButton_StickLUp = 1ull << 17,
	HidNpadButton_StickLRight = 1ull << 18, HidNpadButton_StickLDown = 1ull << 19,
};
enum { HidNpadStyleSet_NpadStandard = 0 };
enum HidNpadIdType { HidNpadIdType_No1 = 0, HidNpadIdType_No2 = 1 };
struct HidAnalogStickState { s32 x, y; };
struct PadState { int player; u64 cur, old; HidAnalogStickState stick; bool connected; };

void padConfigureInput(u32 maxPlayers, u32 styles);
void padInitializeDefault(PadState* pad);
void padInitialize(PadState* pad, HidNpadIdType id);
void padUpdate(PadState* pad);
static inline u64 padGetButtons(const PadState* p) { return p->cur; }
static inline u64 padGetButtonsDown(const PadState* p) { return p->cur & ~p->old; }
static inline HidAnalogStickState padGetStickPos(const PadState* p, unsigned) { return p->stick; }
static inline bool padIsConnected(const PadState* p) { return p->connected; }

struct HidTouchState { u32 x, y; };
struct HidTouchScreenState { s32 count; HidTouchState touches[16]; };
void hidInitializeTouchScreen();
size_t hidGetTouchScreenStates(HidTouchScreenState* states, size_t count);

// ---- Application life cycle
enum AppletOperationMode { AppletOperationMode_Handheld = 0, AppletOperationMode_Console = 1 };
bool appletMainLoop();
static inline AppletOperationMode appletGetOperationMode() { return AppletOperationMode_Handheld; }
static inline Result socketInitializeDefault() { return 0; }
static inline void socketExit() {}
static inline int nxlinkStdio() { return -1; }
static inline Result romfsInit() { return 0; }
static inline Result romfsExit() { return 0; }

// ---- Extras used by the patched main loop (see build.py)
void PlatformDrawableSize(int* w, int* h); // size of the 16:9 canvas
bool PlatformIsFullscreen();
void PlatformSetFullscreen(bool on);
void PlatformKeyboardToCps(bool menuOpen);
