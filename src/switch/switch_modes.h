#pragma once
#include "switch_input.h"
#include <cstdint>
#include <vector>

// Phase 3: Game Modes (Arcade / Versus Local 2P / Training Mode via embedded Lua 5.1)
// + FBNeo-compatible Savestates (RAM & standard FB1/FS1 .fs files).

enum class Sf2GameMode {
	Arcade = 0,
	VersusLocal = 1,
	Training = 2
};

// Core FBNeo savestate engine (compatible with standard FBNeo .fs files like sf2hd/training/savestates/ancla.fs)
bool Sf2hdSaveStateMemory(std::vector<uint8_t>& outBuf);
bool Sf2hdLoadStateMemory(const std::vector<uint8_t>& inBuf);
bool Sf2hdSaveStateFile(const char* path);
bool Sf2hdLoadStateFile(const char* path);

// Quick Save / Load State (RAM slot for instant menu access)
bool Sf2hdQuickSave();
bool Sf2hdQuickLoad();
bool Sf2hdHasQuickSave();

// Game Mode control
Sf2GameMode Sf2hdModesCurrent();
void Sf2hdModesSetArcade();
bool Sf2hdModesStartVersus();
bool Sf2hdModesStartTraining(const char* scriptPath = "sf2hd/training/sf2ce_training.lua");
void Sf2hdModesShutdown();

// Per-frame hooks called around FbneoSwitchFrame(true)
// Returns true if modes intercepted gameplay (e.g. Versus Stage Select open -> caller pauses emulation)
bool Sf2hdModesBeforeFrame(const SwitchInputState& inp);
void Sf2hdModesAfterFrame();

// Draw Lua Training HUD/Hitboxes/Menu + Versus Stage Selector / Score overlay via ImGui
void Sf2hdModesDrawOverlay(int screenW, int screenH, const SwitchInputState& inp);

// Status message toast (e.g. "Estado salvo!", "Modo Treino ativado!")
void Sf2hdModesToast(const char* msg);
