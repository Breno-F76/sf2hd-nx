// Persistent INI configuration for SF2CE HD Switch (sdmc:/switch/sf2hd/sf2hd_switch.ini)
#include "switch_config.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

bool SwitchConfigLoad(SwitchMenuConfig& cfg, SwitchInput& input, const char* path) {
	FILE* f = fopen(path, "r");
	if (!f) return false;

	int cfgVer = 1;
	int ctrlPreset = 0;
	auto bm = input.bindings();
	bool customBindings = false;

	char line[256];
	while (fgets(line, sizeof(line), f)) {
		char* nl = strpbrk(line, "\r\n");
		if (nl) *nl = 0;
		if (!line[0] || line[0] == '#' || line[0] == ';') continue;
		char* eq = strchr(line, '=');
		if (!eq) continue;
		*eq = 0;
		const char* k = line;
		const char* v = eq + 1;

		if      (strcmp(k, "cfg_ver") == 0)         cfgVer            = atoi(v);
		else if (strcmp(k, "gfx_preset") == 0)      cfg.gfxPreset     = std::clamp(atoi(v), 0, 2);
		else if (strcmp(k, "view_mode") == 0)       cfg.viewMode      = std::clamp(atoi(v), 0, 2);
		else if (strcmp(k, "wide_fill_menus") == 0) cfg.wideFillMenus = atoi(v) != 0;
		else if (strcmp(k, "light_level") == 0)     cfg.lightLevel    = std::clamp(atoi(v), 0, 2);
		else if (strcmp(k, "hd_actors") == 0)   cfg.hdActors   = atoi(v) != 0;
		else if (strcmp(k, "hd_stage") == 0)    cfg.hdStage    = atoi(v) != 0;
		else if (strcmp(k, "stage_3d") == 0)    cfg.stage3d    = atoi(v) != 0;
		else if (strcmp(k, "bilinear") == 0)    cfg.bilinear   = atoi(v) != 0;
		else if (strcmp(k, "vsync") == 0)       cfg.vsync      = atoi(v) != 0;
		else if (strcmp(k, "show_fps") == 0)    cfg.showFps    = atoi(v) != 0;
		else if (strcmp(k, "hd_music") == 0)    cfg.hdMusic    = atoi(v) != 0;
		else if (strcmp(k, "custom_music") == 0) cfg.customMusic = atoi(v) != 0;
		else if (strcmp(k, "master_vol") == 0)  cfg.masterVol  = std::clamp((float)atof(v), 0.0f, 1.5f);
		else if (strcmp(k, "music_vol") == 0)   cfg.musicVol   = std::clamp((float)atof(v), 0.0f, 1.5f);
		else if (strcmp(k, "difficulty") == 0)  cfg.difficulty = std::clamp(atoi(v), 0, 7);
		else if (strcmp(k, "game_speed") == 0)  cfg.gameSpeed  = std::clamp(atoi(v), 0, 5);
		else if (strcmp(k, "free_play") == 0)   cfg.freePlay   = atoi(v) != 0;
		else if (strcmp(k, "ctrl_preset") == 0) ctrlPreset     = std::clamp(atoi(v), 0, 2);
		else if (strcmp(k, "btn_lp") == 0)    { bm.lp    = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_mp") == 0)    { bm.mp    = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_hp") == 0)    { bm.hp    = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_lk") == 0)    { bm.lk    = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_mk") == 0)    { bm.mk    = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_hk") == 0)    { bm.hk    = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_p3") == 0)    { bm.p3    = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_k3") == 0)    { bm.k3    = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_coin") == 0)  { bm.coin  = strtoull(v, nullptr, 16); customBindings = true; }
		else if (strcmp(k, "btn_start") == 0) { bm.start = strtoull(v, nullptr, 16); customBindings = true; }
	}
	fclose(f);

	if (ctrlPreset == 0) input.applyPreset(ControlPreset::Classico);
	else if (ctrlPreset == 1) input.applyPreset(ControlPreset::Moderno);
	else {
		input.applyPreset(ControlPreset::Personalizado);
		if (customBindings) input.bindings() = bm;
	}
	// Migrate old v1 test config so Widescreen + FPS HUD + Media lighting apply cleanly
	if (cfgVer < 2) {
		cfg.viewMode = 1;
		cfg.wideFillMenus = true;
		cfg.showFps = true;
		cfg.lightLevel = 1;
		SwitchConfigSave(cfg, input, path);
	}
	return true;
}

bool SwitchConfigSave(const SwitchMenuConfig& cfg, const SwitchInput& input, const char* path) {
	std::string tmp = std::string(path) + ".tmp";
	FILE* f = fopen(tmp.c_str(), "w");
	if (!f) return false;

	const auto& bm = input.bindings();
	fprintf(f, "# Street Fighter II' CE HD Switch — Configuracoes (Port por Breno)\n");
	fprintf(f, "cfg_ver=2\n");
	fprintf(f, "gfx_preset=%d\n",      cfg.gfxPreset);
	fprintf(f, "view_mode=%d\n",       cfg.viewMode);
	fprintf(f, "wide_fill_menus=%d\n", cfg.wideFillMenus ? 1 : 0);
	fprintf(f, "light_level=%d\n",     cfg.lightLevel);
	fprintf(f, "hd_actors=%d\n",   cfg.hdActors ? 1 : 0);
	fprintf(f, "hd_stage=%d\n",    cfg.hdStage ? 1 : 0);
	fprintf(f, "stage_3d=%d\n",    cfg.stage3d ? 1 : 0);
	fprintf(f, "bilinear=%d\n",    cfg.bilinear ? 1 : 0);
	fprintf(f, "vsync=%d\n",       cfg.vsync ? 1 : 0);
	fprintf(f, "show_fps=%d\n",    cfg.showFps ? 1 : 0);
	fprintf(f, "hd_music=%d\n",    cfg.hdMusic ? 1 : 0);
	fprintf(f, "custom_music=%d\n", cfg.customMusic ? 1 : 0);
	fprintf(f, "master_vol=%.3f\n", cfg.masterVol);
	fprintf(f, "music_vol=%.3f\n",  cfg.musicVol);
	fprintf(f, "difficulty=%d\n",  cfg.difficulty);
	fprintf(f, "game_speed=%d\n",  cfg.gameSpeed);
	fprintf(f, "free_play=%d\n",   cfg.freePlay ? 1 : 0);
	fprintf(f, "ctrl_preset=%d\n", (int)input.preset());
	fprintf(f, "btn_lp=%llx\n",    (unsigned long long)bm.lp);
	fprintf(f, "btn_mp=%llx\n",    (unsigned long long)bm.mp);
	fprintf(f, "btn_hp=%llx\n",    (unsigned long long)bm.hp);
	fprintf(f, "btn_lk=%llx\n",    (unsigned long long)bm.lk);
	fprintf(f, "btn_mk=%llx\n",    (unsigned long long)bm.mk);
	fprintf(f, "btn_hk=%llx\n",    (unsigned long long)bm.hk);
	fprintf(f, "btn_p3=%llx\n",    (unsigned long long)bm.p3);
	fprintf(f, "btn_k3=%llx\n",    (unsigned long long)bm.k3);
	fprintf(f, "btn_coin=%llx\n",  (unsigned long long)bm.coin);
	fprintf(f, "btn_start=%llx\n", (unsigned long long)bm.start);

	bool ok = ferror(f) == 0;
	fclose(f);
	if (ok) {
		remove(path);
		rename(tmp.c_str(), path);
	} else {
		remove(tmp.c_str());
	}
	return ok;
}
