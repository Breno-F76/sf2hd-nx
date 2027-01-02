// Street Fighter II' Champion Edition HD (SF2HD v1.0.7) — Nintendo Switch Entry Point (Port por Breno)
#include "switch_audio.h"
#include "switch_config.h"
#include "switch_gl.h"
#include "switch_sf2hd_gpu.h"
#include "switch_sf2hd_light.h"
#include "switch_globo.h"
#include "switch_hud_v107.h"
#include "switch_cine_v107.h"
#include "switch_stage3d.h"
#include "switch_ota.h"
#include "switch_input.h"
#include "switch_menu.h"
#include "switch_modes.h"
#include "imgui.h"

#ifdef __SWITCH__
#include <switch.h>
#endif

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

// Host FBNeo API (fbneo_switch_host.cpp)
bool FbneoSwitchInit(const char* romZipPath, int sampleRate);
void FbneoSwitchExit();
void FbneoSwitchFrame(bool draw);
void FbneoSwitchReset();
void FbneoSwitchSetDip(int difficulty0to7, bool freePlay);
const uint32_t* FbneoSwitchNativeFb();
const int16_t*  FbneoSwitchSoundBuf();
int             FbneoSwitchSoundLen();

// SF2HD presentation exports (sf2hd_fbneo.cpp)
extern const unsigned int*  Sf2hdGetFrame(int* pnWidth, int* pnHeight);
extern const unsigned int*  Sf2hdGetHud();
extern const unsigned char* Sf2hdGetHudRows();
extern int  Sf2hdCycleView();
extern int  Sf2hdToggle();
extern void Sf2hdSwitchSetGraphics(int hdActors, int hdStage, int lightLevel);
extern void Sf2hdSwitchSetView(int viewMode);
extern int  Sf2hdSwitchGetView();
extern void Sf2hdSkippedFrame();
extern int  Sf2hdTrainingAsked();
extern unsigned char* CpsRamFF;
extern double Sf2hdGetHookMs();
extern "C" void Sf2hdCoreProfTake(double out[8]);
extern "C" void Sf2hdCoreSubProfTake(double out[4]);

// SF2HD music runtime toggles (sf2hd_music_switch.cpp)
extern "C" {
void Sf2MusicSetRuntimeEnabled(int on);
void Sf2MusicSetRuntimeVolume(float vol);
void Sf2MusicSetCustomEnabled(int on);
}

// CPS1 coin byte for menu "Inserir Ficha"
extern unsigned char CpsInp018[8];

static SwitchGL* g_loadingGl = nullptr;

static std::string wideToUtf8(const wchar_t* ws) {
	if (!ws) return "";
	std::string out;
	while (*ws) {
		uint32_t cp = (uint32_t)(*ws++);
		if (cp < 0x80) {
			out.push_back((char)cp);
		} else if (cp < 0x800) {
			out.push_back((char)(0xC0 | (cp >> 6)));
			out.push_back((char)(0x80 | (cp & 0x3F)));
		} else if (cp < 0x10000) {
			out.push_back((char)(0xE0 | (cp >> 12)));
			out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
			out.push_back((char)(0x80 | (cp & 0x3F)));
		} else {
			out.push_back((char)(0xF0 | (cp >> 18)));
			out.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
			out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
			out.push_back((char)(0x80 | (cp & 0x3F)));
		}
	}
	return out;
}

// Live Portuguese loading screen callback invoked by sf2hd_fbneo.cpp during initial catalog & shader load
int Sf2hdLoadingAvailable() {
	return g_loadingGl ? 1 : 0;
}

static std::string localizeLoadLabel(const std::string& raw) {
	if (raw.empty()) return "Carregando catálogo HD e compilando shaders da GPU...";
	if (raw.find("sombread") != std::string::npos || raw.find("shader") != std::string::npos || raw.find("luz") != std::string::npos || raw.find("Luz") != std::string::npos)
		return "Compilando e aquecendo shaders de iluminação da GPU...";
	if (raw.find("cat") != std::string::npos || raw.find("Cat") != std::string::npos || raw.find("paquete") != std::string::npos)
		return "Carregando catálogo de arte HD (SF2HD v1.0.7)...";
	return raw;
}

