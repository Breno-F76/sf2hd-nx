// Phase 3: Embedded Lua 5.1 Training Mode (Ulgrot) + Versus Local 2P + FBNeo Savestate Engine
// for Street Fighter II' CE HD — Nintendo Switch (Port por Breno).
#include "switch_modes.h"
#include "switch_vfs.h"
#include "imgui.h"

#include "burnint.h"
#include "cps.h"
#include "zlib.h"

extern "C" {
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
}

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

// Exports from sf2hd_fbneo.cpp & sf2hd_music_switch.cpp & fbneo_switch_host.cpp
extern int  Sf2hdWideView();
extern void Sf2hdZoomGeometry(float* zoom, float* anchor, float* phase);
extern float Sf2hdPresentAnchor(float crop);
extern void Sf2hdResetCamera();
extern int  Sf2hdWideWanted();
extern const char* Sf2hdLanguageCode();
extern "C" void Sf2MusicRestore();
extern void FbneoSwitchReset();

// CPS1 input bytes
extern unsigned char CpsInp000[8];
extern unsigned char CpsInp001[8];
extern unsigned char CpsInp018[8];
extern unsigned char CpsInp177[8];

namespace {

// =========================================================================
// 1. FBNeo-Compatible Savestate Engine (RAM & FB1/FS1 .fs files)
// =========================================================================
std::vector<uint8_t>* g_ssBuf = nullptr;
size_t g_ssOff = 0;

static INT32 __cdecl cbSaveMem(struct BurnArea* pba) {
	if (!g_ssBuf || !pba || !pba->Data || pba->nLen == 0) return 0;
	const uint8_t* p = reinterpret_cast<const uint8_t*>(pba->Data);
	g_ssBuf->insert(g_ssBuf->end(), p, p + pba->nLen);
	return 0;
}

static INT32 __cdecl cbLoadMem(struct BurnArea* pba) {
	if (!g_ssBuf || !pba || !pba->Data || pba->nLen == 0) return 0;
	if (g_ssOff + pba->nLen > g_ssBuf->size()) return 1;
	memcpy(pba->Data, g_ssBuf->data() + g_ssOff, pba->nLen);
	g_ssOff += pba->nLen;
	return 0;
}

static uint32_t readU32LE(const uint8_t* p) {
	return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static void writeU32LE(FILE* f, uint32_t v) {
	uint8_t b[4] = { (uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24) };
	fwrite(b, 1, 4, f);
}

static void postStateLoadRefresh() {
	BurnRecalcPal();
	Sf2MusicRestore();
	Sf2hdResetCamera();
}

// =========================================================================
// 2. Shared State & Toast
// =========================================================================
Sf2GameMode g_mode = Sf2GameMode::Arcade;
std::vector<uint8_t> g_quickSlot;
std::string g_toastText;
int g_toastFrames = 0;

// =========================================================================
// 3. Embedded Lua 5.1 Host for Training Mode (Ulgrot sf2ce_training.lua)
// =========================================================================
struct LuaGuiCmd {
	enum Kind { BOX, LINE, PIXEL, TEXT } kind;
	float x0, y0, x1, y1;
	uint32_t colFill;   // IM_COL32 (ABGR)
	uint32_t colBorder; // IM_COL32 (ABGR)
	std::string text;
	bool worldLayer;
};

struct LuaHost {
	lua_State* L = nullptr;
	lua_State* co = nullptr; // main script coroutine for emu.frameadvance()
	int coRef = LUA_NOREF;
	bool coDone = false;
	int refBefore = LUA_NOREF;
	int refAfter  = LUA_NOREF;
	int refGui    = LUA_NOREF;
	bool wantQuit = false;
	bool worldLayer = false;

	std::vector<LuaGuiCmd> guiCmds;
	std::vector<std::vector<uint8_t>> memSlots;

	// Joypad override from joypad.set() applied right before FBNeo frame
	bool hasOverride = false;
	std::unordered_map<std::string, int> overrideBtns;
} g_lua;

static std::string normalizePath(const char* p) {
	if (!p) return "";
	std::string s(p);
	for (char& ch : s) if (ch == '\\') ch = '/';
	return s;
}

static uint32_t parseLuaColor(lua_State* L, int idx, uint32_t defCol) {
	if (lua_isnoneornil(L, idx)) return defCol;
	uint32_t r = 255, g = 255, b = 255, a = 255;
	if (lua_type(L, idx) == LUA_TNUMBER) {
		uint32_t v = (uint32_t)(int64_t)lua_tonumber(L, idx);
		r = (v >> 24) & 0xFF;
		g = (v >> 16) & 0xFF;
		b = (v >>  8) & 0xFF;
		a = (v      ) & 0xFF;
		return IM_COL32(r, g, b, a);
	}
	if (lua_type(L, idx) == LUA_TSTRING) {
		const char* s = lua_tostring(L, idx);
		if (!s || !s[0]) return defCol;
		if (s[0] == '#') {
			size_t len = strlen(s + 1);
			unsigned long v = strtoul(s + 1, nullptr, 16);
			if (len == 6) {
				r = (v >> 16) & 0xFF; g = (v >> 8) & 0xFF; b = v & 0xFF; a = 255;
			} else if (len == 8) {
				r = (v >> 24) & 0xFF; g = (v >> 16) & 0xFF; b = (v >> 8) & 0xFF; a = v & 0xFF;
			}
			return IM_COL32(r, g, b, a);
		}
		if (strcasecmp(s, "clear") == 0 || strcasecmp(s, "transparent") == 0) return IM_COL32(0, 0, 0, 0);
		if (strcasecmp(s, "white") == 0)   return IM_COL32(255, 255, 255, 255);
		if (strcasecmp(s, "black") == 0)   return IM_COL32(0, 0, 0, 255);
		if (strcasecmp(s, "red") == 0)     return IM_COL32(255, 48, 48, 255);
		if (strcasecmp(s, "green") == 0)   return IM_COL32(48, 255, 48, 255);
		if (strcasecmp(s, "blue") == 0)    return IM_COL32(64, 140, 255, 255);
		if (strcasecmp(s, "yellow") == 0)  return IM_COL32(255, 240, 48, 255);
		if (strcasecmp(s, "cyan") == 0)    return IM_COL32(48, 240, 255, 255);
		if (strcasecmp(s, "magenta") == 0) return IM_COL32(255, 64, 240, 255);
		if (strcasecmp(s, "orange") == 0)  return IM_COL32(255, 160, 32, 255);
		if (strcasecmp(s, "gray") == 0 || strcasecmp(s, "grey") == 0) return IM_COL32(160, 160, 160, 255);
	}
	return defCol;
}

// CPS1 joypad mapping table matching FBNeo Lua input names
struct PadEntry { const char* name; unsigned char* ptr; };
static const PadEntry kPadEntries[] = {
	{ "P1 Coin",         &CpsInp018[0] },
	{ "P1 Start",        &CpsInp018[4] },
	{ "P1 Right",        &CpsInp001[0] },
	{ "P1 Left",         &CpsInp001[1] },
	{ "P1 Down",         &CpsInp001[2] },
	{ "P1 Up",           &CpsInp001[3] },
	{ "P1 Weak Punch",   &CpsInp001[4] },
	{ "P1 Medium Punch", &CpsInp001[5] },
	{ "P1 Strong Punch", &CpsInp001[6] },
	{ "P1 Weak Kick",    &CpsInp177[0] },
	{ "P1 Medium Kick",  &CpsInp177[1] },
	{ "P1 Strong Kick",  &CpsInp177[2] },
	{ "P2 Coin",         &CpsInp018[1] },
	{ "P2 Start",        &CpsInp018[5] },
	{ "P2 Right",        &CpsInp000[0] },
	{ "P2 Left",         &CpsInp000[1] },
	{ "P2 Down",         &CpsInp000[2] },
	{ "P2 Up",           &CpsInp000[3] },
	{ "P2 Weak Punch",   &CpsInp000[4] },
	{ "P2 Medium Punch", &CpsInp000[5] },
	{ "P2 Strong Punch", &CpsInp000[6] },
	{ "P2 Weak Kick",    &CpsInp177[4] },
	{ "P2 Medium Kick",  &CpsInp177[5] },
	{ "P2 Strong Kick",  &CpsInp177[6] },
};

// Path-normalizing wrappers for dofile / loadfile / io.open so Windows backslashes work on Switch SD!
static int l_dofile_norm(lua_State* L) {
	const char* raw = luaL_optstring(L, 1, nullptr);
	std::string p = normalizePath(raw);
	int n = lua_gettop(L);
	if (luaL_loadfile(L, p.empty() ? nullptr : p.c_str()) != 0) return lua_error(L);
	lua_call(L, 0, LUA_MULTRET);
	return lua_gettop(L) - n;
}
static int l_loadfile_norm(lua_State* L) {
	const char* raw = luaL_optstring(L, 1, nullptr);
	std::string p = normalizePath(raw);
	if (luaL_loadfile(L, p.empty() ? nullptr : p.c_str()) == 0) return 1;
	lua_pushnil(L);
	lua_insert(L, -2);
	return 2;
}
static int l_io_open_norm(lua_State* L) {
	const char* raw = luaL_checkstring(L, 1);
	const char* mode = luaL_optstring(L, 2, "r");
	std::string p = normalizePath(raw);
	lua_pushvalue(L, lua_upvalueindex(1));
	lua_pushstring(L, p.c_str());
	lua_pushstring(L, mode);
	lua_call(L, 2, 2);
	return 2;
}

// memory.*
static uint8_t m68kRead8(uint32_t addr) {
	SekOpen(0);
	uint8_t v = SekReadByte(addr);
	SekClose();
	return v;
}
static uint16_t m68kRead16(uint32_t addr) {
	SekOpen(0);
	uint16_t v = SekReadWord(addr);
	SekClose();
	return v;
}
static uint32_t m68kRead32(uint32_t addr) {
	SekOpen(0);
	uint32_t hi = SekReadWord(addr);
	uint32_t lo = SekReadWord(addr + 2);
	SekClose();
	return (hi << 16) | lo;
}
static void m68kWrite8(uint32_t addr, uint8_t v) {
	SekOpen(0);
	SekWriteByte(addr, v);
	SekClose();
}
static void m68kWrite16(uint32_t addr, uint16_t v) {
	SekOpen(0);
	SekWriteWord(addr, v);
	SekClose();
}

static int l_mem_rb(lua_State* L)  { lua_pushinteger(L, m68kRead8((uint32_t)luaL_checkinteger(L, 1))); return 1; }
static int l_mem_rbs(lua_State* L) { lua_pushinteger(L, (int8_t)m68kRead8((uint32_t)luaL_checkinteger(L, 1))); return 1; }
static int l_mem_rw(lua_State* L)  { lua_pushinteger(L, m68kRead16((uint32_t)luaL_checkinteger(L, 1))); return 1; }
static int l_mem_rws(lua_State* L) { lua_pushinteger(L, (int16_t)m68kRead16((uint32_t)luaL_checkinteger(L, 1))); return 1; }
static int l_mem_rd(lua_State* L)  { lua_pushnumber(L, (lua_Number)m68kRead32((uint32_t)luaL_checkinteger(L, 1))); return 1; }
static int l_mem_wb(lua_State* L)  { m68kWrite8((uint32_t)luaL_checkinteger(L, 1), (uint8_t)luaL_checkinteger(L, 2)); return 0; }
static int l_mem_ww(lua_State* L)  { m68kWrite16((uint32_t)luaL_checkinteger(L, 1), (uint16_t)luaL_checkinteger(L, 2)); return 0; }

// emu.*
static int l_emu_frameadvance(lua_State* L) { return lua_yield(L, 0); }
static int l_emu_framecount(lua_State* L)   { lua_pushinteger(L, (lua_Integer)nCurrentFrame); return 1; }
static int l_emu_romname(lua_State* L)      { lua_pushstring(L, "sf2ce"); return 1; }
static int l_emu_registerbefore(lua_State* L) {
	if (g_lua.refBefore != LUA_NOREF) { luaL_unref(L, LUA_REGISTRYINDEX, g_lua.refBefore); g_lua.refBefore = LUA_NOREF; }
	if (lua_isfunction(L, 1)) { lua_pushvalue(L, 1); g_lua.refBefore = luaL_ref(L, LUA_REGISTRYINDEX); }
	return 0;
}
static int l_emu_registerafter(lua_State* L) {
	if (g_lua.refAfter != LUA_NOREF) { luaL_unref(L, LUA_REGISTRYINDEX, g_lua.refAfter); g_lua.refAfter = LUA_NOREF; }
	if (lua_isfunction(L, 1)) { lua_pushvalue(L, 1); g_lua.refAfter = luaL_ref(L, LUA_REGISTRYINDEX); }
	return 0;
}

// joypad.* & input.*
static int l_joypad_get(lua_State* L) {
	lua_newtable(L);
	for (const auto& e : kPadEntries) {
		lua_pushboolean(L, (*e.ptr) != 0);
		lua_setfield(L, -2, e.name);
	}
	return 1;
}
static int l_joypad_set(lua_State* L) {
	int tblIdx = lua_istable(L, 1) ? 1 : (lua_istable(L, 2) ? 2 : 0);
	if (!tblIdx) return 0;
	g_lua.hasOverride = true;
	lua_pushnil(L);
	while (lua_next(L, tblIdx) != 0) {
		if (lua_type(L, -2) == LUA_TSTRING) {
			const char* k = lua_tostring(L, -2);
			int v = lua_isboolean(L, -1) ? (lua_toboolean(L, -1) ? 1 : 0)
			      : (lua_isnumber(L, -1) ? (lua_tonumber(L, -1) != 0 ? 1 : 0) : -1);
			if (v >= 0) g_lua.overrideBtns[k] = v;
		}
		lua_pop(L, 1);
	}
	return 0;
}
static int l_input_get(lua_State* L) { lua_newtable(L); return 1; }
static int l_input_registerhotkey(lua_State* L) { (void)L; return 0; }

// savestate.*
static int l_ss_create(lua_State* L) {
	if (lua_type(L, 1) == LUA_TSTRING) {
		// Return normalized path string as handle
		std::string p = normalizePath(lua_tostring(L, 1));
		lua_pushstring(L, p.c_str());
		return 1;
	}
	int id = (int)g_lua.memSlots.size() + 1;
	g_lua.memSlots.emplace_back();
	lua_pushinteger(L, id);
	return 1;
}
static int l_ss_save(lua_State* L) {
	if (lua_type(L, 1) == LUA_TSTRING) {
		std::string p = normalizePath(lua_tostring(L, 1));
		lua_pushboolean(L, Sf2hdSaveStateFile(p.c_str()) ? 1 : 0);
		return 1;
	}
	int id = (int)luaL_checkinteger(L, 1);
	if (id >= 1 && id <= (int)g_lua.memSlots.size()) {
		lua_pushboolean(L, Sf2hdSaveStateMemory(g_lua.memSlots[id - 1]) ? 1 : 0);
		return 1;
	}
	lua_pushboolean(L, 0);
	return 1;
}
static int l_ss_load(lua_State* L) {
	if (lua_type(L, 1) == LUA_TSTRING) {
		std::string p = normalizePath(lua_tostring(L, 1));
		lua_pushboolean(L, Sf2hdLoadStateFile(p.c_str()) ? 1 : 0);
		return 1;
	}
	int id = (int)luaL_checkinteger(L, 1);
	if (id >= 1 && id <= (int)g_lua.memSlots.size()) {
		lua_pushboolean(L, Sf2hdLoadStateMemory(g_lua.memSlots[id - 1]) ? 1 : 0);
		return 1;
	}
	lua_pushboolean(L, 0);
	return 1;
}

// gui.*
static int l_gui_register(lua_State* L) {
	if (g_lua.refGui != LUA_NOREF) { luaL_unref(L, LUA_REGISTRYINDEX, g_lua.refGui); g_lua.refGui = LUA_NOREF; }
	if (lua_isfunction(L, 1)) { lua_pushvalue(L, 1); g_lua.refGui = luaL_ref(L, LUA_REGISTRYINDEX); }
	return 0;
}
static int l_gui_box(lua_State* L) {
	LuaGuiCmd c{};
	c.kind = LuaGuiCmd::BOX;
	c.x0 = (float)luaL_checknumber(L, 1);
	c.y0 = (float)luaL_checknumber(L, 2);
	c.x1 = (float)luaL_checknumber(L, 3);
	c.y1 = (float)luaL_checknumber(L, 4);
	c.colFill   = parseLuaColor(L, 5, IM_COL32(255, 255, 255, 64));
	c.colBorder = parseLuaColor(L, 6, c.colFill);
	c.worldLayer = g_lua.worldLayer;
	g_lua.guiCmds.push_back(std::move(c));
	return 0;
}
static int l_gui_line(lua_State* L) {
	LuaGuiCmd c{};
	c.kind = LuaGuiCmd::LINE;
	c.x0 = (float)luaL_checknumber(L, 1);
	c.y0 = (float)luaL_checknumber(L, 2);
	c.x1 = (float)luaL_checknumber(L, 3);
	c.y1 = (float)luaL_checknumber(L, 4);
	c.colFill = parseLuaColor(L, 5, IM_COL32(255, 255, 255, 255));
	c.worldLayer = g_lua.worldLayer;
	g_lua.guiCmds.push_back(std::move(c));
	return 0;
}
static int l_gui_pixel(lua_State* L) {
	LuaGuiCmd c{};
	c.kind = LuaGuiCmd::PIXEL;
	c.x0 = (float)luaL_checknumber(L, 1);
	c.y0 = (float)luaL_checknumber(L, 2);
	c.colFill = parseLuaColor(L, 3, IM_COL32(255, 255, 255, 255));
	c.worldLayer = g_lua.worldLayer;
	g_lua.guiCmds.push_back(std::move(c));
	return 0;
}
static int l_gui_text(lua_State* L) {
	LuaGuiCmd c{};
	c.kind = LuaGuiCmd::TEXT;
	c.x0 = (float)luaL_checknumber(L, 1);
	c.y0 = (float)luaL_checknumber(L, 2);
	const char* s = lua_tostring(L, 3);
	c.text = s ? s : "";
	c.colFill   = parseLuaColor(L, 4, IM_COL32(255, 255, 255, 255));
	c.colBorder = parseLuaColor(L, 5, IM_COL32(0, 0, 0, 180));
	c.worldLayer = g_lua.worldLayer;
	if (!c.text.empty()) g_lua.guiCmds.push_back(std::move(c));
	return 0;
}
static int l_gui_gdoverlay(lua_State* L) { (void)L; return 0; }

// sf2hd.*
static int l_sf2hd_layer(lua_State* L) {
	const char* s = luaL_optstring(L, 1, "screen");
	g_lua.worldLayer = (s && strcmp(s, "world") == 0);
	return 0;
}
static int l_sf2hd_estilo(lua_State* L)   { (void)L; return 0; }
static int l_sf2hd_hd(lua_State* L)       { lua_pushboolean(L, 1); return 1; }
static int l_sf2hd_wide(lua_State* L)     { lua_pushboolean(L, Sf2hdWideWanted() ? 1 : 0); return 1; }
static int l_sf2hd_language(lua_State* L) { lua_pushstring(L, Sf2hdLanguageCode()); return 1; }
static int l_sf2hd_quit(lua_State* L)     { g_lua.wantQuit = true; lua_pushboolean(L, 1); return 1; }
static int l_sf2hd_shot(lua_State* L)     { (void)L; return 0; }

// bit.*
static int l_bit_band(lua_State* L) {
	uint32_t r = (uint32_t)(int64_t)luaL_checknumber(L, 1);
	for (int i = 2; i <= lua_gettop(L); ++i) r &= (uint32_t)(int64_t)luaL_checknumber(L, i);
	lua_pushnumber(L, (lua_Number)r); return 1;
}
static int l_bit_bor(lua_State* L) {
	uint32_t r = (uint32_t)(int64_t)luaL_checknumber(L, 1);
	for (int i = 2; i <= lua_gettop(L); ++i) r |= (uint32_t)(int64_t)luaL_checknumber(L, i);
	lua_pushnumber(L, (lua_Number)r); return 1;
}
static int l_bit_bxor(lua_State* L) {
	uint32_t r = (uint32_t)(int64_t)luaL_checknumber(L, 1);
	for (int i = 2; i <= lua_gettop(L); ++i) r ^= (uint32_t)(int64_t)luaL_checknumber(L, i);
	lua_pushnumber(L, (lua_Number)r); return 1;
}
static int l_bit_bnot(lua_State* L)   { lua_pushnumber(L, (lua_Number)(~(uint32_t)(int64_t)luaL_checknumber(L, 1))); return 1; }
static int l_bit_lshift(lua_State* L) { lua_pushnumber(L, (lua_Number)((uint32_t)(int64_t)luaL_checknumber(L, 1) << (luaL_checkinteger(L, 2) & 31))); return 1; }
static int l_bit_rshift(lua_State* L) { lua_pushnumber(L, (lua_Number)((uint32_t)(int64_t)luaL_checknumber(L, 1) >> (luaL_checkinteger(L, 2) & 31))); return 1; }
static int l_bit_arshift(lua_State* L){ lua_pushnumber(L, (lua_Number)((int32_t)(int64_t)luaL_checknumber(L, 1) >> (luaL_checkinteger(L, 2) & 31))); return 1; }

static void closeLuaHost() {
	if (g_lua.L) {
		lua_close(g_lua.L);
		g_lua.L = nullptr;
	}
	g_lua.co = nullptr;
	g_lua.coRef = LUA_NOREF;
	g_lua.coDone = false;
	g_lua.refBefore = g_lua.refAfter = g_lua.refGui = LUA_NOREF;
	g_lua.wantQuit = false;
	g_lua.guiCmds.clear();
	g_lua.memSlots.clear();
	g_lua.hasOverride = false;
	g_lua.overrideBtns.clear();
}

static void callLuaRef(int ref, const char* tag) {
	if (!g_lua.L || ref == LUA_NOREF) return;
	lua_rawgeti(g_lua.L, LUA_REGISTRYINDEX, ref);
	if (lua_pcall(g_lua.L, 0, 0, 0) != 0) {
		printf("[SF2LUA] %s error: %s\n", tag, lua_tostring(g_lua.L, -1));
		lua_pop(g_lua.L, 1);
	}
}

// =========================================================================
// 4. Versus Local (2P) Controller (Switch adaptation of sf2hd_versus.h)
// =========================================================================
struct VersusState {
	enum Phase { OFF = 0, BOOT_WAIT = 1, SELECT = 2, STAGE_PICK = 3, FIGHT = 4 } phase = OFF;
	std::vector<uint8_t> anchorState;
	int scoreP1 = 0, scoreP2 = 0;
	int lastRoundCounted = 0;
	int stageCursor = 0; // 0..11 stages + 12 = Aleatorio
	int chosenStage = -1;
	int bootTicks = 0;
	uint32_t rng = 0x5F2CE105u;
	bool stageModalOpen = false;
} g_vs;

static const char* kStagesPt[13] = {
	"Ryu (Japao — Castelo)",
	"E. Honda (Japao — Casa de Banho)",
	"Blanka (Brasil — Selva)",
	"Guile (EUA — Base Aerea)",
	"Ken (EUA — Porto)",
	"Chun-Li (China — Mercado)",
	"Zangief (URSS — Fabrica)",
	"Dhalsim (India — Palacio)",
	"M. Bison (Tailandia — Templo)",
	"Sagat (Tailandia — Buda)",
	"Balrog (EUA — Las Vegas)",
	"Vega (Espanha — Taverna)",
	"Aleatorio (Surpresa)"
};

static uint32_t vsRand() {
	g_vs.rng = g_vs.rng * 1664525u + 1013904223u;
	return g_vs.rng;
}

static void vsReloadToSelect() {
	if (g_vs.anchorState.empty()) return;
	Sf2hdLoadStateMemory(g_vs.anchorState);
	uint16_t seed = (uint16_t)((vsRand() >> 4) & 0xFFFF);
	if (!(seed & 0xFF) || !(seed >> 8)) seed |= 0x0101;
	m68kWrite16(0xFF82C0, seed);
	g_vs.phase = VersusState::SELECT;
	g_vs.chosenStage = -1;
	g_vs.stageModalOpen = false;
	g_vs.lastRoundCounted = 0;
}

} // namespace

// Exports expected by sf2hd_fbneo.cpp
int  Sf2hdTrainingAsked() { return g_mode == Sf2GameMode::Training ? 1 : 0; }
bool Sf2hdVersusOn()      { return g_mode == Sf2GameMode::VersusLocal; }

// =========================================================================
// Public Savestate API
// =========================================================================
bool Sf2hdSaveStateMemory(std::vector<uint8_t>& outBuf) {
	outBuf.clear();
	g_ssBuf = &outBuf;
	BurnAcb = cbSaveMem;
	BurnAreaScan(ACB_FULLSCAN | ACB_READ, nullptr);
	g_ssBuf = nullptr;
	return !outBuf.empty();
}

bool Sf2hdLoadStateMemory(const std::vector<uint8_t>& inBuf) {
	if (inBuf.empty()) return false;
	std::vector<uint8_t> copy = inBuf;
	g_ssBuf = &copy;
	g_ssOff = 0;
	BurnAcb = cbLoadMem;
	BurnAreaScan(ACB_FULLSCAN | ACB_WRITE, nullptr);
	g_ssBuf = nullptr;
	postStateLoadRefresh();
	return true;
}

bool Sf2hdSaveStateFile(const char* path) {
	std::vector<uint8_t> raw;
	if (!Sf2hdSaveStateMemory(raw)) return false;

	uLongf compBound = compressBound((uLong)raw.size());
	std::vector<uint8_t> comp(compBound);
	if (compress2(comp.data(), &compBound, raw.data(), (uLong)raw.size(), Z_DEFAULT_COMPRESSION) != Z_OK)
		return false;

	FILE* f = fopen(path, "wb");
	if (!f) return false;
	fwrite("FB1 ", 1, 4, f);
	fwrite("FS1 ", 1, 4, f);
	uint32_t chunkSize = 0x40u + (uint32_t)compBound;
	writeU32LE(f, chunkSize);
	writeU32LE(f, (uint32_t)nBurnVer);
	writeU32LE(f, 0x029521u);
	writeU32LE(f, 0x029521u);
	writeU32LE(f, (uint32_t)compBound);
	char drv[32] = {};
	strncpy(drv, "sf2ce", 31);
	fwrite(drv, 1, 32, f);
	writeU32LE(f, (uint32_t)nCurrentFrame);
	uint8_t pad[12] = {};
	fwrite(pad, 1, 12, f);
	fwrite(comp.data(), 1, compBound, f);
	bool ok = ferror(f) == 0;
	fclose(f);
	return ok;
}

bool Sf2hdLoadStateFile(const char* path) {
	std::string rp = Sf2hdResolvePath(path);
	FILE* f = fopen(rp.c_str(), "rb");
	if (!f) {
		printf("[SF2STATE] Could not open savestate: %s\n", path);
		return false;
	}
	uint8_t hdr[0x4C];
	if (fread(hdr, 1, sizeof(hdr), f) != sizeof(hdr)) { fclose(f); return false; }
	if (memcmp(hdr, "FB1 ", 4) != 0 || memcmp(hdr + 4, "FS1 ", 4) != 0) {
		printf("[SF2STATE] Invalid FBNeo savestate header in %s\n", path);
		fclose(f);
		return false;
	}
	uint32_t defLen = readU32LE(hdr + 24);
	uint32_t savedFrame = readU32LE(hdr + 60);
	if (defLen == 0 || defLen > 8u * 1024u * 1024u) { fclose(f); return false; }

	std::vector<uint8_t> comp(defLen);
	if (fread(comp.data(), 1, defLen, f) != defLen) { fclose(f); return false; }
	fclose(f);

	// Compute expected uncompressed state size
	std::vector<uint8_t> probe;
	if (!Sf2hdSaveStateMemory(probe)) return false;

	std::vector<uint8_t> raw(probe.size() + 65536u);
	uLongf dstLen = (uLongf)raw.size();
	int zr = uncompress(raw.data(), &dstLen, comp.data(), (uLong)defLen);
	if (zr != Z_OK) {
		printf("[SF2STATE] zlib uncompress failed (%d) for %s\n", zr, path);
		return false;
	}
	raw.resize(dstLen);
	if (!Sf2hdLoadStateMemory(raw)) return false;
	nCurrentFrame = savedFrame;
	return true;
}

bool Sf2hdQuickSave() {
	if (!Sf2hdSaveStateMemory(g_quickSlot)) return false;
	Sf2hdModesToast("Estado rapido salvo na RAM!");
	return true;
}
bool Sf2hdQuickLoad() {
	if (g_quickSlot.empty()) {
		Sf2hdModesToast("Nenhum estado salvo ainda.");
		return false;
	}
	if (!Sf2hdLoadStateMemory(g_quickSlot)) return false;
	Sf2hdModesToast("Estado rapido carregado!");
	return true;
}
bool Sf2hdHasQuickSave() { return !g_quickSlot.empty(); }

// =========================================================================
// Public Game Modes API
// =========================================================================
Sf2GameMode Sf2hdModesCurrent() { return g_mode; }

void Sf2hdModesToast(const char* msg) {
	g_toastText = msg ? msg : "";
	g_toastFrames = 150;
}

// v1.0.7 Direct Arcade Launch (sf2hd_arranque.h): auto-inserts coin & presses 1P Start on boot
static int g_arcadeDirectTicks = 0;

void Sf2hdModesSetArcade() {
	closeLuaHost();
	g_vs.phase = VersusState::OFF;
	g_vs.stageModalOpen = false;
	g_mode = Sf2GameMode::Arcade;
	g_arcadeDirectTicks = 240; // Auto-skip attract mode straight into Character Select
	Sf2hdModesToast("Modo Arcade ativado");
}

bool Sf2hdModesStartVersus() {
	closeLuaHost();
	g_mode = Sf2GameMode::VersusLocal;
	g_vs = VersusState{};
	g_vs.phase = VersusState::BOOT_WAIT;
	FbneoSwitchReset();
	Sf2hdModesToast("Versus Local 2P — iniciando selecao...");
	return true;
}

bool Sf2hdModesStartTraining(const char* scriptPath) {
	closeLuaHost();
	g_vs.phase = VersusState::OFF;
	g_vs.stageModalOpen = false;

	lua_State* L = luaL_newstate();
	if (!L) return false;
	luaL_openlibs(L);

	// Wrap dofile / loadfile / io.open to normalize Windows '\' -> '/'
	lua_pushcfunction(L, l_dofile_norm);   lua_setglobal(L, "dofile");
	lua_pushcfunction(L, l_loadfile_norm); lua_setglobal(L, "loadfile");
	lua_getglobal(L, "io");
	if (lua_istable(L, -1)) {
		lua_getfield(L, -1, "open");
		lua_pushcclosure(L, l_io_open_norm, 1);
		lua_setfield(L, -2, "open");
	}
	lua_pop(L, 1);

	static const luaL_Reg kMemLib[] = {
		{ "readbyte",        l_mem_rb },  { "readbytesigned",  l_mem_rbs },
		{ "readword",        l_mem_rw },  { "readwordsigned",  l_mem_rws },
		{ "readdword",       l_mem_rd },  { "writebyte",       l_mem_wb },
		{ "writeword",       l_mem_ww },  { nullptr, nullptr }
	};
	static const luaL_Reg kEmuLib[] = {
		{ "frameadvance",    l_emu_frameadvance }, { "framecount",     l_emu_framecount },
		{ "registerbefore",  l_emu_registerbefore }, { "registerafter", l_emu_registerafter },
		{ "romname",         l_emu_romname }, { nullptr, nullptr }
	};
	static const luaL_Reg kJoyLib[] = {
		{ "get", l_joypad_get }, { "getdown", l_joypad_get }, { "set", l_joypad_set }, { nullptr, nullptr }
	};
	static const luaL_Reg kInpLib[] = {
		{ "get", l_input_get }, { "registerhotkey", l_input_registerhotkey }, { nullptr, nullptr }
	};
	static const luaL_Reg kSsLib[] = {
		{ "create", l_ss_create }, { "save", l_ss_save }, { "load", l_ss_load }, { nullptr, nullptr }
	};
	static const luaL_Reg kGuiLib[] = {
		{ "register", l_gui_register }, { "box", l_gui_box }, { "line", l_gui_line },
		{ "pixel", l_gui_pixel }, { "text", l_gui_text }, { "gdoverlay", l_gui_gdoverlay },
		{ nullptr, nullptr }
	};
	static const luaL_Reg kSf2hdLib[] = {
		{ "layer", l_sf2hd_layer }, { "estilo", l_sf2hd_estilo }, { "hd", l_sf2hd_hd },
		{ "wide", l_sf2hd_wide }, { "language", l_sf2hd_language }, { "quit", l_sf2hd_quit },
		{ "shot", l_sf2hd_shot }, { nullptr, nullptr }
	};
	static const luaL_Reg kBitLib[] = {
		{ "band", l_bit_band }, { "bor", l_bit_bor }, { "bxor", l_bit_bxor }, { "bnot", l_bit_bnot },
		{ "lshift", l_bit_lshift }, { "rshift", l_bit_rshift }, { "arshift", l_bit_arshift },
		{ nullptr, nullptr }
	};

	luaL_register(L, "memory",    kMemLib);    lua_pop(L, 1);
	luaL_register(L, "emu",       kEmuLib);    lua_pop(L, 1);
	luaL_register(L, "fba",       kEmuLib);    lua_pop(L, 1);
	luaL_register(L, "joypad",    kJoyLib);    lua_pop(L, 1);
	luaL_register(L, "input",     kInpLib);    lua_pop(L, 1);
	luaL_register(L, "savestate", kSsLib);     lua_pop(L, 1);
	luaL_register(L, "gui",       kGuiLib);    lua_pop(L, 1);
	luaL_register(L, "sf2hd",     kSf2hdLib);  lua_pop(L, 1);
	luaL_register(L, "bit",       kBitLib);    lua_pop(L, 1);

	// Allow Lua training scripts to read assets/modules transparently from romfs:/ when running as native .NSZ
	luaL_dostring(L,
		"package.path = package.path .. ';sf2hd/training/?.lua;romfs:/sf2hd/training/?.lua;romfs:/?.lua'\n"
		"local _io_open = io.open\n"
		"io.open = function(p, m)\n"
		"  local f, err = _io_open(p, m)\n"
		"  if not f and (not m or m:sub(1,1) == 'r') and type(p) == 'string' and not p:find(':/', 1, true) then\n"
		"    f = _io_open('romfs:/' .. p:gsub('\\\\', '/'), m)\n"
		"  end\n"
		"  return f, err\n"
		"end\n"
		"local _loadfile = loadfile\n"
		"loadfile = function(p)\n"
		"  local f, err = _loadfile(p)\n"
		"  if not f and type(p) == 'string' and not p:find(':/', 1, true) then\n"
		"    f = _loadfile('romfs:/' .. p:gsub('\\\\', '/'))\n"
		"  end\n"
		"  return f, err\n"
		"end\n"
		"dofile = function(p) local f, e = loadfile(p); if not f then error(e) end; return f() end\n"
	);

	g_lua.L = L;
	g_lua.co = lua_newthread(L);
	g_lua.coRef = luaL_ref(L, LUA_REGISTRYINDEX);
	g_lua.coDone = false;

	std::string p = Sf2hdResolvePath(normalizePath(scriptPath));
	if (luaL_loadfile(g_lua.co, p.c_str()) != 0) {
		printf("[SF2LUA] Failed to load %s: %s\n", p.c_str(), lua_tostring(g_lua.co, -1));
		closeLuaHost();
		Sf2hdModesToast("Erro ao carregar Modo Treino!");
		return false;
	}

	g_mode = Sf2GameMode::Training;
	// First resume runs script up to first emu.frameadvance() or completion
	int st = lua_resume(g_lua.co, 0);
	if (st == 0) {
		g_lua.coDone = true;
	} else if (st != LUA_YIELD) {
		printf("[SF2LUA] Init error: %s\n", lua_tostring(g_lua.co, -1));
		closeLuaHost();
		g_mode = Sf2GameMode::Arcade;
		Sf2hdModesToast("Erro ao iniciar Modo Treino (veja log)");
		return false;
	}
	printf("[SF2LUA] Training mode started (%s)!\n", p.c_str());
	Sf2hdModesToast("Modo Treino (Ulgrot) ativado! Segure Start ou - para menu.");
	return true;
}

void Sf2hdModesShutdown() {
	closeLuaHost();
	g_vs = VersusState{};
	g_mode = Sf2GameMode::Arcade;
}

// =========================================================================
// Per-frame Mode Hooks
// =========================================================================
bool Sf2hdModesBeforeFrame(const SwitchInputState& inp) {
	if (g_toastFrames > 0) --g_toastFrames;
	// v1.0.7 Arranque Direto (sf2hd_arranque.h): skip attract mode straight into Character Select
	if (g_mode == Sf2GameMode::Arcade && g_arcadeDirectTicks > 0 && CpsRamFF) {
		--g_arcadeDirectTicks;
		auto r8 = [](unsigned a) -> unsigned { return CpsRamFF[(a & 0xffffu) ^ 1u]; };
		auto r16 = [&](unsigned a) -> unsigned { return (r8(a) << 8) | r8(a + 1u); };
		const unsigned g = r16(0xff8000u);
		if (g == 2u) {
			g_arcadeDirectTicks = 0; // Already entered game/select!
		} else if (g_arcadeDirectTicks == 190 || g_arcadeDirectTicks == 189 || g_arcadeDirectTicks == 188) {
			CpsInp018[0] = 1; // Coin 1P
		} else if (g_arcadeDirectTicks == 175 || g_arcadeDirectTicks == 174 || g_arcadeDirectTicks == 173) {
			CpsInp018[4] = 1; // Start 1P
		}
	}

	// --- Training Mode (Lua 5.1) ---
	if (g_mode == Sf2GameMode::Training && g_lua.L) {
		if (g_lua.wantQuit) {
			Sf2hdModesSetArcade();
			return false;
		}
		if (!g_lua.coDone && g_lua.co) {
			int st = lua_resume(g_lua.co, 0);
			if (st == 0) g_lua.coDone = true;
			else if (st != LUA_YIELD) {
				printf("[SF2LUA] Coroutine error: %s\n", lua_tostring(g_lua.co, -1));
				g_lua.coDone = true;
			}
		}
		g_lua.hasOverride = false;
		g_lua.overrideBtns.clear();
		callLuaRef(g_lua.refBefore, "registerbefore");
		if (g_lua.hasOverride) {
			for (const auto& kv : g_lua.overrideBtns) {
				for (const auto& pe : kPadEntries) {
					if (kv.first == pe.name) { *pe.ptr = kv.second ? 1 : 0; break; }
				}
			}
		}
		return false;
	}

	// --- Versus Local (2P) ---
	if (g_mode == Sf2GameMode::VersusLocal) {
		if (g_vs.phase == VersusState::STAGE_PICK) {
			// Pause emulation while players pick stage!
			return true;
		}
		uint16_t vg = m68kRead16(0xFF8000);
		uint16_t vr = m68kRead16(0xFF8004);
		uint16_t vm = m68kRead16(0xFF8008);

		if (g_vs.phase == VersusState::BOOT_WAIT) {
			g_vs.bootTicks++;
			// Automatically insert 2 coins + press P1 & P2 Start once game reaches title/attract
			if (g_vs.bootTicks > 90 && (g_vs.bootTicks % 20) < 4) {
				CpsInp018[0] = 1;
				CpsInp018[1] = 1;
			}
			if (g_vs.bootTicks > 130 && (g_vs.bootTicks % 20) >= 8 && (g_vs.bootTicks % 20) < 12) {
				CpsInp018[4] = 1;
				CpsInp018[5] = 1;
			}
			// Character select state: vg == 2, vr == 2 (and both humans active)
			if (vg == 2 && vr == 2 && m68kRead8(0xFF864C) && m68kRead8(0xFF894C)) {
				Sf2hdSaveStateMemory(g_vs.anchorState);
				g_vs.phase = VersusState::SELECT;
				Sf2hdModesToast("Versus 2P pronto! Escolham os lutadores.");
			}
		} else if (g_vs.phase == VersusState::SELECT) {
			// Both players locked in -> transition to stage screen (vg==2 && vr==2 && vm>=4)
			if (vg == 2 && vr == 2 && vm >= 4 && g_vs.chosenStage < 0) {
				g_vs.phase = VersusState::STAGE_PICK;
				g_vs.stageModalOpen = true;
				return true;
			}
			if (g_vs.chosenStage >= 0) {
				m68kWrite8(0xFF89BE, (uint8_t)g_vs.chosenStage);
				if (vg == 2 && vr == 4) g_vs.phase = VersusState::FIGHT;
			}
		} else if (g_vs.phase == VersusState::FIGHT) {
			// Keep chosen stage latched during intro
			if (g_vs.chosenStage >= 0 && vm < 8) m68kWrite8(0xFF89BE, (uint8_t)g_vs.chosenStage);
			// Detect end of match (continue / win quote screen: vg==2 && (vr==6 || vr==8))
			if (vg == 2 && (vr == 6 || vr == 8) && !g_vs.lastRoundCounted) {
				int hp1 = (int16_t)m68kRead16(0xFF83E8);
				int hp2 = (int16_t)m68kRead16(0xFF86E8);
				if (hp1 > hp2) g_vs.scoreP1++;
				else if (hp2 > hp1) g_vs.scoreP2++;
				g_vs.lastRoundCounted = 1;
			}
			// Reload character select cleanly once win quote finishes (or either player presses Start)
			if (g_vs.lastRoundCounted && ((vg == 2 && vr == 8 && vm >= 4) || inp.navOk || CpsInp018[4] || CpsInp018[5])) {
				vsReloadToSelect();
			}
		}
	}
	return false;
}

void Sf2hdModesAfterFrame() {
	if (g_mode == Sf2GameMode::Training && g_lua.L) {
		callLuaRef(g_lua.refAfter, "registerafter");
		g_lua.guiCmds.clear();
		g_lua.worldLayer = false;
		callLuaRef(g_lua.refGui, "gui.register");
	}
}

// =========================================================================
// ImGui Overlay Renderer (Lua Training HUD/Hitboxes + Versus Stage Select + Toast)
// =========================================================================
void Sf2hdModesDrawOverlay(int screenW, int screenH, const SwitchInputState& inp) {
	// Compute exact 4:3 base rect & 16:9 world transform so Lua hitboxes/menus align pixel-perfect!
	float bh = (float)screenH;
	float bw = bh * (4.0f / 3.0f);
	if (bw > (float)screenW) { bw = (float)screenW; bh = bw * (3.0f / 4.0f); }
	float bx0 = ((float)screenW - bw) * 0.5f;
	float by0 = ((float)screenH - bh) * 0.5f;

	float wx0 = bx0, wy0 = by0, ww = bw, wh = bh;
	if (Sf2hdWideView() != 0) {
		float vw = (float)screenW, vh = vw * (9.0f / 16.0f);
		if (vh > (float)screenH) { vh = (float)screenH; vw = vh * (16.0f / 9.0f); }
		float vx = ((float)screenW - vw) * 0.5f;
		float vy = ((float)screenH - vh) * 0.5f;
		float zoom = 0.0f, anchor = 0.5f, t = 1.0f;
		Sf2hdZoomGeometry(&zoom, &anchor, &t);
		if (zoom == 0.0f) zoom = std::max(vw / bw, vh / bh);
		anchor = Sf2hdPresentAnchor(std::max(0.0f, 224.0f - 224.0f * vh / (bh * zoom)));
		float tw = bw * zoom, th = bh * zoom;
		float tx = vx + (vw - tw) * 0.5f;
		float ty = vy - (th - vh) * anchor;
		wx0 = bx0 + (tx - bx0) * t;
		wy0 = by0 + (ty - by0) * t;
		ww  = bw + (tw - bw) * t;
		wh  = bh + (th - bh) * t;
	}

	// 1) Draw Lua Training Mode GUI commands at native 720p/1080p HD!
	if (g_mode == Sf2GameMode::Training && !g_lua.guiCmds.empty()) {
		ImDrawList* dl = ImGui::GetForegroundDrawList();
		for (const auto& c : g_lua.guiCmds) {
			float ox = c.worldLayer ? wx0 : bx0;
			float oy = c.worldLayer ? wy0 : by0;
			float sx = (c.worldLayer ? ww : bw) / 384.0f;
			float sy = (c.worldLayer ? wh : bh) / 224.0f;
			float px0 = ox + c.x0 * sx, py0 = oy + c.y0 * sy;
			float px1 = ox + c.x1 * sx, py1 = oy + c.y1 * sy;
			if (c.kind == LuaGuiCmd::BOX) {
				if (px0 > px1) std::swap(px0, px1);
				if (py0 > py1) std::swap(py0, py1);
				if ((c.colFill >> 24) > 0)   dl->AddRectFilled(ImVec2(px0, py0), ImVec2(px1, py1), c.colFill);
				if ((c.colBorder >> 24) > 0) dl->AddRect(ImVec2(px0, py0), ImVec2(px1, py1), c.colBorder, 0.0f, 0, std::max(1.5f, sx * 0.65f));
			} else if (c.kind == LuaGuiCmd::LINE) {
				dl->AddLine(ImVec2(px0, py0), ImVec2(px1, py1), c.colFill, std::max(1.5f, sx * 0.65f));
			} else if (c.kind == LuaGuiCmd::PIXEL) {
				dl->AddRectFilled(ImVec2(px0, py0), ImVec2(px0 + sx, py0 + sy), c.colFill);
			} else if (c.kind == LuaGuiCmd::TEXT) {
				float fontSize = std::max(13.0f, sy * 6.8f);
				if ((c.colBorder >> 24) > 0) {
					ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fontSize, 1e6f, 0.0f, c.text.c_str());
					dl->AddRectFilled(ImVec2(px0 - 2, py0 - 1), ImVec2(px0 + ts.x + 2, py0 + ts.y + 1), c.colBorder);
				}
				dl->AddText(ImGui::GetFont(), fontSize, ImVec2(px0 + 1, py0 + 1), IM_COL32(0, 0, 0, 210), c.text.c_str());
				dl->AddText(ImGui::GetFont(), fontSize, ImVec2(px0, py0), c.colFill, c.text.c_str());
			}
		}
	}

