#pragma once
// SF2HD v1.0.7 — Native OpenGL 4.5 HD Scoreboard, Fighter Portraits, Timer,
// Plated Live Combo Counter ("X HIT COMBO" + "DAMAGE") and ROUND/FIGHT Banners.
// Port of sf2hd_marcador_draw.h for Nintendo Switch (batched, zero-stall VBO ring).

void Sf2hdHudV107Init();
void Sf2hdHudV107Shutdown();

// bx0,by0,bx1,by1: 4:3 fight box in screen pixels (top-down Y)
// vl,vt,vr,vb: visible image rect (visto) in screen pixels (top-down Y)
// screenW,screenH: current framebuffer dimensions
void Sf2hdHudV107Draw(float bx0, float by0, float bx1, float by1,
                      int vl, int vt, int vr, int vb,
                      int screenW, int screenH);
