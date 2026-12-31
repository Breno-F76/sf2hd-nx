#pragma once
#include "switch_menu.h"
#include "switch_input.h"

bool SwitchConfigLoad(SwitchMenuConfig& cfg, SwitchInput& input, const char* path = "sf2hd_switch.ini");
bool SwitchConfigSave(const SwitchMenuConfig& cfg, const SwitchInput& input, const char* path = "sf2hd_switch.ini");
