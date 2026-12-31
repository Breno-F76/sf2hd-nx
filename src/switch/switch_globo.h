#pragma once
#include <cstdint>

struct Sf2hdGlobo;

// Initialize OpenGL 4.5 shaders & VAO/VBO/FBO for 3D Earth Globe + v1.0.6 Honeycomb Character Select
bool Sf2hdGloboInit();

// Release all Globe + Honeycomb GL resources & join background loader threads cleanly (NEVER detach!)
void Sf2hdGloboShutdown();

// Per-frame background asset loader & staggered GPU upload tick (call once per frame before draw)
void Sf2hdGloboTick();

// Returns true when 3D Globe + Honeycomb Select are ready to render the current frame
bool Sf2hdGloboIsReady();

// Render 3D Earth Globe + Flying Jet + Country Flags + VERSUS Busts + 13-cell Honeycomb + Arcade UI top bar
bool Sf2hdGloboDraw(const Sf2hdGlobo& q, int x0, int y0, int W, int H, uint32_t uiTex, float uw, float uh);

// v1.0.6 Random Fighter (?) cursor logic (sf2hd_azar.h port) — call right before FbneoSwitchFrame(true)
void Sf2hdAzarTick();
