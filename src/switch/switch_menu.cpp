// Menu nativo em Portugues inspirado no Launcher oficial SF2HD v1.0.7 (PC) — Nintendo Switch (Port por Breno).
#include "switch_menu.h"
#include "switch_sf2hd_gpu.h"
#include "switch_sf2hd_light.h"
#include "switch_modes.h"
#include "imgui.h"

#include <algorithm>
#include <cstdio>

#ifdef __SWITCH__
#include <switch.h>
#endif

extern "C" {
int Sf2MusicGetCustomCount(void);
int Sf2MusicRescanCustom(void);
}

void SwitchMenu::init(SwitchMenuConfig& cfg, SwitchInput& input) {
	(void)cfg;
	(void)input;
	m_open = false;
	m_tab = 0;
	m_cursor = 0;
	m_remapSlot = -1;
}

SwitchMenuActions SwitchMenu::draw(SwitchMenuConfig& cfg, SwitchInput& input,
                                   const SwitchInputState& inp, float fps, float frameMs, bool hdActive,
                                   const SwitchGL& gl, bool gameLoaded, sf2ota::Updater* ota) {
	SwitchMenuActions act{};
	ImFont* titleFont = static_cast<ImFont*>(gl.titleFont());
	ImFont* smallFont = static_cast<ImFont*>(gl.smallFont());

	// HUD de FPS discreto (somente durante o jogo; alternavel no menu)
	if (cfg.showFps && gameLoaded) {
		ImGui::SetNextWindowPos(ImVec2(14.0f, 12.0f), ImGuiCond_Always);
		ImGui::SetNextWindowBgAlpha(0.62f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 5.0f));
		ImGui::Begin("##fps_hud", nullptr,
			ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
			ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
			ImGuiWindowFlags_NoNav);
		int texCnt = 0, quads = 0; float vramMB = 0.0f; bool onGpu = false;
		Sf2hdGpuStats(&texCnt, &vramMB, &quads, &onGpu);
		const char* modeStr = (onGpu && Sf2hdLitIsReady() && cfg.lightLevel > 0) ? "GPU+LUZ"
		                    : (onGpu ? "GPU" : (hdActive ? "CPU HD" : "CPS1"));
		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextColored(ImVec4(1.0f, 0.745f, 0.282f, 1.0f), "%.1f FPS", fps);
		ImGui::SameLine();
		ImGui::Text("(%.1f ms) | %s | %d tex (%.0f MB)", frameMs, modeStr, texCnt, vramMB);
		if (smallFont) ImGui::PopFont();
		ImGui::End();
		ImGui::PopStyleVar();
	}

	if (!m_open) return act;

	ImGuiIO& io = ImGui::GetIO();
	const float W = io.DisplaySize.x;
	const float H = io.DisplaySize.y;

	// Captura de botao para remapeamento
	if (m_remapSlot >= 0) {
#ifdef __SWITCH__
		uint64_t pressed = inp.p1ButtonsDown & ~(HidNpadButton_Up | HidNpadButton_Down |
		                                          HidNpadButton_Left | HidNpadButton_Right |
		                                          HidNpadButton_StickL | HidNpadButton_StickR);
		if (pressed) {
			uint64_t bit = pressed & (~pressed + 1ULL);
			auto& b = input.bindings();
			switch (m_remapSlot) {
				case 0: b.lp = bit; break;
				case 1: b.mp = bit; break;
				case 2: b.hp = bit; break;
				case 3: b.lk = bit; break;
				case 4: b.mk = bit; break;
				case 5: b.hk = bit; break;
				case 6: b.p3 = bit; break;
				case 7: b.k3 = bit; break;
				case 8: b.coin = bit; break;
				case 9: b.start = bit; break;
			}
			input.applyPreset(ControlPreset::Personalizado);
			act.configChanged = true;
			m_remapSlot = -1;
		}
#else
		m_remapSlot = -1;
#endif
	} else if (gameLoaded && inp.navBack && !ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId)) {
		m_open = false;
		return act;
	}

	// 1) Fundo estilo Launcher oficial SF2HD (poster-menu-1.jpg + vinheta escura elegante)
	ImDrawList* bg = ImGui::GetBackgroundDrawList();
	const uint32_t bgTex = gl.uiBgTex();
	if (bgTex && gl.uiBgW() > 0 && gl.uiBgH() > 0) {
		const float imgAsp = (float)gl.uiBgW() / (float)gl.uiBgH();
		const float scrAsp = W / H;
		ImVec2 uv0(0.0f, 0.0f), uv1(1.0f, 1.0f);
		if (scrAsp > imgAsp) {
			float v = (1.0f - imgAsp / scrAsp) * 0.5f;
			uv0.y = v; uv1.y = 1.0f - v;
		} else if (scrAsp < imgAsp) {
			float u = (1.0f - scrAsp / imgAsp) * 0.5f;
			uv0.x = u; uv1.x = 1.0f - u;
		}
		bg->AddImage((ImTextureID)(uintptr_t)bgTex, ImVec2(0, 0), ImVec2(W, H), uv0, uv1, IM_COL32(255, 255, 255, 165));
		bg->AddRectFilledMultiColor(ImVec2(0, 0), ImVec2(W, H),
			IM_COL32(6, 8, 14, 225), IM_COL32(6, 8, 14, 155),
			IM_COL32(6, 8, 14, 215), IM_COL32(6, 8, 14, 240));
	} else {
		bg->AddRectFilled(ImVec2(0, 0), ImVec2(W, H), IM_COL32(6, 8, 14, 215));
	}

	// 2) Janela principal em estilo Launcher PC (Sidebar esquerda + Painel direito)
	const float winW = std::min(W * 0.90f, 1140.0f);
	const float winH = std::min(H * 0.88f, 640.0f);
	const float winX = (W - winW) * 0.5f;
	const float winY = (H - winH) * 0.5f;

	ImGui::SetNextWindowPos(ImVec2(winX, winY), ImGuiCond_Always);
	ImGui::SetNextWindowSize(ImVec2(winW, winH), ImGuiCond_Always);
	ImGui::SetNextWindowBgAlpha(0.88f);

	ImGui::Begin("##sf2hd_pc_menu", nullptr,
		ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

	// === CABECALHO ESTILO LAUNCHER PC ===
	const uint32_t logoTex = gl.uiLogoTex();
	if (logoTex && gl.uiLogoW() > 0 && gl.uiLogoH() > 0) {
		const float lh = 56.0f;
		const float lw = lh * ((float)gl.uiLogoW() / (float)gl.uiLogoH());
		ImGui::Image((ImTextureID)(uintptr_t)logoTex, ImVec2(lw, lh));
		ImGui::SameLine(0.0f, 16.0f);
	}
	ImGui::BeginGroup();
	if (titleFont) ImGui::PushFont(titleFont);
	ImGui::TextColored(ImVec4(1.0f, 0.745f, 0.282f, 1.0f), "CHAMPION EDITION HD");
	if (titleFont) ImGui::PopFont();
	if (smallFont) ImGui::PushFont(smallFont);
	if (gameLoaded) {
		ImGui::TextColored(ImVec4(0.76f, 0.79f, 0.85f, 0.95f),
			"v1.0.7  ·  Nintendo Switch Port por Breno  ·  D-Pad / Analógico: Navegar  |  A: Confirmar  |  B / L3+R3: Voltar");
	} else {
		ImGui::TextColored(ImVec4(0.76f, 0.79f, 0.85f, 0.95f),
			"v1.0.7  ·  Launcher Oficial Switch (Port por Breno)  ·  Escolha um modo para carregar e jogar!");
	}
	if (smallFont) ImGui::PopFont();
	ImGui::EndGroup();

	ImGui::Spacing();
	ImGui::Separator();
	ImGui::Spacing();

	// === LAYOUT 2 COLUNAS: SIDEBAR ESQUERDA (PC LAUNCHER) + CONTEUDO A DIREITA ===
	const float sideW = std::min(winW * 0.28f, 300.0f);
	const float bodyH = winH - 118.0f;

	ImGui::BeginChild("##sidebar", ImVec2(sideW, bodyH), true);
	const char* navItems[6] = {
		"JOGAR & MODOS",
		"GRÁFICOS",
		"ÁUDIO & MÚSICA",
		"CONTROLES",
		gameLoaded ? "SISTEMA & OTA" : "ATUALIZAR & SOBRE",
		gameLoaded ? "VOLTAR AO JOGO" : "SAIR DO JOGO"
	};
	for (int i = 0; i < 6; ++i) {
		const bool selected = (m_tab == i && i < 5);
		if (selected) {
			ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(1.000f, 0.745f, 0.282f, 0.24f));
			ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.000f, 0.745f, 0.282f, 0.34f));
			ImGui::PushStyleColor(ImGuiCol_Text,          ImVec4(1.000f, 0.820f, 0.420f, 1.00f));
		} else if (i == 5) {
			ImGui::Spacing();
			ImGui::Separator();
			ImGui::Spacing();
			if (gameLoaded) {
				ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.14f, 0.34f, 0.22f, 0.85f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.20f, 0.48f, 0.30f, 0.95f));
				ImGui::PushStyleColor(ImGuiCol_Text,          ImVec4(0.95f, 0.98f, 0.95f, 1.00f));
			} else {
				ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.45f, 0.12f, 0.12f, 0.90f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.62f, 0.18f, 0.18f, 0.95f));
				ImGui::PushStyleColor(ImGuiCol_Text,          ImVec4(0.98f, 0.94f, 0.94f, 1.00f));
			}
		}
		ImVec2 pBtn = ImGui::GetCursorScreenPos();
		if (ImGui::Button(navItems[i], ImVec2(-1, 46.0f))) {
			if (i == 5) {
				if (gameLoaded) m_open = false;
				else act.quitApp = true;
			} else {
				m_tab = i;
				m_remapSlot = -1;
			}
		}
		if (selected) {
			// Barra dourada lateral esquerda exatamente como no launcher oficial
			ImGui::GetWindowDrawList()->AddRectFilled(
				ImVec2(pBtn.x, pBtn.y + 4.0f), ImVec2(pBtn.x + 5.0f, pBtn.y + 42.0f),
				IM_COL32(255, 190, 72, 255), 2.0f);
			ImGui::PopStyleColor(3);
		} else if (i == 5) {
			ImGui::PopStyleColor(3);
		}
	}

	ImGui::Spacing();
	if (smallFont) ImGui::PushFont(smallFont);
	if (gameLoaded) {
		const Sf2GameMode curM = Sf2hdModesCurrent();
		const char* modeLbl = curM == Sf2GameMode::Training ? "Treino"
		                    : (curM == Sf2GameMode::VersusLocal ? "Versus 2P" : "Arcade");
		ImGui::TextDisabled("Modo atual: %s", modeLbl);
		ImGui::TextDisabled("FPS: %.1f (%.1f ms)", fps, frameMs);
	} else {
		ImGui::TextColored(ImVec4(1.0f, 0.745f, 0.282f, 0.92f), "Pronto para iniciar");
		ImGui::TextDisabled("Engine e shaders carregam ao escolher o modo.");
	}
	if (smallFont) ImGui::PopFont();
	ImGui::EndChild();

	ImGui::SameLine(0.0f, 14.0f);

	// === PAINEL DIREITO ===
	ImGui::BeginChild("##content", ImVec2(0, bodyH), true);

	auto sectionTitle = [&](const char* txt) {
		if (titleFont) ImGui::PushFont(titleFont);
		ImGui::TextColored(ImVec4(1.0f, 0.745f, 0.282f, 1.0f), "%s", txt);
		if (titleFont) ImGui::PopFont();
		ImGui::Separator();
		ImGui::Spacing();
	};

	if (m_tab == 0) {
		// ======================== JOGAR & MODOS ========================
		sectionTitle("MODOS DE JOGO (SF2HD v1.0.7)");

		if (ImGui::Button("JOGAR SOLO — MODO ARCADE (1P / 2P CLÁSSICO)", ImVec2(-1, 48.0f))) {
			act.startArcade = true;
			m_open = false;
		}
		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextDisabled("Campanha arcade completa com os 12 lutadores, tela de seleção HD e finais.");
		if (smallFont) ImGui::PopFont();
		ImGui::Spacing();

		if (ImGui::Button("VERSUS LOCAL 2P — SELETOR DE CENÁRIO & REVANCHE", ImVec2(-1, 48.0f))) {
			act.startVersus = true;
			m_open = false;
		}
		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextDisabled("Partidas 1v1 locais com escolha de cenário, placar e revanche instantânea.");
		if (smallFont) ImGui::PopFont();
		ImGui::Spacing();

		if (ImGui::Button("MODO TREINO (ULGROT) — HITBOXES, FRAME DATA & TRIALS", ImVec2(-1, 48.0f))) {
			act.startTraining = true;
			m_open = false;
		}
		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextDisabled("Rival configurável, caixas de colisão, gravação de combos e desafios.");
		if (smallFont) ImGui::PopFont();

		ImGui::Spacing();
		ImGui::Separator();
		ImGui::Spacing();

		// Dificuldade CPU 1 a 8 (destaque da v1.0.6!)
		static const char* kDiffs[8] = {
			"1 — Muito Fácil", "2 — Fácil", "3 — Médio-Fácil", "4 — Normal (Arcade)",
			"5 — Difícil", "6 — Muito Difícil", "7 — Mestre", "8 — Campeão (Máximo)"
		};
		if (ImGui::Combo("Dificuldade da CPU (1 a 8)", &cfg.difficulty, kDiffs, 8)) {
			act.dipChanged = true; act.configChanged = true;
		}
		static const char* kSpeeds[6] = {
			"100% — Normal (Arcade Original)",
			"110% — Rápido +1",
			"120% — Rápido +2 (Hyper)",
			"130% — Rápido +3",
			"140% — Rápido +4",
			"150% — Turbo Máximo"
		};
		if (ImGui::Combo("Velocidade da Luta (Arcade / Versus)", &cfg.gameSpeed, kSpeeds, 6)) {
			act.configChanged = true;
		}
		if (ImGui::Checkbox("Free Play (Créditos Infinitos)", &cfg.freePlay)) {
			act.dipChanged = true; act.configChanged = true;
		}

	} else if (m_tab == 1) {
		// ======================== GRAFICOS ========================
		sectionTitle("GRÁFICOS & DESEMPENHO");

		static const char* kPresets[3] = {
			"Padrão Switch — 60 FPS sem Overclock (Luz MÉDIA + 720p Nativo)",
			"Máximo / Overclock — 1536x896 + Iluminação ALTA com Reflexos",
			"Economia de Bateria — Arte HD sem Iluminação Dinâmica"
		};
		if (ImGui::Combo("Perfil Rápido", &cfg.gfxPreset, kPresets, 3)) {
			if (cfg.gfxPreset == 0) {
				cfg.lightLevel = 1; cfg.hdActors = true; cfg.hdStage = true; cfg.stage3d = true; cfg.bilinear = true; cfg.vsync = true;
			} else if (cfg.gfxPreset == 1) {
				cfg.lightLevel = 2; cfg.hdActors = true; cfg.hdStage = true; cfg.stage3d = true; cfg.bilinear = true; cfg.vsync = true;
			} else {
				cfg.lightLevel = 0; cfg.hdActors = true; cfg.hdStage = true; cfg.stage3d = false; cfg.bilinear = true; cfg.vsync = true;
			}
			act.gfxChanged = true; act.configChanged = true;
		}

		ImGui::Spacing();
		static const char* kViews[3] = {
			"4:3 HD (Proporção Arcade Clássica)",
			"16:9 HD Widescreen (Tela Cheia Recomendada)",
			"Original Arcade 1992 (Pixel Art CPS1)"
		};
		if (ImGui::Combo("Formato de Tela", &cfg.viewMode, kViews, 3)) {
			act.gfxChanged = true; act.configChanged = true;
		}
		if (ImGui::Checkbox("Preencher 16:9 nos Menus, Seleção e Tela VS", &cfg.wideFillMenus)) {
			act.configChanged = true;
		}

		static const char* kLights[3] = {
			"Desligada (Máxima Bateria)",
			"MÉDIA — Sem Reflexos no Piso (Recomendado 60 FPS)",
			"ALTA — Luz Completa + Reflexos Planares (Ideal c/ Overclock)"
		};
		if (ImGui::Combo("Iluminação Dinâmica", &cfg.lightLevel, kLights, 3)) {
			act.gfxChanged = true; act.configChanged = true;
		}

		ImGui::Spacing();
		if (ImGui::Checkbox("Lutadores em HD", &cfg.hdActors))       { act.gfxChanged = true; act.configChanged = true; }
		ImGui::SameLine(0.0f, 24.0f);
		if (ImGui::Checkbox("Cenários em HD", &cfg.hdStage))         { act.gfxChanged = true; act.configChanged = true; }
		ImGui::SameLine(0.0f, 24.0f);
		if (ImGui::Checkbox("Cenários em 3D (v1.0.7)", &cfg.stage3d)) { act.gfxChanged = true; act.configChanged = true; }
		if (ImGui::Checkbox("Filtro Bilinear Suave", &cfg.bilinear)) { act.configChanged = true; }
		ImGui::SameLine(0.0f, 24.0f);
		if (ImGui::Checkbox("V-Sync (60 Hz)", &cfg.vsync))           { act.configChanged = true; }
		if (ImGui::Checkbox("Mostrar Contador de FPS na Tela", &cfg.showFps)) { act.configChanged = true; }

		ImGui::Spacing();
		ImGui::Separator();
		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextDisabled("GPU: Compositor %s  |  Shaders de Luz v1.0.7 %s  |  Cache binário ativo (shader_cache/)",
			Sf2hdGpuIsReady() ? "ATIVO" : "OFF",
			Sf2hdLitIsReady() ? "PRONTOS" : "CARREGANDO");
		if (smallFont) ImGui::PopFont();

	} else if (m_tab == 2) {
		// ======================== AUDIO & MUSICA ========================
		sectionTitle("ÁUDIO & TRILHA SONORA");

		if (ImGui::Checkbox("Trilha Sonora Remasterizada em HD (29 faixas MP3)", &cfg.hdMusic)) {
			act.audioChanged = true; act.configChanged = true;
		}
		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextDisabled("Desmarque para ouvir a trilha original do arcade (YM2151 + OKI MSM6295).");
		if (smallFont) ImGui::PopFont();

		ImGui::Spacing();
		if (ImGui::Checkbox("Música Própria por Cenário (sdmc:/switch/sf2hd/minha_musica/)", &cfg.customMusic)) {
			act.audioChanged = true; act.configChanged = true;
		}
		ImGui::SameLine(0.0f, 12.0f);
		if (ImGui::Button("Reescanear Pasta")) {
			Sf2MusicRescanCustom();
		}
		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextDisabled("Faixas encontradas: %d/12 (ex: Stage-Ryu.mp3, Stage-Ken.mp3, Stage-Chun-Li.mp3...)",
			Sf2MusicGetCustomCount());
		if (smallFont) ImGui::PopFont();

		ImGui::Spacing();
		int masterPct = (int)(cfg.masterVol * 100.0f + 0.5f);
		if (ImGui::SliderInt("Volume Geral", &masterPct, 0, 150, "%d%%")) {
			cfg.masterVol = (float)masterPct / 100.0f;
			act.audioChanged = true; act.configChanged = true;
		}
		int musicPct = (int)(cfg.musicVol * 100.0f + 0.5f);
		if (ImGui::SliderInt("Volume da Música HD", &musicPct, 0, 150, "%d%%")) {
			cfg.musicVol = (float)musicPct / 100.0f;
			act.audioChanged = true; act.configChanged = true;
		}
		ImGui::Spacing();
		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextDisabled("Mixagem com limitador suave transparente (sem distorção/clipping em picos).");
		if (smallFont) ImGui::PopFont();

	} else if (m_tab == 3) {
		// ======================== CONTROLES ========================
		sectionTitle("CONTROLES & REMAPEAMENTO (6 BOTÕES)");

		int presetIdx = (int)input.preset();
		static const char* kCtrlPresets[3] = {
			"Clássico Arcade (Y/X/R = Socos, B/A/ZR = Chutes, L=3P, ZL=3K)",
			"Moderno (Y/X/A = Fraco/Médio/Forte, B = Especial, R/ZR = 3P/3K)",
			"Personalizado"
		};
		if (ImGui::Combo("Layout de Controles", &presetIdx, kCtrlPresets, 3)) {
			input.applyPreset((ControlPreset)presetIdx);
			act.configChanged = true;
		}

		ImGui::Spacing();
		if (m_remapSlot >= 0) {
			ImGui::TextColored(ImVec4(1.0f, 0.745f, 0.282f, 1.0f),
				">> Pressione o novo botão no controle agora...");
		} else {
			if (smallFont) ImGui::PushFont(smallFont);
			ImGui::TextDisabled("Clique em qualquer comando abaixo para remapear (salvo automaticamente):");
			if (smallFont) ImGui::PopFont();
		}

		auto& b = input.bindings();
		struct Row { const char* label; uint64_t val; };
		Row rows[10] = {
			{"Soco Fraco (LP)",   b.lp},   {"Chute Fraco (LK)",  b.lk},
			{"Soco Médio (MP)",   b.mp},   {"Chute Médio (MK)",  b.mk},
			{"Soco Forte (HP)",   b.hp},   {"Chute Forte (HK)",  b.hk},
			{"Macro 3 Socos",     b.p3},   {"Macro 3 Chutes",    b.k3},
			{"Ficha (Coin)",      b.coin}, {"Start",             b.start},
		};
		const int origIdx[10] = { 0, 3, 1, 4, 2, 5, 6, 7, 8, 9 };
		const float colW = (ImGui::GetContentRegionAvail().x - 12.0f) * 0.5f;
		for (int i = 0; i < 10; ++i) {
			if (i & 1) ImGui::SameLine(0.0f, 12.0f);
			int slot = origIdx[i];
			char btnTxt[96];
			if (m_remapSlot == slot)
				snprintf(btnTxt, sizeof(btnTxt), "%s: [AGUARDANDO...]##r%d", rows[i].label, slot);
			else
				snprintf(btnTxt, sizeof(btnTxt), "%s: [%s]##r%d", rows[i].label, SwitchInput::buttonName(rows[i].val), slot);
			if (ImGui::Button(btnTxt, ImVec2(colW, 40.0f))) {
				m_remapSlot = slot;
			}
		}

	} else if (m_tab == 4) {
		// ======================== SISTEMA, OTA & SOBRE ========================
		sectionTitle(gameLoaded ? "SISTEMA, ESTADO & ATUALIZADOR OTA" : "ATUALIZADOR OTA & SOBRE");

		if (gameLoaded) {
			if (ImGui::Button("Inserir Ficha (P1 Coin)", ImVec2(-1, 42.0f))) {
				act.insertCoinP1 = true;
				m_open = false;
			}
			ImGui::Spacing();
			const float halfW = (ImGui::GetContentRegionAvail().x - 12.0f) * 0.5f;
			if (ImGui::Button("Salvar Estado Rápido (RAM)", ImVec2(halfW, 42.0f))) {
				act.quickSave = true;
				m_open = false;
			}
			ImGui::SameLine(0.0f, 12.0f);
			if (ImGui::Button(Sf2hdHasQuickSave() ? "Carregar Estado Rápido" : "Carregar Estado (Vazio)", ImVec2(halfW, 42.0f))) {
				act.quickLoad = true;
				m_open = false;
			}
			ImGui::Spacing();
			if (ImGui::Button("Reiniciar Máquina Arcade", ImVec2(-1, 42.0f))) {
				act.resetMachine = true;
				m_open = false;
			}
			ImGui::Spacing();
			ImGui::Separator();
			ImGui::Spacing();
		}

		// --- Atualizador OTA em Português (GitHub Releases) ---
		if (ota) {
			sf2ota::Snapshot snap = ota->snapshot();
			ImGui::TextColored(ImVec4(1.0f, 0.745f, 0.282f, 1.0f),
				"ATUALIZADOR ONLINE (OTA)  —  Versão instalada: v%s", snap.installed_ver.c_str());
			if (smallFont) ImGui::PushFont(smallFont);
			ImGui::TextWrapped("%s", snap.status_msg.c_str());
			if (!snap.remote_notes.empty() && (snap.state == sf2ota::State::Available || snap.state == sf2ota::State::Done)) {
				ImGui::TextColored(ImVec4(0.76f, 0.88f, 1.0f, 0.95f), "Novidades: %s", snap.remote_notes.c_str());
			}
			if (smallFont) ImGui::PopFont();
			ImGui::Spacing();

			if (snap.state == sf2ota::State::Downloading) {
				float frac = (snap.dl_total > 1.0) ? (float)(snap.dl_now / snap.dl_total) : 0.0f;
				char progTxt[64];
				if (snap.dl_total > 1.0)
					snprintf(progTxt, sizeof(progTxt), "%.1f / %.1f MB (%.0f%%)", snap.dl_now / 1048576.0, snap.dl_total / 1048576.0, frac * 100.0f);
				else
					snprintf(progTxt, sizeof(progTxt), "%.1f MB baixados...", snap.dl_now / 1048576.0);
				ImGui::ProgressBar(frac, ImVec2(-1, 24.0f), progTxt);
				ImGui::Spacing();
				if (ImGui::Button("Cancelar Download", ImVec2(-1, 40.0f))) ota->cancel();
			} else if (snap.state == sf2ota::State::Checking || snap.state == sf2ota::State::Installing) {
				ImGui::BeginDisabled(true);
				ImGui::Button(snap.state == sf2ota::State::Checking ? "Verificando no GitHub..." : "Instalando atualização...", ImVec2(-1, 42.0f));
				ImGui::EndDisabled();
			} else if (snap.state == sf2ota::State::Available) {
				ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.14f, 0.42f, 0.24f, 0.92f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.20f, 0.56f, 0.32f, 0.98f));
				char dlBtn[96];
				snprintf(dlBtn, sizeof(dlBtn), "Baixar e Instalar v%s", snap.remote_ver.c_str());
				if (ImGui::Button(dlBtn, ImVec2(-1, 44.0f))) ota->start_download();
				ImGui::PopStyleColor(2);
			} else if (snap.state == sf2ota::State::Done) {
				ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.14f, 0.42f, 0.24f, 0.92f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.20f, 0.56f, 0.32f, 0.98f));
				if (ImGui::Button("Sair para Aplicar a Atualização", ImVec2(-1, 44.0f))) act.quitApp = true;
				ImGui::PopStyleColor(2);
			} else {
				if (ImGui::Button("Verificar Atualizações no GitHub", ImVec2(-1, 42.0f))) ota->start_check(false);
			}
			ImGui::Spacing();
			ImGui::Separator();
			ImGui::Spacing();
		}

		if (gameLoaded) {
			ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.45f, 0.12f, 0.12f, 0.90f));
			ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.62f, 0.18f, 0.18f, 0.95f));
			if (ImGui::Button("Sair para o Homebrew Menu / Home", ImVec2(-1, 44.0f))) {
				act.quitApp = true;
			}
			ImGui::PopStyleColor(2);
			ImGui::Spacing();
		} else {
			if (smallFont) ImGui::PushFont(smallFont);
			ImGui::TextWrapped("Street Fighter II' Champion Edition HD (v1.0.7) rodando nativamente no Nintendo Switch com OpenGL 4.5, Placar HD + Contador de Combos, Globo 3D, Seleção Colmeia, Modo Treino (Ulgrot) e trilha sonora HD.");
			ImGui::TextDisabled("Dica: durante a luta, pressione L3 + R3 (os dois analógicos) para abrir o menu de pausa.");
			if (smallFont) ImGui::PopFont();
			ImGui::Spacing();
		}

		if (smallFont) ImGui::PushFont(smallFont);
		ImGui::TextDisabled("Créditos: Street Fighter II' CE (Capcom)  ·  SF2HD v1.0.7 (Alex Cruz)  ·  Modo Treino (Ulgrot)");
		ImGui::TextDisabled("FinalBurn Neo (Fightcade)  ·  Port Nativo Nintendo Switch por Breno.");
		if (smallFont) ImGui::PopFont();
	}

	ImGui::EndChild();
	ImGui::End();
	return act;
}
