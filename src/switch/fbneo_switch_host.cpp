// Lean FBNeo CPS1 host for Nintendo Switch (loads sf2ce.zip via miniz, drives BurnDrvCpsSf2ce).
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "switch_vfs.h"

#include "burnint.h"
#include "cps.h"
#include "miniz.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <strings.h>
#include <string>
#include <vector>

// Globals required by FBNeo core & sf2hd_fbneo.cpp
void* hScrnWnd = nullptr;
int kNetGame = 0;
char sfLuaShot[64] = {};
int bRunPause = 0;
bool bDoIpsPatch = false;
int bBurnUseASMCPUEmulation = 0;

// Training / Versus hooks are provided by switch_modes.cpp

// Minimal Burn / Lua / Cheat / Hiscore / QSound stubs for lean sf2ce-only CPS1 build
enum LuaMemHookType { LUAMEMHOOK_WRITE = 0 };
INT32 is_netgame_or_recording() { return 0; }
void CallLuaExec(unsigned int) {}
void CallRegisteredLuaMemHook(unsigned int, int, unsigned int, LuaMemHookType) {}

TCHAR szAppBlendPath[MAX_PATH] = _T("blend/");
int kNetVersion = 0;

UINT8 DebugCPU_SekInitted = 0;
UINT8 DebugCPU_ZetInitted = 0;
UINT8 DebugDev_EEPROMInitted = 0;
UINT8 DebugSnd_MSM6295Initted = 0;
UINT8 DebugSnd_YM2151Initted = 0;

INT32 Cps2DisableDigitalVolume = 0;
INT32 Cps2Volume = 0;
UINT16 Cps2VolumeStates[40] = {};

void CpuCheatRegister(INT32, cpu_core_config*) {}
INT32 CheatInit() { return 0; }
void CheatExit() {}
INT32 CheatApply() { return 0; }
void CheatSearchExit() {}
void CheatSearchExcludeAddressRange(UINT32, UINT32) {}
CheatSearchInitCallback CheatSearchInitCallbackFunction = nullptr;

void HiscoreInit() {}
void HiscoreReset() {}
void HiscoreApply() {}
void HiscoreExit() {}

void IpsApplyPatches(UINT8*, char*) {}

INT32 QsndInit() { return 0; }
void QsndReset() {}
void QsndExit() {}
void QsndNewFrame() {}
void QsndEndFrame() {}
void QsndSyncZ80() {}
INT32 QsndScan(INT32) { return 0; }
void QsndSetRoute(INT32, double, INT32) {}

// Pixel format callback: 32-bit XRGB8888 (MUST NOT set alpha bits: sf2hd_fbneo computes nMaskR/G/B from BurnHighCol!)
static UINT32 SwitchHighCol32(INT32 r, INT32 g, INT32 b, INT32 /*i*/) {
	return ((UINT32)(r & 0xFF) << 16) | ((UINT32)(g & 0xFF) << 8) | (UINT32)(b & 0xFF);
}

static INT32 __cdecl SwitchBprintf(INT32 status, TCHAR* fmt, ...) {
	(void)status;
	va_list ap;
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
	return 0;
}

// Opened sf2ce.zip archive for BurnExtLoadRom
static mz_zip_archive g_romZip = {};
static bool g_romZipOpen = false;

static INT32 __cdecl SwitchLoadRom(UINT8* dest, INT32* pnWrote, INT32 i) {
	if (!g_romZipOpen || !dest) return 1;
	struct BurnRomInfo ri = {};
	if (BurnDrvGetRomInfo(&ri, (UINT32)i) != 0) return 1;

	char* romName = nullptr;
	BurnDrvGetRomName(&romName, (UINT32)i, 0);

	int foundIdx = -1;
	mz_uint numFiles = mz_zip_reader_get_num_files(&g_romZip);

	// 1. Match by exact CRC32 + size first (most reliable for MAME sets)
	for (mz_uint k = 0; k < numFiles; ++k) {
		mz_zip_archive_file_stat st{};
		if (!mz_zip_reader_file_stat(&g_romZip, k, &st)) continue;
		if (st.m_crc32 == ri.nCrc && st.m_uncomp_size == ri.nLen) {
			foundIdx = (int)k;
			break;
		}
	}
	// 2. Fallback: match by filename (case-insensitive)
	if (foundIdx < 0 && romName) {
		for (mz_uint k = 0; k < numFiles; ++k) {
			mz_zip_archive_file_stat st{};
			if (!mz_zip_reader_file_stat(&g_romZip, k, &st)) continue;
			if (strcasecmp(st.m_filename, romName) == 0) {
				foundIdx = (int)k;
				break;
			}
		}
	}

	if (foundIdx < 0) {
		if (ri.nType & BRF_OPT) {
			if (pnWrote) *pnWrote = 0;
			return 0;
		}
		printf("[FBNeo] Missing required ROM #%d (%s, crc=%08X)\n", i, romName ? romName : "?", ri.nCrc);
		return 1;
	}

	size_t outSize = 0;
	void* buf = mz_zip_reader_extract_to_heap(&g_romZip, (mz_uint)foundIdx, &outSize, 0);
	if (!buf) {
		printf("[FBNeo] Failed to extract ROM #%d (%s)\n", i, romName ? romName : "?");
		return 1;
	}
	size_t toCopy = outSize < ri.nLen ? outSize : ri.nLen;
	memcpy(dest, buf, toCopy);
	mz_free(buf);
	if (pnWrote) *pnWrote = (INT32)toCopy;
	return 0;
}

