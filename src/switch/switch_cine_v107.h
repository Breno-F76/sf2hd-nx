#pragma once
// SF2HD v1.0.7 — Bloco 2: Fullscreen 16:9/4:3 Cinematics (VS "Miradas", Defeat Quote,
// 48-Bulb Continue Countdown & Game Over) + Round 1 Tip Banner.
// OpenGL 4.5 Core port with joinable Core-2 async loader & 4-slot streaming VBO ring.

void Sf2hdCineV107Init();
void Sf2hdCineV107Shutdown();

// Draw VS or Defeat/Continue cinematic if active (called after drawGame, before HUD/ImGui).
// Returns true if a fullscreen cinematic covered the screen this frame.
bool Sf2hdCineV107Draw(int screenW, int screenH);

// Draw Round 1 tip banner using Dear ImGui (called during ImGui frame when menu is closed)
void Sf2hdConsejoV107DrawImGui(int screenW, int screenH, bool menuOpen, void* smallFont);