	// 2) Versus Local 2P Score Banner + Stage Selector Modal
	if (g_mode == Sf2GameMode::VersusLocal) {
		ImGui::SetNextWindowPos(ImVec2(screenW * 0.5f, 10.0f), ImGuiCond_Always, ImVec2(0.5f, 0.0f));
		ImGui::SetNextWindowBgAlpha(0.65f);
		ImGui::Begin("##vs_score", nullptr,
			ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
			ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoInputs);
		ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.2f, 1.0f), "VERSUS 2P   |   P1 %d  x  %d P2", g_vs.scoreP1, g_vs.scoreP2);
		ImGui::End();

		if (g_vs.phase == VersusState::STAGE_PICK && g_vs.stageModalOpen) {
			if (inp.navUp)    g_vs.stageCursor = (g_vs.stageCursor + 12) % 13;
			if (inp.navDown)  g_vs.stageCursor = (g_vs.stageCursor + 1) % 13;
			if (inp.navLeft)  g_vs.stageCursor = (g_vs.stageCursor + 11) % 13;
			if (inp.navRight) g_vs.stageCursor = (g_vs.stageCursor + 2) % 13;

			ImGui::SetNextWindowPos(ImVec2(screenW * 0.5f, screenH * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
			ImGui::SetNextWindowSize(ImVec2(std::min(screenW * 0.65f, 680.0f), 470.0f), ImGuiCond_Always);
			ImGui::SetNextWindowBgAlpha(0.95f);
			ImGui::Begin("Escolher Cenario — Versus Local 2P", nullptr,
				ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
			ImGui::TextDisabled("Use D-Pad + A (ou toque) para escolher o cenario da luta:");
			ImGui::Separator();
			for (int i = 0; i < 13; ++i) {
				bool sel = (i == g_vs.stageCursor);
				if (sel) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.85f, 0.45f, 0.12f, 1.0f));
				if (ImGui::Button(kStagesPt[i], ImVec2(-1, 28)) || (sel && inp.navOk)) {
					g_vs.chosenStage = (i == 12) ? (int)(vsRand() % 12u) : i;
					m68kWrite8(0xFF89BE, (uint8_t)g_vs.chosenStage);
					g_vs.stageModalOpen = false;
					g_vs.phase = VersusState::SELECT;
				}
				if (sel) ImGui::PopStyleColor();
			}
			ImGui::End();
		}
	}

	// 3) Transient bottom toast notification
	if (g_toastFrames > 0 && !g_toastText.empty()) {
		ImGui::SetNextWindowPos(ImVec2(screenW * 0.5f, screenH - 28.0f), ImGuiCond_Always, ImVec2(0.5f, 1.0f));
		ImGui::SetNextWindowBgAlpha(0.80f);
		ImGui::Begin("##sf2_toast", nullptr,
			ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
			ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoInputs);
		ImGui::TextColored(ImVec4(1.0f, 0.88f, 0.35f, 1.0f), "%s", g_toastText.c_str());
		ImGui::End();
	}
}
