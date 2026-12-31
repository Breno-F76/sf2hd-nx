// Nintendo Switch input adapter for SF2CE HD (supports Classico, Moderno, custom remap & 2P Local Versus).
#include "switch_input.h"

#ifdef __SWITCH__
#include <switch.h>
#endif

#include <cstring>

// CPS1 input bytes defined in third_party/fightcade-fbneo/src/burn/drv/capcom/cps.cpp
extern unsigned char CpsInp000[8];
extern unsigned char CpsInp001[8];
extern unsigned char CpsInp018[8];
extern unsigned char CpsInp177[8];

namespace {
#ifdef __SWITCH__
PadState g_pad1;
PadState g_pad2;
#endif
} // namespace

void SwitchInput::init() {
#ifdef __SWITCH__
	padConfigureInput(2, HidNpadStyleSet_NpadStandard);
	padInitializeDefault(&g_pad1);
	padInitialize(&g_pad2, HidNpadIdType_No2);
#endif
	applyPreset(ControlPreset::Classico);
	m_inited = true;
}

void SwitchInput::applyPreset(ControlPreset preset) {
	m_preset = preset;
#ifdef __SWITCH__
	if (preset == ControlPreset::Classico) {
		m_bind.lp    = HidNpadButton_Y;
		m_bind.mp    = HidNpadButton_X;
		m_bind.hp    = HidNpadButton_R;
		m_bind.lk    = HidNpadButton_B;
		m_bind.mk    = HidNpadButton_A;
		m_bind.hk    = HidNpadButton_ZR;
		m_bind.p3    = HidNpadButton_L;
		m_bind.k3    = HidNpadButton_ZL;
		m_bind.coin  = HidNpadButton_Minus;
		m_bind.start = HidNpadButton_Plus;
	} else if (preset == ControlPreset::Moderno) {
		// Face buttons = Fraco/Forte (super ergonomico no Joy-Con/Pro), ombros = Medio & Macros
		m_bind.lp    = HidNpadButton_Y;
		m_bind.mp    = HidNpadButton_R;
		m_bind.hp    = HidNpadButton_X;
		m_bind.lk    = HidNpadButton_B;
		m_bind.mk    = HidNpadButton_ZR;
		m_bind.hk    = HidNpadButton_A;
		m_bind.p3    = HidNpadButton_L;
		m_bind.k3    = HidNpadButton_ZL;
		m_bind.coin  = HidNpadButton_Minus;
		m_bind.start = HidNpadButton_Plus;
	}
#endif
}

const char* SwitchInput::buttonName(uint64_t bit) {
#ifdef __SWITCH__
	if (bit & HidNpadButton_A)      return "A";
	if (bit & HidNpadButton_B)      return "B";
	if (bit & HidNpadButton_X)      return "X";
	if (bit & HidNpadButton_Y)      return "Y";
	if (bit & HidNpadButton_L)      return "L";
	if (bit & HidNpadButton_R)      return "R";
	if (bit & HidNpadButton_ZL)     return "ZL";
	if (bit & HidNpadButton_ZR)     return "ZR";
	if (bit & HidNpadButton_StickL) return "L3";
	if (bit & HidNpadButton_StickR) return "R3";
	if (bit & HidNpadButton_Plus)   return "+";
	if (bit & HidNpadButton_Minus)  return "-";
#else
	(void)bit;
#endif
	return "---";
}