int Sf2hdLoadingFrame(float progress, const wchar_t* label, const wchar_t* tag, const char* /*background*/) {
	if (!g_loadingGl) return 1;
#ifdef __SWITCH__
	if (!appletMainLoop()) return 0;
#endif
	progress = std::clamp(progress, 0.0f, 1.0f);
	std::string lbl = localizeLoadLabel(wideToUtf8(label));
	std::string tg  = wideToUtf8(tag);

	g_loadingGl->beginFrame();
	g_loadingGl->imguiNewFrame();

	ImGuiIO& io = ImGui::GetIO();
	const float W = io.DisplaySize.x;
	const float H = io.DisplaySize.y;
	ImDrawList* bg = ImGui::GetBackgroundDrawList();

	// 1) Official SF2HD PC launcher artwork background (poster-menu-1.jpg) with aspect-fill cover crop
	const uint32_t bgTex = g_loadingGl->uiBgTex();
	if (bgTex && g_loadingGl->uiBgW() > 0 && g_loadingGl->uiBgH() > 0) {
		const float imgAsp = (float)g_loadingGl->uiBgW() / (float)g_loadingGl->uiBgH();
		const float scrAsp = W / H;
		ImVec2 uv0(0.0f, 0.0f), uv1(1.0f, 1.0f);
		if (scrAsp > imgAsp) {
			float v = (1.0f - imgAsp / scrAsp) * 0.5f;
			uv0.y = v; uv1.y = 1.0f - v;
		} else if (scrAsp < imgAsp) {
			float u = (1.0f - scrAsp / imgAsp) * 0.5f;
			uv0.x = u; uv1.x = 1.0f - u;
		}
		bg->AddImage((ImTextureID)(uintptr_t)bgTex, ImVec2(0, 0), ImVec2(W, H), uv0, uv1);
		// Cinematic dark gradient on left & bottom (exact PC launcher vignette)
		bg->AddRectFilledMultiColor(ImVec2(0, 0), ImVec2(W * 0.72f, H),
			IM_COL32(6, 8, 14, 232), IM_COL32(6, 8, 14, 55),
			IM_COL32(6, 8, 14, 95),  IM_COL32(6, 8, 14, 244));
		bg->AddRectFilledMultiColor(ImVec2(0, H * 0.48f), ImVec2(W, H),
			IM_COL32(6, 8, 14, 0),   IM_COL32(6, 8, 14, 0),
			IM_COL32(6, 8, 14, 235), IM_COL32(6, 8, 14, 242));
	} else {
		bg->AddRectFilled(ImVec2(0, 0), ImVec2(W, H), IM_COL32(6, 8, 14, 255));
	}

	// 2) Official Street Fighter II' HD Logo on top-left (PC launcher style)
	const float marginX = W * 0.055f;
	const float topY    = H * 0.075f;
	const uint32_t logoTex = g_loadingGl->uiLogoTex();
	float logoBottomY = topY + 120.0f;
	if (logoTex && g_loadingGl->uiLogoW() > 0 && g_loadingGl->uiLogoH() > 0) {
		const float lw = std::min(W * 0.36f, 480.0f);
		const float lh = lw * ((float)g_loadingGl->uiLogoH() / (float)g_loadingGl->uiLogoW());
		bg->AddImage((ImTextureID)(uintptr_t)logoTex,
			ImVec2(marginX, topY), ImVec2(marginX + lw, topY + lh));
		logoBottomY = topY + lh + 10.0f;
	}

	// Golden edition subtitle pill right below the logo
	ImFont* titleFont = static_cast<ImFont*>(g_loadingGl->titleFont());
	ImFont* smallFont = static_cast<ImFont*>(g_loadingGl->smallFont());
	const char* badgeTxt = "CHAMPION EDITION HD  ·  v1.0.7  ·  NINTENDO SWITCH";
	ImFont* useF = titleFont ? titleFont : ImGui::GetFont();
	const float badgeSz = titleFont ? 28.0f : 22.0f;
	bg->AddText(useF, badgeSz, ImVec2(marginX + 4.0f, logoBottomY + 2.0f), IM_COL32(0, 0, 0, 210), badgeTxt);
	bg->AddText(useF, badgeSz, ImVec2(marginX + 2.0f, logoBottomY), IM_COL32(255, 190, 72, 255), badgeTxt);

	// 3) PC-menu-inspired bottom-left loading & shader-compilation card
	const float cardW = std::min(W * 0.56f, 760.0f);
	const float cardH = 198.0f;
	const float cardX = marginX;
	const float cardY = H - cardH - H * 0.08f;

	// Card backdrop + gold left accent stripe + subtle border
	bg->AddRectFilled(ImVec2(cardX, cardY), ImVec2(cardX + cardW, cardY + cardH), IM_COL32(16, 21, 31, 232), 8.0f);
	bg->AddRectFilled(ImVec2(cardX, cardY + 6.0f), ImVec2(cardX + 5.0f, cardY + cardH - 6.0f), IM_COL32(255, 190, 72, 255), 2.0f);
	bg->AddRect(ImVec2(cardX, cardY), ImVec2(cardX + cardW, cardY + cardH), IM_COL32(70, 84, 106, 195), 8.0f, 0, 1.5f);

	ImGui::SetNextWindowPos(ImVec2(cardX + 16.0f, cardY + 12.0f), ImGuiCond_Always);
	ImGui::SetNextWindowSize(ImVec2(cardW - 32.0f, cardH - 22.0f), ImGuiCond_Always);
	ImGui::SetNextWindowBgAlpha(0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 4.0f));
	ImGui::Begin("##sf2hd_loading", nullptr,
		ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoNav);

	if (titleFont) ImGui::PushFont(titleFont);
	ImGui::TextColored(ImVec4(1.0f, 0.745f, 0.282f, 1.0f), "PREPARANDO O JOGO");
	if (titleFont) ImGui::PopFont();

	ImGui::SameLine(cardW - 120.0f);
	if (titleFont) ImGui::PushFont(titleFont);
	ImGui::TextColored(ImVec4(0.925f, 0.906f, 0.863f, 1.0f), "%3.0f%%", progress * 100.0f);
	if (titleFont) ImGui::PopFont();

	ImGui::Spacing();
	ImGui::Text("%s", lbl.c_str());

	// Custom sleek gold-to-amber gradient progress bar
	ImVec2 p0 = ImGui::GetCursorScreenPos();
	const float barW = cardW - 48.0f;
	const float barH = 18.0f;
	ImDrawList* dl = ImGui::GetWindowDrawList();
	dl->AddRectFilled(p0, ImVec2(p0.x + barW, p0.y + barH), IM_COL32(30, 39, 53, 255), 5.0f);
	const float fillW = std::max(0.0f, barW * progress);
	if (fillW > 2.0f) {
		dl->AddRectFilledMultiColor(p0, ImVec2(p0.x + fillW, p0.y + barH),
			IM_COL32(255, 190, 72, 255), IM_COL32(255, 154, 60, 255),
			IM_COL32(255, 140, 45, 255), IM_COL32(255, 190, 72, 255));
	}
	dl->AddRect(p0, ImVec2(p0.x + barW, p0.y + barH), IM_COL32(255, 190, 72, 160), 5.0f, 0, 1.2f);
	ImGui::Dummy(ImVec2(barW, barH + 6.0f));

	if (smallFont) ImGui::PushFont(smallFont);
	if (!tg.empty()) {
		ImGui::TextColored(ImVec4(0.75f, 0.78f, 0.84f, 0.90f), "%s  ·  Shaders compilados antes da luta e salvos no SD.", tg.c_str());
	} else {
		ImGui::TextColored(ImVec4(0.75f, 0.78f, 0.84f, 0.90f), "Shaders pré-compilados no boot e salvos no SD (zero engasgos na luta).");
	}
	ImGui::TextDisabled("Port Nintendo Switch por Breno  ·  Base SF2HD v1.0.7 por Alex Cruz  ·  Treino por Ulgrot");
	if (smallFont) ImGui::PopFont();

	ImGui::End();
	ImGui::PopStyleVar(2);

	g_loadingGl->imguiRender();
	g_loadingGl->endFrame(true);
	return 1;
}