// Host-owned native 384x224 framebuffer & 48kHz stereo sound buffer
static std::vector<UINT32> g_nativeFb;
static std::vector<INT16>  g_soundBuf;
static bool g_drvReady = false;

bool FbneoSwitchInit(const char* romZipPath, int sampleRate) {
	bprintf = SwitchBprintf;

	memset(&g_romZip, 0, sizeof(g_romZip));
	std::string resolvedZip = Sf2hdResolvePath(romZipPath);
	if (!mz_zip_reader_init_file(&g_romZip, resolvedZip.c_str(), 0)) {
		printf("[FBNeo] Could not open ROM zip: %s\n", resolvedZip.c_str());
		return false;
	}
	g_romZipOpen = true;

	BurnLibInit();
	BurnExtLoadRom = SwitchLoadRom;

	nBurnDrvActive = 0; // BurnDrvCpsSf2ce (only driver in driverlist.h)
	nBurnBpp = 4;
	BurnHighCol = SwitchHighCol32;

	g_nativeFb.assign(384u * 224u, 0xFF000000u);
	pBurnDraw = reinterpret_cast<UINT8*>(g_nativeFb.data());
	nBurnPitch = 384 * 4;

	nBurnSoundRate = sampleRate;
	nBurnSoundLen = (sampleRate * 100 + 2981) / 5963; // CPS1 59.63 Hz -> 805 samples/frame @ 48kHz
	g_soundBuf.assign((size_t)std::max(nBurnSoundLen, 2048) * 2u, 0);
	pBurnSoundOut = g_soundBuf.data();

	// Apply default DIP switches (Difficulty = Normal 4, Demo Sound ON, Allow Continue ON)
	Cpi01A = 0x00;
	Cpi01C = 0x03;
	Cpi01E = 0x60;

	if (BurnDrvInit() != 0) {
		printf("[FBNeo] BurnDrvInit failed!\n");
		mz_zip_reader_end(&g_romZip);
		g_romZipOpen = false;
		return false;
	}
	// BurnDrvInit() recalculates nBurnSoundLen from driver FPS — guarantee buffer is always oversized!
	if (g_soundBuf.size() < (size_t)nBurnSoundLen * 2u + 512u) {
		g_soundBuf.assign((size_t)nBurnSoundLen * 2u + 512u, 0);
	}
	pBurnSoundOut = g_soundBuf.data();
	// Release zip handle once ROMs are loaded into RAM
	mz_zip_reader_end(&g_romZip);
	g_romZipOpen = false;
	g_drvReady = true;
	nCurrentFrame = 0;
	printf("[FBNeo] sf2ce initialized cleanly! (48kHz, 384x224 native + SF2HD hook)\n");
	return true;
}

void FbneoSwitchExit() {
	if (g_drvReady) {
		BurnDrvExit();
		g_drvReady = false;
	}
	if (g_romZipOpen) {
		mz_zip_reader_end(&g_romZip);
		g_romZipOpen = false;
	}
	BurnLibExit();
}

void FbneoSwitchFrame(bool draw) {
	if (!g_drvReady) return;
	pBurnDraw = draw ? reinterpret_cast<UINT8*>(g_nativeFb.data()) : nullptr;
	nBurnPitch = 384 * 4;
	if (g_soundBuf.size() < (size_t)nBurnSoundLen * 2u + 64u) {
		g_soundBuf.resize((size_t)nBurnSoundLen * 2u + 512u, 0);
	}
	pBurnSoundOut = g_soundBuf.data();
	memset(g_soundBuf.data(), 0, (size_t)nBurnSoundLen * 2u * sizeof(INT16));
	BurnDrvFrame();
	nCurrentFrame++;
}

void FbneoSwitchReset() {
	if (!g_drvReady) return;
	CpsReset = 1;
	FbneoSwitchFrame(false);
	CpsReset = 0;
}

void FbneoSwitchSetDip(int difficulty0to7, bool freePlay) {
	Cpi01C = (UINT8)(difficulty0to7 & 0x07);
	Cpi01E = (UINT8)(0x60 | (freePlay ? 0x04 : 0x00));
}

const uint32_t* FbneoSwitchNativeFb() { return g_nativeFb.data(); }
const int16_t*  FbneoSwitchSoundBuf() { return g_soundBuf.data(); }
int             FbneoSwitchSoundLen() { return nBurnSoundLen; }
