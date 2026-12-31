#pragma once
#include <cstdint>

enum class ControlPreset : int {
	Classico = 0,  // Y/X/R = Socos (F/M/F), B/A/ZR = Chutes (F/M/F), L = 3P, ZL = 3K
	Moderno  = 1,  // Y/B = Fraco (P/K), X/A = Forte (P/K), R/ZR = Medio (P/K), L = 3P, ZL = 3K
	Personalizado = 2
};

// SF2 6-button + macro bindings (each holds a libnx HidNpadButton bitmask)
struct FighterBindings {
	uint64_t lp = 0; // Soco Fraco
	uint64_t mp = 0; // Soco Medio
	uint64_t hp = 0; // Soco Forte
	uint64_t lk = 0; // Chute Fraco
	uint64_t mk = 0; // Chute Medio
	uint64_t hk = 0; // Chute Forte
	uint64_t p3 = 0; // Macro 3 Socos
	uint64_t k3 = 0; // Macro 3 Chutes
	uint64_t coin = 0;
	uint64_t start = 0;
};

struct SwitchInputState {
	bool menuTogglePressed = false;
	bool navUp = false, navDown = false, navLeft = false, navRight = false;
	bool navOk = false, navBack = false;
	uint64_t p1ButtonsDown = 0; // newly pressed raw HidNpadButton mask for remapping
	uint64_t p1ButtonsHeld = 0;
};

class SwitchInput {
public:
	void init();
	void applyPreset(ControlPreset preset);
	ControlPreset preset() const { return m_preset; }
	FighterBindings& bindings() { return m_bind; }
	const FighterBindings& bindings() const { return m_bind; }

	// Poll Switch controllers and push P1/P2 states directly into CPS1 CpsInp* arrays when !menuOpen
	SwitchInputState poll(bool menuOpen);

	static const char* buttonName(uint64_t bit);

private:
	ControlPreset m_preset = ControlPreset::Classico;
	FighterBindings m_bind;
	bool m_inited = false;
};