SwitchInputState SwitchInput::poll(bool menuOpen) {
	SwitchInputState st{};
	memset(CpsInp000, 0, sizeof(CpsInp000));
	memset(CpsInp001, 0, sizeof(CpsInp001));
	memset(CpsInp018, 0, sizeof(CpsInp018));
	memset(CpsInp177, 0, sizeof(CpsInp177));

#ifdef __SWITCH__
	padUpdate(&g_pad1);
	padUpdate(&g_pad2);

	const uint64_t held1 = padGetButtons(&g_pad1);
	const uint64_t down1 = padGetButtonsDown(&g_pad1);
	const HidAnalogStickState ls1 = padGetStickPos(&g_pad1, 0);

	st.p1ButtonsDown = down1;
	st.p1ButtonsHeld = held1;

	// Menu toggle: L + R + Plus, OR L3 + R3, OR Minus + Plus (edge-triggered)
	const bool comboLRPlus = ((held1 & HidNpadButton_L) && (held1 & HidNpadButton_R) && (down1 & HidNpadButton_Plus));
	const bool comboL3R3   = ((held1 & HidNpadButton_StickL) && (down1 & HidNpadButton_StickR)) ||
	                         ((held1 & HidNpadButton_StickR) && (down1 & HidNpadButton_StickL));
	const bool comboMinPl  = ((held1 & HidNpadButton_Minus) && (down1 & HidNpadButton_Plus)) ||
	                         ((held1 & HidNpadButton_Plus) && (down1 & HidNpadButton_Minus));
	st.menuTogglePressed = comboLRPlus || comboL3R3 || comboMinPl;

	if (menuOpen) {
		st.navUp    = (down1 & (HidNpadButton_Up | HidNpadButton_StickLUp)) != 0;
		st.navDown  = (down1 & (HidNpadButton_Down | HidNpadButton_StickLDown)) != 0;
		st.navLeft  = (down1 & (HidNpadButton_Left | HidNpadButton_StickLLeft)) != 0;
		st.navRight = (down1 & (HidNpadButton_Right | HidNpadButton_StickLRight)) != 0;
		st.navOk    = (down1 & HidNpadButton_A) != 0;
		st.navBack  = (down1 & (HidNpadButton_B | HidNpadButton_Plus)) != 0;
		return st;
	}

	auto applyPlayer = [&](uint64_t held, const HidAnalogStickState& ls, bool isP1) {
		const int dz = 10000;
		const bool up    = (held & HidNpadButton_Up)    || (ls.y >  dz);
		const bool down  = (held & HidNpadButton_Down)  || (ls.y < -dz);
		const bool left  = (held & HidNpadButton_Left)  || (ls.x < -dz);
		const bool right = (held & HidNpadButton_Right) || (ls.x >  dz);

		const bool macro3P = (held & m_bind.p3) != 0;
		const bool macro3K = (held & m_bind.k3) != 0;

		const bool lp = macro3P || ((held & m_bind.lp) != 0);
		const bool mp = macro3P || ((held & m_bind.mp) != 0);
		const bool hp = macro3P || ((held & m_bind.hp) != 0);
		const bool lk = macro3K || ((held & m_bind.lk) != 0);
		const bool mk = macro3K || ((held & m_bind.mk) != 0);
		const bool hk = macro3K || ((held & m_bind.hk) != 0);

		const bool coin  = (held & m_bind.coin) != 0;
		const bool start = (held & m_bind.start) != 0;

		if (isP1) {
			CpsInp018[0] = coin ? 1 : 0;
			CpsInp018[4] = start ? 1 : 0;
			CpsInp001[0] = right ? 1 : 0;
			CpsInp001[1] = left  ? 1 : 0;
			CpsInp001[2] = down  ? 1 : 0;
			CpsInp001[3] = up    ? 1 : 0;
			CpsInp001[4] = lp ? 1 : 0;
			CpsInp001[5] = mp ? 1 : 0;
			CpsInp001[6] = hp ? 1 : 0;
			CpsInp177[0] = lk ? 1 : 0;
			CpsInp177[1] = mk ? 1 : 0;
			CpsInp177[2] = hk ? 1 : 0;
		} else {
			CpsInp018[1] = coin ? 1 : 0;
			CpsInp018[5] = start ? 1 : 0;
			CpsInp000[0] = right ? 1 : 0;
			CpsInp000[1] = left  ? 1 : 0;
			CpsInp000[2] = down  ? 1 : 0;
			CpsInp000[3] = up    ? 1 : 0;
			CpsInp000[4] = lp ? 1 : 0;
			CpsInp000[5] = mp ? 1 : 0;
			CpsInp000[6] = hp ? 1 : 0;
			CpsInp177[4] = lk ? 1 : 0;
			CpsInp177[5] = mk ? 1 : 0;
			CpsInp177[6] = hk ? 1 : 0;
		}
	};

	applyPlayer(held1, ls1, true);

	if (padIsConnected(&g_pad2)) {
		const uint64_t held2 = padGetButtons(&g_pad2);
		const HidAnalogStickState ls2 = padGetStickPos(&g_pad2, 0);
		applyPlayer(held2, ls2, false);
	}
#else
	(void)menuOpen;
#endif
	return st;
}