void Sf2hdLoadingGpu(void (*step)(int done, int total)) {
	Sf2hdLitInitAll(step);
}

void Sf2hdLoadingEnd() {}

static uint64_t nowUs() {
#ifdef __SWITCH__
	return armTicksToNs(armGetSystemTick()) / 1000ULL;
#else
	return 0;
#endif
}

int main(int argc, char** argv) {
	(void)argc; (void)argv;
#ifdef __SWITCH__
	socketInitializeDefault();
	nxlinkStdio();
	romfsInit();
	curl_global_init(CURL_GLOBAL_DEFAULT);

	// Guarantee writable folder exists even on a fresh Switch running from native .NSZ (romfs:/)
	mkdir("sdmc:/switch", 0755);
	mkdir("sdmc:/switch/sf2hd", 0755);
	chdir("sdmc:/switch/sf2hd");

	// Mirror stdout to sf2hd_switch.log for diagnostics
	FILE* logf = freopen("sf2hd_switch.log", "w", stdout);
	if (logf) setvbuf(logf, nullptr, _IOLBF, 4096);

	// Enable 30s Switch gameplay video capture safely (NACP VideoCapture=1 Manual)
	if (appletGetAppletType() == AppletType_Application) {
		bool recSup = false;
		if (R_SUCCEEDED(appletIsGamePlayRecordingSupported(&recSup)) && recSup) {
			Result rcRec = appletInitializeGamePlayRecording();
			if (R_SUCCEEDED(rcRec)) {
				appletSetGamePlayRecordingState(true);
				printf("[SWITCH] 30s gameplay video recording enabled.\n");
			} else {
				printf("[SWITCH] Video recording init skipped (rc=0x%x).\n", rcRec);
			}
		}
	}
#endif

	// Enable OpenGL 4.5 GPU Store + Hardware Compositor + Dynamic Lighting
	putenv((char*)"SF2HD_GPU_STORE=1");
	putenv((char*)"SF2HD_GPU_COMPOSE=1");
	putenv((char*)"SF2HD_DEBUG_LOG=0");

	printf("=== SF2CE HD Switch v1.0.7 (Port por Breno) ===\n");
	fflush(stdout);

	int screenW = 1280, screenH = 720;
#ifdef __SWITCH__
	if (appletGetOperationMode() == AppletOperationMode_Console) {
		screenW = 1920; screenH = 1080;
	}
#endif

	SwitchGL gl;
	if (!gl.init(screenW, screenH)) {
		printf("[FATAL] SwitchGL init failed!\n");
		fflush(stdout);
#ifdef __SWITCH__
		romfsExit();
		socketExit();
#endif
		return 1;
	}
	g_loadingGl = &gl;

	SwitchAudio audio;
	audio.init(48000);
	audio.setPaused(true);

	SwitchInput input;
	input.init();

	SwitchMenuConfig cfg{};
	SwitchConfigLoad(cfg, input);

	SwitchMenu menu;
	menu.init(cfg, input);
	menu.setOpen(true); // Abre direto no Menu estilo Launcher PC; so carrega ao clicar em Jogar/Versus/Treino!

	sf2ota::Updater ota;
	if (argc > 0 && argv && argv[0]) ota.set_self_nro(argv[0]);

	bool gameLoaded = false;
	bool romOk = false;
	bool romFailed = false;
	bool appliedPostInitGfx = false;
#ifdef __SWITCH__
	hidInitializeTouchScreen();
#endif

	uint64_t lastUs = nowUs();
	float fpsAvg = 60.0f;
	float frameMsAvg = 16.67f;
	int coinPulseFrames = 0;
	bool firstFrameLogged = false;
	uint64_t perfFrames = 0, perfGpuFrames = 0;
	double accStore = 0, accPaint = 0, accEmu = 0, accHook = 0, accLit = 0, accDraw = 0, accSwap = 0;
	double accCore[8] = {};
	double accSub[4] = {};
	bool prevMenuOpen = true;
	uint64_t lastPerfLogUs = lastUs;

	auto launchGameIfNeeded = [&]() -> bool {
		if (gameLoaded) return romOk;
		static char envView[32];
		snprintf(envView, sizeof(envView), "SF2HD_VIEW=%d", cfg.viewMode);
		putenv(envView);
		putenv((char*)(cfg.lightLevel > 0 ? "SF2HD_LIGHT_ON=1" : "SF2HD_LIGHT_ON=0"));

		Sf2hdLoadingFrame(0.03f, L"Inicializando compositor OpenGL 4.5...", L"SF2HD v1.0.7", nullptr);
		Sf2hdGpuInit();
		Sf2hdGloboInit();
		Sf2hdHudV107Init();
		Sf2hdCineV107Init();
		Sf2hdStage3dInit();
		Sf2hdStage3dSetEnabled(cfg.stage3d);
		Sf2hdLoadingFrame(0.08f, L"Carregando ROM arcade (sf2ce.zip)...", L"SF2HD v1.0.7", nullptr);

		romOk = FbneoSwitchInit("roms/sf2ce.zip", 48000);
		if (!romOk) {
			printf("[ERROR] Could not load roms/sf2ce.zip!\n");
			fflush(stdout);
			romFailed = true;
			menu.setOpen(true);
			prevMenuOpen = true;
			return false;
		}
		gameLoaded = true;
		romFailed = false;
		FbneoSwitchSetDip(cfg.difficulty, cfg.freePlay);
		audio.setVolume(cfg.masterVol);
		Sf2MusicSetRuntimeEnabled(cfg.hdMusic ? 1 : 0);
		Sf2MusicSetRuntimeVolume(cfg.musicVol);
		Sf2MusicSetCustomEnabled(cfg.customMusic ? 1 : 0);

		// Primeiro frame aciona InitOnce() (catalogo HD + pre-compilacao completa dos 29 shaders com barra de progresso!)
		Sf2hdGpuTick();
		FbneoSwitchFrame(true);
		if (!Sf2hdLitIsReady()) Sf2hdLitInitAll(nullptr);
		Sf2hdSwitchSetGraphics(cfg.hdActors ? 1 : 0, cfg.hdStage ? 1 : 0, cfg.lightLevel);
		Sf2hdSwitchSetView(cfg.viewMode);
		appliedPostInitGfx = true;
		lastUs = nowUs();
		lastPerfLogUs = lastUs;
		return true;
	};

#ifdef __SWITCH__
	while (appletMainLoop())
#else
	for (int iter = 0; iter < 1; ++iter)
#endif
	{
#ifdef __SWITCH__
		const bool docked = (appletGetOperationMode() == AppletOperationMode_Console);
		const int wantW = docked ? 1920 : 1280;
		const int wantH = docked ? 1080 : 720;
		if (wantW != gl.width() || wantH != gl.height()) {
			gl.resize(wantW, wantH);
		}
#endif

		SwitchInputState inp = input.poll(menu.isOpen());
		if (inp.menuTogglePressed && gameLoaded) {
			menu.setOpen(!menu.isOpen());
			audio.setPaused(menu.isOpen());
		}

		if (coinPulseFrames > 0) {
			CpsInp018[0] = 1;
			--coinPulseFrames;
		}

		uint64_t tp0 = nowUs();
		if (romOk && !menu.isOpen()) {
			Sf2hdGpuTick();
			Sf2hdGloboTick();
			Sf2hdStage3dTick();
		}
		uint64_t tp1 = nowUs();
		static double speedAccum = 0.0;
		if (romOk && !menu.isOpen()) {
			const bool pausedByMode = Sf2hdModesBeforeFrame(inp);
			if (!pausedByMode) {
				// v1.0.7 Game Speed (100%..150%): only active during Solo/Versus fights & bonus, never in Training/menus
				static const int kVelPct[6] = { 100, 110, 120, 130, 140, 150 };
				int velPct = 100;
				if (cfg.gameSpeed > 0 && cfg.gameSpeed <= 5 && !Sf2hdTrainingAsked() && CpsRamFF) {
					auto ramB = [](unsigned a) -> unsigned { return CpsRamFF[(a & 0xffffu) ^ 1u]; };
					auto ramW = [&](unsigned a) -> unsigned { return (ramB(a) << 8) | ramB(a + 1u); };
					if (!ramB(0xff82d6u) && ramW(0xff8000u) == 2u && ramW(0xff8004u) == 4u && ramW(0xff8008u) >= 8u) {
						velPct = kVelPct[cfg.gameSpeed];
					}
				}
				int steps = 1;
				if (velPct > 100) {
					speedAccum += (double)velPct / 100.0;
					steps = std::max(1, std::min(3, (int)speedAccum));
					speedAccum -= (double)steps;
				} else {
					speedAccum = 0.0;
				}

				for (int s = 0; s < steps; ++s) {
					const bool drawThis = (s == steps - 1);
					Sf2hdAzarTick();
					FbneoSwitchFrame(drawThis);
					if (!drawThis) Sf2hdSkippedFrame();
					if (drawThis && !appliedPostInitGfx) {
						appliedPostInitGfx = true;
						if (!Sf2hdLitIsReady()) Sf2hdLitInitAll(nullptr);
						Sf2hdSwitchSetGraphics(cfg.hdActors ? 1 : 0, cfg.hdStage ? 1 : 0, cfg.lightLevel);
						Sf2hdSwitchSetView(cfg.viewMode);
					}
					Sf2hdModesAfterFrame();
				}
				audio.push(FbneoSwitchSoundBuf(), FbneoSwitchSoundLen(), 48000.0);
			}
		}
		uint64_t tp2 = nowUs();

		int hdW = 0, hdH = 0;
		const uint32_t* hdFrame = romOk ? Sf2hdGetFrame(&hdW, &hdH) : nullptr;
		const uint32_t* hdHud   = hdFrame ? Sf2hdGetHud() : nullptr;
		const uint8_t*  hudRows = hdHud ? Sf2hdGetHudRows() : nullptr;

		if (!firstFrameLogged && romOk) {
			firstFrameLogged = true;
			printf("[BOOT] First frame rendered! hdFrame=%p (%dx%d), hdHud=%p, litReady=%d\n",
				(const void*)hdFrame, hdW, hdH, (const void*)hdHud, (int)Sf2hdLitIsReady());
			fflush(stdout);
		}

		SwitchGlOptions glOpt{};
		glOpt.bilinear      = cfg.bilinear;
		glOpt.showFps       = cfg.showFps;
		glOpt.vsync         = cfg.vsync;
		glOpt.wideFillMenus = (cfg.viewMode == 1 && cfg.wideFillMenus);
		glOpt.paused        = menu.isOpen();

		gl.beginFrame();
		if (gameLoaded && romOk) {
			gl.drawGame(hdFrame, hdW, hdH, hdHud, hudRows,
			            FbneoSwitchNativeFb(), 384, 224, glOpt);
		}

		// Feed Gamepad (held) + Touchscreen into ImGui BEFORE ImGui::NewFrame()!
		{
			ImGuiIO& io = ImGui::GetIO();
#ifdef __SWITCH__
			const uint64_t h = menu.isOpen() ? inp.p1ButtonsHeld : 0ULL;
			io.AddKeyEvent(ImGuiKey_GamepadDpadUp,    (h & (HidNpadButton_Up    | HidNpadButton_StickLUp))    != 0);
			io.AddKeyEvent(ImGuiKey_GamepadDpadDown,  (h & (HidNpadButton_Down  | HidNpadButton_StickLDown))  != 0);
			io.AddKeyEvent(ImGuiKey_GamepadDpadLeft,  (h & (HidNpadButton_Left  | HidNpadButton_StickLLeft))  != 0);
			io.AddKeyEvent(ImGuiKey_GamepadDpadRight, (h & (HidNpadButton_Right | HidNpadButton_StickLRight)) != 0);
			io.AddKeyEvent(ImGuiKey_GamepadFaceDown,  (h & HidNpadButton_A) != 0);
			io.AddKeyEvent(ImGuiKey_GamepadFaceRight, (h & HidNpadButton_B) != 0);
			io.AddKeyEvent(ImGuiKey_GamepadL1,        (h & HidNpadButton_L) != 0);
			io.AddKeyEvent(ImGuiKey_GamepadR1,        (h & HidNpadButton_R) != 0);

			HidTouchScreenState touch{};
			if (hidGetTouchScreenStates(&touch, 1) && touch.count > 0) {
				float tx = (float)touch.touches[0].x * ((float)gl.width() / 1280.0f);
				float ty = (float)touch.touches[0].y * ((float)gl.height() / 720.0f);
				io.AddMousePosEvent(tx, ty);
				io.AddMouseButtonEvent(0, true);
			} else {
				io.AddMouseButtonEvent(0, false);
			}
#endif
		}

		gl.imguiNewFrame();
		if (romFailed) {
			ImGui::SetNextWindowPos(ImVec2(40, 40), ImGuiCond_Always);
			ImGui::Begin("Erro de ROM", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
			ImGui::TextColored(ImVec4(1, 0.3f, 0.3f, 1), "Não foi possível abrir sdmc:/switch/sf2hd/roms/sf2ce.zip!");
			ImGui::Text("Coloque o arquivo sf2ce.zip (World 920513) na pasta roms/ e tente novamente.");
			ImGui::End();
		}
		if (gameLoaded && romOk) {
			Sf2hdModesDrawOverlay(gl.width(), gl.height(), inp);
		}
		SwitchMenuActions act = menu.draw(cfg, input, inp, fpsAvg, frameMsAvg, hdFrame != nullptr, gl, gameLoaded, &ota);
		if (menu.isOpen() != prevMenuOpen) {
			prevMenuOpen = menu.isOpen();
			audio.setPaused(prevMenuOpen || !gameLoaded);
		}
		if (gameLoaded && romOk) {
			Sf2hdConsejoV107DrawImGui(gl.width(), gl.height(), menu.isOpen(), gl.smallFont());
		}
		gl.imguiRender();
		uint64_t tp3 = nowUs();

		gl.endFrame(cfg.vsync);
		uint64_t tp4 = nowUs();

		if (gameLoaded && romOk && !menu.isOpen()) {
			double cp[8] = {}, sp[4] = {};
			Sf2hdCoreProfTake(cp);
			Sf2hdCoreSubProfTake(sp);
			for (int i = 0; i < 8; ++i) accCore[i] += cp[i];
			for (int i = 0; i < 4; ++i) accSub[i] += sp[i];

			accStore += (double)(tp1 - tp0) / 1000.0;
			accPaint += Sf2hdGpuLastPaintMs();
			accEmu   += (double)(tp2 - tp1) / 1000.0;
			accHook  += Sf2hdGetHookMs();
			accLit   += Sf2hdLitLastMs();
			accDraw  += (double)(tp3 - tp2) / 1000.0;
			accSwap  += (double)(tp4 - tp3) / 1000.0;
			perfFrames++;
			int texCnt = 0, quads = 0, why = -1; float vramMB = 0.0f; bool onGpu = false;
			Sf2hdGpuStats(&texCnt, &vramMB, &quads, &onGpu, &why);
			if (onGpu) perfGpuFrames++;
			if (tp4 - lastPerfLogUs >= 2000000ULL && perfFrames > 0) {
				double inv = 1.0 / (double)perfFrames;
				double cpsMs = (accEmu - accHook) * inv;
				printf("[PERF] fps=%.1f cps=%.2f hook=%.2f (core=%.2f mat=%.2f reg=%.2f mpr=%.2f fx=%.2f prop=%.2f pln=%.2f paint=%.2f) lit=%.2f draw=%.2f swap=%.2f | gpu=%llu/%llu q=%d tex=%d\n",
					fpsAvg, cpsMs, accHook * inv,
					accCore[0] * inv, accSub[0] * inv, accSub[1] * inv, accSub[2] * inv, accSub[3] * inv,
					accCore[4] * inv, accCore[7] * inv,
					accPaint * inv, accLit * inv, accDraw * inv, accSwap * inv,
					(unsigned long long)perfGpuFrames, (unsigned long long)perfFrames, quads, texCnt);
				fflush(stdout);
				perfFrames = perfGpuFrames = 0;
				accStore = accPaint = accEmu = accHook = accLit = accDraw = accSwap = 0;
				memset(accCore, 0, sizeof(accCore));
				memset(accSub, 0, sizeof(accSub));
				lastPerfLogUs = tp4;
			}
		}

		// Handle menu actions
		if (act.insertCoinP1 && gameLoaded) coinPulseFrames = 6;
		if (act.resetMachine && gameLoaded && romOk) FbneoSwitchReset();
		if (act.cycleSf2hdView && gameLoaded) { Sf2hdCycleView(); cfg.viewMode = Sf2hdSwitchGetView(); act.configChanged = true; }
		if (act.toggleSf2hdEnabled && gameLoaded) Sf2hdToggle();
		if (act.gfxChanged && gameLoaded) {
			Sf2hdSwitchSetGraphics(cfg.hdActors ? 1 : 0, cfg.hdStage ? 1 : 0, cfg.lightLevel);
			Sf2hdSwitchSetView(cfg.viewMode);
			Sf2hdStage3dSetEnabled(cfg.stage3d);
		}
		if (act.dipChanged && gameLoaded) FbneoSwitchSetDip(cfg.difficulty, cfg.freePlay);
		if (act.audioChanged) {
			audio.setVolume(cfg.masterVol);
			Sf2MusicSetRuntimeEnabled(cfg.hdMusic ? 1 : 0);
			Sf2MusicSetRuntimeVolume(cfg.musicVol);
			Sf2MusicSetCustomEnabled(cfg.customMusic ? 1 : 0);
		}
		if (act.startArcade && launchGameIfNeeded()) {
			Sf2hdModesSetArcade();
			menu.setOpen(false);
			prevMenuOpen = false;
			audio.setPaused(false);
		}
		if (act.startVersus && launchGameIfNeeded()) {
			Sf2hdModesStartVersus();
			menu.setOpen(false);
			prevMenuOpen = false;
			audio.setPaused(false);
		}
		if (act.startTraining && launchGameIfNeeded()) {
			Sf2hdModesStartTraining();
			menu.setOpen(false);
			prevMenuOpen = false;
			audio.setPaused(false);
		}
		if (act.quickSave && gameLoaded) Sf2hdQuickSave();
		if (act.quickLoad && gameLoaded) Sf2hdQuickLoad();
		if (act.configChanged) SwitchConfigSave(cfg, input);
		if (act.quitApp) break;

		uint64_t t1 = nowUs();
		uint64_t dt = (t1 > lastUs) ? (t1 - lastUs) : 16667ULL;
		lastUs = t1;
		float ms = (float)dt / 1000.0f;
		frameMsAvg = frameMsAvg * 0.9f + ms * 0.1f;
		if (frameMsAvg > 0.1f) fpsAvg = 1000.0f / frameMsAvg;
	}

	g_loadingGl = nullptr;
	Sf2hdModesShutdown();
	Sf2hdStage3dShutdown();
	Sf2hdGloboShutdown();
	Sf2hdLitShutdown();
	Sf2hdGpuShutdown();
	if (gameLoaded) FbneoSwitchExit();
	audio.shutdown();
	gl.shutdown();

#ifdef __SWITCH__
	curl_global_cleanup();
	romfsExit();
	socketExit();
#endif
	return 0;
}
