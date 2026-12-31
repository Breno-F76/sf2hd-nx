#pragma once
#include <cstdint>

struct SwitchGlOptions {
	bool bilinear = true;
	bool showFps = true;
	bool vsync = true;
	bool wideFillMenus = true;
	bool paused = false;
};

class SwitchGL {
public:
	bool init(int width, int height);
	void shutdown();
	void resize(int width, int height);

	int width() const { return m_w; }
	int height() const { return m_h; }

	// Begin frame, draw SF2HD 1536x896 (or fallback 384x224) + optional HUD overlay
	void beginFrame();
	void drawGame(const uint32_t* hdFrame, int hdW, int hdH,
	              const uint32_t* hdHud, const uint8_t* hudRows,
	              const uint32_t* nativeFrame, int natW, int natH,
	              const SwitchGlOptions& opt);
	void endFrame(bool vsync);

	// ImGui lifecycle helpers (uses our GL 4.5 core context)
	void imguiNewFrame();
	void imguiRender();

	// Official SF2HD PC launcher UI assets & BarlowCondensed fonts (loaded at init)
	uint32_t uiBgTex() const;
	int uiBgW() const;
	int uiBgH() const;
	uint32_t uiLogoTex() const;
	int uiLogoW() const;
	int uiLogoH() const;
	void* titleFont() const;
	void* smallFont() const;

private:
	struct Impl;
	Impl* m_impl = nullptr;
	int m_w = 1280, m_h = 720;
};
