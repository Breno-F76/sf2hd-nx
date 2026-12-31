#pragma once
#include <cstdint>

// Nintendo Switch OpenGL 4.5 Core Dynamic Lighting (Guile / Bison / 12 Fighters stages + Reflections + Sun + Rays)
// + HDR Impact Particles (sfFx) + GL Program Binary Cache for SF2HD v1.0.5.

bool Sf2hdLitInitAll(void (*step)(int done, int total) = nullptr);
void Sf2hdLitShutdown();
bool Sf2hdLitIsReady();

// Runs lighting + impact particle passes for the current frame if active.
// Returns the OpenGL texture ID (2048x1024, active region 1280x720 in MEDIA or 1536x896 in ALTA)
// to present, or 0 if this frame is unlit (caller presents Sf2hdGpuGetRt0() or CPU texture).
uint32_t Sf2hdLitPresent(const uint32_t* cpuFrame, int w, int h, bool paused = false);

// Active output dimensions of the last texture returned by Sf2hdLitPresent() (1280x720 or 1536x896)
void Sf2hdLitOutputSize(int* outW, int* outH);

// Last lighting + particles pass duration in ms (CPU submission time)
double Sf2hdLitLastMs();
