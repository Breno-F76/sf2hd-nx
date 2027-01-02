#pragma once
#include "switch_gl.h"
#include "switch_input.h"
#include "switch_ota.h"

struct SwitchMenuConfig {
	int gfxPreset = 0;       // 0 = Padrao (sem OC), 1 = Overclock (Maximo), 2 = Bateria
	int viewMode = 1;        // 0 = 4:3 HD, 1 = 16:9 HD, 2 = Original Arcade
	bool wideFillMenus = true; // Preencher 16:9 nos menus, selecao e tela VS
	int lightLevel = 1;      // 0 = Desligada, 1 = Media (sem reflexos, 60 FPS stock), 2 = Alta (luz + reflexos)
	bool hdActors = true;    // Lutadores em HD
	bool hdStage = true;     // Cenarios em HD
	bool stage3d = true;     // Cenarios em 3D (v1.0.7 OpenGL 4.5)
	bool bilinear = true;
	bool vsync = true;
	bool showFps = false;    // Desligado por padrao no release (ativavel em Graficos)

	bool hdMusic = true;     // true = Nova HD (MP3), false = Arcade Original
	bool customMusic = false; // v1.0.7: Musica Propria em sdmc:/switch/sf2hd/minha_musica/
	float masterVol = 1.0f;
	float musicVol = 1.0f;

	int difficulty = 3;      // 0..7 (3 = Normal)
	int gameSpeed = 0;       // 0..5 -> 100%, 110%, 120%, 130%, 140%, 150% (v1.0.7)
	bool freePlay = false;
};

struct SwitchMenuActions {
	bool insertCoinP1 = false;
	bool resetMachine = false;
	bool quitApp = false;
	bool cycleSf2hdView = false;
	bool toggleSf2hdEnabled = false;
	bool dipChanged = false;
	bool audioChanged = false;
	bool gfxChanged = false;
	bool configChanged = false;

	// Phase 3 Modes & Quick Save/Load State
	bool startArcade = false;
	bool startVersus = false;
	bool startTraining = false;
	bool quickSave = false;
	bool quickLoad = false;
};

class SwitchMenu {
public:
	void init(SwitchMenuConfig& cfg, SwitchInput& input);
	bool isOpen() const { return m_open; }
	void setOpen(bool open) { m_open = open; m_remapSlot = -1; }

	// Render ImGui menu & optional FPS HUD; returns user actions triggered this frame
	SwitchMenuActions draw(SwitchMenuConfig& cfg, SwitchInput& input,
	                       const SwitchInputState& inp, float fps, float frameMs, bool hdActive,
	                       const SwitchGL& gl, bool gameLoaded, sf2ota::Updater* ota = nullptr);

private:
	bool m_open = false;
	int m_tab = 0;
	int m_cursor = 0;
	int m_remapSlot = -1;
};
