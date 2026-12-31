#pragma once
#include <cstdint>

// Nintendo Switch OpenGL 4.5 Core GPU Texture Store & Hardware Compositor for SF2HD v1.0.5
// Ports sf2hd_store_gpu.h (FASE 3) + sf2hd_paint_gpu.h (FASE 4 & 5) directly to switch-mesa OpenGL.

bool Sf2hdGpuInit();
void Sf2hdGpuShutdown();

// Call once per frame before FbneoSwitchFrame(true) so textures are resident and GPU painter is registered
void Sf2hdGpuTick();

// Returns true if the current frame was composed on the GPU (rt0/rt1 hold the 1536x896 images inside 2048x1024)
bool Sf2hdGpuIsReady();
uint32_t Sf2hdGpuGetRt0();     // Main composed 1536x896 frame (in 2048x1024 texture)
uint32_t Sf2hdGpuGetRt1();     // Premultiplied 1536x896 HUD (in 2048x1024 texture)
uint32_t Sf2hdGpuGetAux();     // FASE 5: normal/material/depth 1536x896 (in 2048x1024)
uint32_t Sf2hdGpuGetBehind();  // FASE 5: occluded stage background 1536x896 (in 2048x1024)

// Diagnostics for Switch HUD/log
void Sf2hdGpuStats(int* texCount, float* vramMB, int* lastQuads, bool* frameOnGpu, int* lastWhy = nullptr);
double Sf2hdGpuLastPaintMs();
