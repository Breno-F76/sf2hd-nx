#pragma once
// SF2HD v1.0.7 — Native OpenGL 4.5 3D Stages Renderer (stage3d) for Nintendo Switch.
// Complete Bloco 1A + 1B + 1C:
// - Async Core-2 joinable loader (.s3d, .dds DXT1/DXT5/BGRA8, snake path, elephant skeleton, rain MP3s)
// - Base 3D geometry + paths + sway + breakable signs + lightmaps + relief + tone/fog + 0..8 power lights
// - Dynamic 3D elements: Bonus Car (auto), Sprite-anchored (en), Blanka Snake (follow+mojado),
//   Dhalsim Elephants (manada+piel+mancha), Foreground layer over fighters (front)
// - Water/Reflections (AGUA/mirror/pulido/estelas), Ken Sea+Splashes (mar), Honda Pool (piscina),
//   Round 2 Rain + Lightning + Ambient Audio, Sun & Rays (sol/ocaso).
#include <cstdint>

namespace sf2hd { struct stage3d_frame; }

bool Sf2hdStage3dInit();
void Sf2hdStage3dShutdown();
void Sf2hdStage3dSetEnabled(bool enabled);
bool Sf2hdStage3dIsEnabled();

// Call once per frame on main GL thread (manages async Core-2 loading & 1-texture/frame upload)
void Sf2hdStage3dTick();

// Render active 3D stage (and optional mirror reflection + foreground layer) into internal 1536x896 FBOs
bool Sf2hdStage3dDraw(const sf2hd::stage3d_frame& f);

// Main 1536x896 3D background color texture (top-down row order matching switch_sf2hd_gpu rt0)
uint32_t Sf2hdStage3dColorTex();
void Sf2hdStage3dRenderSize(int* outW, int* outH);

// Foreground 1536x896 RGBA8 texture (q.front == true, e.g. Zangief fence/Ken chain), drawn over fighters
bool Sf2hdStage3dHasFront();
uint32_t Sf2hdStage3dFrontTex();
