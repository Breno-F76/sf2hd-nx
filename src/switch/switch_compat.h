#pragma once
// Minimal POSIX/libnx compatibility shims so upstream sf2hd_fbneo.cpp compiles cleanly on Nintendo Switch.
#ifdef __SWITCH__

#include <cmath>
#include <algorithm>
#include <strings.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>
#include <mutex>
#include <string>
#include <vector>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <unordered_set>
#include <vector>
#include "switch_vfs.h"
#include <unistd.h>
#include <errno.h>

extern "C" {
#include <switch/arm/counter.h>
#include <switch/kernel/svc.h>
}

// Basic Win32 scalar/handle types & MSVC idioms
#ifndef __int64
#define __int64 long long
#endif
#ifndef __declspec
#define __declspec(x) __attribute__((x))
#endif
#ifndef CALLBACK
#define CALLBACK
#endif

using std::min;
using std::max;

#define _finite(x) std::isfinite(x)
#define _fseeki64 fseek
#define _fprintf_l(f, fmt, loc, ...) fprintf(f, fmt, ##__VA_ARGS__)

// Virtual key constants for sf2hd_fbneo.cpp menu/key helpers
#define VK_RETURN  0x0D
#define VK_SHIFT   0x10
#define VK_CONTROL 0x11
#define VK_MENU    0x12
#define VK_PAUSE   0x13
#define VK_ESCAPE  0x1B
#define VK_SPACE   0x20
#define VK_LEFT    0x25
#define VK_UP      0x26
#define VK_RIGHT   0x27
#define VK_DOWN    0x28
#define VK_F1      0x70
#define VK_F5      0x74
#define VK_F12     0x7B
#define VK_SCROLL  0x91

// Memory query stubs
#define MEM_FREE    0x10000
#define MEM_RESERVE 0x2000
#define MEM_PRIVATE 0x20000
#define MEM_MAPPED  0x40000
typedef struct _MEMORY_BASIC_INFORMATION {
	void* BaseAddress;
	void* AllocationBase;
	uint32_t AllocationProtect;
	size_t RegionSize;
	uint32_t State;
	uint32_t Protect;
	uint32_t Type;
} MEMORY_BASIC_INFORMATION;
static inline size_t VirtualQuery(const void*, MEMORY_BASIC_INFORMATION*, size_t) { return 0; }

typedef void* HWND;
typedef void* HANDLE;
typedef void* HDC;
typedef void* HMODULE;
typedef intptr_t LPARAM;
typedef uint32_t DWORD;
typedef uint64_t ULONGLONG;
typedef int32_t LONG;
typedef int64_t LONGLONG;
typedef uint32_t ULONG;
typedef uint16_t WORD;
typedef uint16_t LANGID;
typedef unsigned char BYTE;
typedef unsigned char* PUCHAR;
typedef uint32_t UINT;
typedef int BOOL;
typedef size_t SIZE_T;

extern HWND hScrnWnd;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#endif
#ifndef INVALID_FILE_ATTRIBUTES
#define INVALID_FILE_ATTRIBUTES ((DWORD)0xFFFFFFFFu)
#endif
#ifndef MAX_PATH
#define MAX_PATH 512
#endif

#ifndef _snprintf
#define _snprintf snprintf
#endif
#ifndef _snwprintf
#define _snwprintf swprintf
#endif

// MSVC locale helpers (Switch newlib defaults to "C" numeric locale ".")
typedef int _locale_t;
static inline _locale_t _create_locale(int, const char*) { return 1; }
static inline void _free_locale(_locale_t) {}
static inline double _strtod_l(const char* s, char** end, _locale_t) { return strtod(s, end); }

static inline int _wcsicmp(const wchar_t* a, const wchar_t* b) {
	while (*a && *b) {
		wint_t ca = towlower(*a++), cb = towlower(*b++);
		if (ca != cb) return (int)ca - (int)cb;
	}
	return (int)towlower(*a) - (int)towlower(*b);
}
template <size_t N>
static inline void wcscpy_s(wchar_t (&dst)[N], const wchar_t* src) {
	if (!src) { dst[0] = 0; return; }
	wcsncpy(dst, src, N - 1);
	dst[N - 1] = 0;
}

// Language IDs for sf2hd_idioma.h (default to Portuguese on Switch!)
#define LANG_SPANISH    0x0a
#define LANG_PORTUGUESE 0x16
#define LANG_FRENCH     0x0c
#define LANG_ITALIAN    0x10
#define LANG_GERMAN     0x07
#define LANG_KOREAN     0x12
#define LANG_CHINESE    0x04
#define LANG_JAPANESE   0x11
#define PRIMARYLANGID(lgid) ((WORD)(lgid) & 0x3ff)
static inline LANGID GetUserDefaultUILanguage() { return LANG_PORTUGUESE; }

// Font enum stubs for sf2hd_idioma.h
#define DEFAULT_CHARSET 1
typedef struct _LOGFONTW {
	BYTE lfCharSet;
	wchar_t lfFaceName[32];
} LOGFONTW;
typedef struct _TEXTMETRICW { int tmHeight; } TEXTMETRICW;
typedef int (*FONTENUMPROCW)(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM);
static inline HDC GetDC(HWND) { return nullptr; }
static inline int ReleaseDC(HWND, HDC) { return 1; }
static inline int EnumFontFamiliesExW(HDC, LOGFONTW*, FONTENUMPROCW, LPARAM, DWORD) { return 0; }

// Win32 thread / critical section shims
#define THREAD_PRIORITY_BELOW_NORMAL (-1)
typedef std::recursive_mutex CRITICAL_SECTION;
static inline void InitializeCriticalSection(CRITICAL_SECTION*) {}
static inline void DeleteCriticalSection(CRITICAL_SECTION*) {}
static inline void EnterCriticalSection(CRITICAL_SECTION* cs) { if (cs) cs->lock(); }
static inline void LeaveCriticalSection(CRITICAL_SECTION* cs) { if (cs) cs->unlock(); }
static inline HANDLE GetCurrentThread() { return (HANDLE)1; }
static inline BOOL SetThreadPriority(HANDLE, int) { return TRUE; }

// Message pump / process / env shims
typedef struct _MSG { int dummy; } MSG;
#define PM_NOREMOVE 0
static inline BOOL PeekMessageA(MSG*, HWND, UINT, UINT, UINT) { return FALSE; }
static inline const char* GetCommandLineA() { return "sf2hd.nro"; }
static inline DWORD GetModuleFileNameW(HMODULE, wchar_t* buf, DWORD sz) {
	if (buf && sz > 0) buf[0] = 0;
	return 0;
}
static inline DWORD GetPrivateProfileStringW(const wchar_t*, const wchar_t*, const wchar_t* def, wchar_t* out, DWORD sz, const wchar_t*) {
	if (!out || sz == 0) return 0;
	if (!def) { out[0] = 0; return 0; }
	wcsncpy(out, def, sz - 1);
	out[sz - 1] = 0;
	return (DWORD)wcslen(out);
}
static inline DWORD GetEnvironmentVariableA(const char* name, char* buf, DWORD sz) {
	const char* v = name ? getenv(name) : nullptr;
	if (!v) return 0;
	size_t n = strlen(v);
	if (buf && sz > 0) {
		size_t c = n < (size_t)(sz - 1) ? n : (size_t)(sz - 1);
		memcpy(buf, v, c);
		buf[c] = 0;
	}
	return (DWORD)n;
}
static inline BOOL TerminateProcess(HANDLE, UINT code) { _exit((int)code); return TRUE; }

typedef union _LARGE_INTEGER {
	struct { uint32_t LowPart; int32_t HighPart; };
	int64_t QuadPart;
} LARGE_INTEGER;

typedef union _ULARGE_INTEGER {
	struct { uint32_t LowPart; uint32_t HighPart; };
	uint64_t QuadPart;
} ULARGE_INTEGER;

typedef struct _FILETIME {
	DWORD dwLowDateTime;
	DWORD dwHighDateTime;
} FILETIME;

static inline void GetSystemTimeAsFileTime(FILETIME* ft) {
	if (!ft) return;
	uint64_t t = ((uint64_t)time(nullptr) + 11644473600ULL) * 10000000ULL;
	ft->dwLowDateTime = (DWORD)(t & 0xFFFFFFFFULL);
	ft->dwHighDateTime = (DWORD)(t >> 32);
}

typedef struct _PROCESS_MEMORY_COUNTERS {
	DWORD cb;
	DWORD PageFaultCount;
	SIZE_T PeakWorkingSetSize;
	SIZE_T WorkingSetSize;
	SIZE_T QuotaPeakPagedPoolUsage;
	SIZE_T QuotaPagedPoolUsage;
	SIZE_T QuotaPeakNonPagedPoolUsage;
	SIZE_T QuotaNonPagedPoolUsage;
	SIZE_T PagefileUsage;
	SIZE_T PeakPagefileUsage;
} PROCESS_MEMORY_COUNTERS;

typedef struct _PROCESS_MEMORY_COUNTERS_EX {
	DWORD cb;
	DWORD PageFaultCount;
	SIZE_T PeakWorkingSetSize;
	SIZE_T WorkingSetSize;
	SIZE_T QuotaPeakPagedPoolUsage;
	SIZE_T QuotaPagedPoolUsage;
	SIZE_T QuotaPeakNonPagedPoolUsage;
	SIZE_T QuotaNonPagedPoolUsage;
	SIZE_T PagefileUsage;
	SIZE_T PeakPagefileUsage;
	SIZE_T PrivateUsage;
} PROCESS_MEMORY_COUNTERS_EX;

// High-resolution timers
static inline uint64_t GetTickCount64() {
	return armTicksToNs(armGetSystemTick()) / 1000000ULL;
}
static inline DWORD GetTickCount() {
	return (DWORD)(GetTickCount64() & 0xFFFFFFFFULL);
}
static inline BOOL QueryPerformanceCounter(LARGE_INTEGER* out) {
	if (out) out->QuadPart = (int64_t)armGetSystemTick();
	return TRUE;
}
static inline BOOL QueryPerformanceFrequency(LARGE_INTEGER* out) {
	if (out) out->QuadPart = (int64_t)armGetSystemTickFreq();
	return TRUE;
}
static inline void Sleep(DWORD ms) {
	svcSleepThread((int64_t)ms * 1000000LL);
}

// Process / window stubs
static inline HANDLE GetCurrentProcess() { return (HANDLE)1; }
static inline BOOL GetProcessTimes(HANDLE, FILETIME* a, FILETIME* b, FILETIME* c, FILETIME* d) {
	if (a) *a = {0, 0};
	if (b) *b = {0, 0};
	if (c) *c = {0, 0};
	if (d) *d = {0, 0};
	return FALSE;
}
static inline BOOL GetProcessMemoryInfo(HANDLE, PROCESS_MEMORY_COUNTERS* pmc, DWORD) {
	if (!pmc) return FALSE;
	uint64_t used = 0;
	svcGetInfo(&used, InfoType_UsedMemorySize, CUR_PROCESS_HANDLE, 0);
	pmc->WorkingSetSize = (SIZE_T)used;
	pmc->PagefileUsage = (SIZE_T)used;
	return TRUE;
}
static inline BOOL SetWindowTextA(HWND, const char*) { return TRUE; }
static inline BOOL SetWindowTextW(HWND, const wchar_t*) { return TRUE; }
static inline int GetWindowTextA(HWND, char* buf, int maxCount) {
	if (buf && maxCount > 0) buf[0] = '\0';
	return 0;
}

// Filesystem helpers
#define FILE_ATTRIBUTE_DIRECTORY 0x10
#define MOVEFILE_REPLACE_EXISTING 0x01
#define FindExInfoBasic 1
#define FindExSearchNameMatch 0
#define FIND_FIRST_EX_LARGE_FETCH 2
#define GetFileExInfoStandard 0

typedef struct _WIN32_FILE_ATTRIBUTE_DATA {
	DWORD dwFileAttributes;
	FILETIME ftCreationTime;
	FILETIME ftLastAccessTime;
	FILETIME ftLastWriteTime;
	DWORD nFileSizeHigh;
	DWORD nFileSizeLow;
} WIN32_FILE_ATTRIBUTE_DATA;

typedef struct _WIN32_FIND_DATAA {
	DWORD dwFileAttributes;
	FILETIME ftCreationTime;
	FILETIME ftLastAccessTime;
	FILETIME ftLastWriteTime;
	DWORD nFileSizeHigh;
	DWORD nFileSizeLow;
	DWORD dwReserved0;
	DWORD dwReserved1;
	char cFileName[MAX_PATH];
	char cAlternateFileName[14];
} WIN32_FIND_DATAA;

static inline BOOL CreateDirectoryA(const char* path, void*) {
	if (!path) return FALSE;
	return (mkdir(path, 0755) == 0 || errno == EEXIST) ? TRUE : FALSE;
}
static inline BOOL DeleteFileA(const char* path) {
	if (!path) return FALSE;
	return unlink(path) == 0 ? TRUE : FALSE;
}
static inline DWORD GetFileAttributesA(const char* path) {
	if (!path) return INVALID_FILE_ATTRIBUTES;
	std::string rp = Sf2hdResolvePath(path);
	struct stat st;
	if (stat(rp.c_str(), &st) != 0) return INVALID_FILE_ATTRIBUTES;
	return S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : 0;
}
static inline BOOL MoveFileExA(const char* src, const char* dst, DWORD) {
	if (!src || !dst) return FALSE;
	unlink(dst);
	return rename(src, dst) == 0 ? TRUE : FALSE;
}

static inline FILETIME Sf2UnixTimeToFileTime(time_t t) {
	uint64_t ft = ((uint64_t)t + 11644473600ULL) * 10000000ULL;
	FILETIME out;
	out.dwLowDateTime = (DWORD)(ft & 0xFFFFFFFFULL);
	out.dwHighDateTime = (DWORD)(ft >> 32);
	return out;
}

static inline BOOL GetFileAttributesExA(const char* path, int, WIN32_FILE_ATTRIBUTE_DATA* out) {
	if (!path || !out) return FALSE;
	std::string rp = Sf2hdResolvePath(path);
	struct stat st;
	if (stat(rp.c_str(), &st) != 0) return FALSE;
	memset(out, 0, sizeof(*out));
	out->dwFileAttributes = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : 0;
	out->ftLastWriteTime = Sf2UnixTimeToFileTime(st.st_mtime);
	uint64_t sz = (uint64_t)st.st_size;
	out->nFileSizeLow = (DWORD)(sz & 0xFFFFFFFFULL);
	out->nFileSizeHigh = (DWORD)(sz >> 32);
	return TRUE;
}

struct Sf2FindEntry {
	std::string base;
	std::string name;
};

struct Sf2FindHandle {
	std::vector<Sf2FindEntry> entries;
	size_t idx = 0;
};

static inline void Sf2FillFindData(const std::string& base, const char* name, WIN32_FIND_DATAA* fd) {
	memset(fd, 0, sizeof(*fd));
	strncpy(fd->cFileName, name, MAX_PATH - 1);
	std::string full = base + "/" + name;
	struct stat st;
	if (stat(full.c_str(), &st) == 0) {
		fd->dwFileAttributes = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : 0;
		fd->ftLastWriteTime = Sf2UnixTimeToFileTime(st.st_mtime);
		uint64_t sz = (uint64_t)st.st_size;
		fd->nFileSizeLow = (DWORD)(sz & 0xFFFFFFFFULL);
		fd->nFileSizeHigh = (DWORD)(sz >> 32);
	}
}

static inline HANDLE FindFirstFileExA(const char* pattern, int, WIN32_FIND_DATAA* fd, int, void*, DWORD) {
	if (!pattern || !fd) return INVALID_HANDLE_VALUE;
	std::string dir(pattern);
	while (!dir.empty() && (dir.back() == '*' || dir.back() == '/' || dir.back() == '\\'))
		dir.pop_back();
	if (dir.empty()) dir = ".";

	Sf2FindHandle* h = new Sf2FindHandle();
	std::unordered_set<std::string> seen;
	auto scanOne = [&](const std::string& dpath) {
		DIR* d = opendir(dpath.c_str());
		if (!d) return;
		while (struct dirent* ent = readdir(d)) {
			if (seen.insert(ent->d_name).second) {
				h->entries.push_back({dpath, ent->d_name});
			}
		}
		closedir(d);
	};
	scanOne(dir);
	if (dir[0] != '/' && dir.find(":/") == std::string::npos) {
		scanOne("romfs:/" + (dir == "." ? std::string("") : dir));
	}
	if (h->entries.empty()) { delete h; return INVALID_HANDLE_VALUE; }
	Sf2FillFindData(h->entries[0].base, h->entries[0].name.c_str(), fd);
	h->idx = 1;
	return (HANDLE)h;
}

static inline HANDLE FindFirstFileA(const char* pattern, WIN32_FIND_DATAA* fd) {
	return FindFirstFileExA(pattern, FindExInfoBasic, fd, FindExSearchNameMatch, NULL, 0);
}

static inline BOOL FindNextFileA(HANDLE handle, WIN32_FIND_DATAA* fd) {
	if (!handle || handle == INVALID_HANDLE_VALUE || !fd) return FALSE;
	Sf2FindHandle* h = (Sf2FindHandle*)handle;
	if (h->idx >= h->entries.size()) return FALSE;
	const auto& e = h->entries[h->idx++];
	Sf2FillFindData(e.base, e.name.c_str(), fd);
	return TRUE;
}

static inline BOOL FindClose(HANDLE handle) {
	if (!handle || handle == INVALID_HANDLE_VALUE) return FALSE;
	delete (Sf2FindHandle*)handle;
	return TRUE;
}

// Pure C++ SHA-256 implementing the 4 BCrypt* calls used by sf2hd_fbneo.cpp
typedef void* BCRYPT_ALG_HANDLE;
typedef void* BCRYPT_HASH_HANDLE;
#define BCRYPT_SHA256_ALGORITHM "SHA256"

struct Sf2Sha256Ctx {
	uint32_t state[8];
	uint64_t bitlen;
	uint8_t data[64];
	uint32_t datalen;
};

static inline uint32_t sf2_rotr32(uint32_t x, uint32_t n) { return (x >> n) | (x << (32 - n)); }

static inline void sf2_sha256_transform(Sf2Sha256Ctx* ctx, const uint8_t d[64]) {
	static const uint32_t k[64] = {
		0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
		0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
		0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
		0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
		0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
		0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
		0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
		0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
	};
	uint32_t m[64];
	for (int i = 0; i < 16; ++i)
		m[i] = ((uint32_t)d[i*4] << 24) | ((uint32_t)d[i*4+1] << 16) | ((uint32_t)d[i*4+2] << 8) | d[i*4+3];
	for (int i = 16; i < 64; ++i) {
		uint32_t s0 = sf2_rotr32(m[i-15], 7) ^ sf2_rotr32(m[i-15], 18) ^ (m[i-15] >> 3);
		uint32_t s1 = sf2_rotr32(m[i-2], 17) ^ sf2_rotr32(m[i-2], 19) ^ (m[i-2] >> 10);
		m[i] = m[i-16] + s0 + m[i-7] + s1;
	}
	uint32_t a=ctx->state[0], b=ctx->state[1], c=ctx->state[2], dd=ctx->state[3];
	uint32_t e=ctx->state[4], f=ctx->state[5], g=ctx->state[6], h=ctx->state[7];
	for (int i = 0; i < 64; ++i) {
		uint32_t S1 = sf2_rotr32(e, 6) ^ sf2_rotr32(e, 11) ^ sf2_rotr32(e, 25);
		uint32_t ch = (e & f) ^ ((~e) & g);
		uint32_t t1 = h + S1 + ch + k[i] + m[i];
		uint32_t S0 = sf2_rotr32(a, 2) ^ sf2_rotr32(a, 13) ^ sf2_rotr32(a, 22);
		uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
		uint32_t t2 = S0 + maj;
		h = g; g = f; f = e; e = dd + t1;
		dd = c; c = b; b = a; a = t1 + t2;
	}
	ctx->state[0]+=a; ctx->state[1]+=b; ctx->state[2]+=c; ctx->state[3]+=dd;
	ctx->state[4]+=e; ctx->state[5]+=f; ctx->state[6]+=g; ctx->state[7]+=h;
}

static inline LONG BCryptOpenAlgorithmProvider(BCRYPT_ALG_HANDLE* out, const char*, const char*, ULONG) {
	if (out) *out = (BCRYPT_ALG_HANDLE)1;
	return 0;
}
static inline LONG BCryptCloseAlgorithmProvider(BCRYPT_ALG_HANDLE, ULONG) { return 0; }
static inline LONG BCryptCreateHash(BCRYPT_ALG_HANDLE, BCRYPT_HASH_HANDLE* out, PUCHAR, ULONG, PUCHAR, ULONG, ULONG) {
	Sf2Sha256Ctx* ctx = new Sf2Sha256Ctx();
	ctx->datalen = 0; ctx->bitlen = 0;
	ctx->state[0]=0x6a09e667; ctx->state[1]=0xbb67ae85; ctx->state[2]=0x3c6ef372; ctx->state[3]=0xa54ff53a;
	ctx->state[4]=0x510e527f; ctx->state[5]=0x9b05688c; ctx->state[6]=0x1f83d9ab; ctx->state[7]=0x5be0cd19;
	*out = (BCRYPT_HASH_HANDLE)ctx;
	return 0;
}
static inline LONG BCryptHashData(BCRYPT_HASH_HANDLE h, PUCHAR data, ULONG len, ULONG) {
	Sf2Sha256Ctx* ctx = (Sf2Sha256Ctx*)h;
	for (ULONG i = 0; i < len; ++i) {
		ctx->data[ctx->datalen++] = data[i];
		if (ctx->datalen == 64) {
			sf2_sha256_transform(ctx, ctx->data);
			ctx->bitlen += 512;
			ctx->datalen = 0;
		}
	}
	return 0;
}
static inline LONG BCryptFinishHash(BCRYPT_HASH_HANDLE h, PUCHAR out, ULONG outLen, ULONG) {
	Sf2Sha256Ctx* ctx = (Sf2Sha256Ctx*)h;
	uint32_t i = ctx->datalen;
	ctx->data[i++] = 0x80;
	if (i > 56) {
		while (i < 64) ctx->data[i++] = 0;
		sf2_sha256_transform(ctx, ctx->data);
		i = 0;
	}
	while (i < 56) ctx->data[i++] = 0;
	ctx->bitlen += (uint64_t)ctx->datalen * 8ULL;
	for (int j = 0; j < 8; ++j) ctx->data[63 - j] = (uint8_t)(ctx->bitlen >> (j * 8));
	sf2_sha256_transform(ctx, ctx->data);
	uint8_t digest[32];
	for (int j = 0; j < 8; ++j) {
		digest[j*4+0] = (uint8_t)(ctx->state[j] >> 24);
		digest[j*4+1] = (uint8_t)(ctx->state[j] >> 16);
		digest[j*4+2] = (uint8_t)(ctx->state[j] >> 8);
		digest[j*4+3] = (uint8_t)(ctx->state[j]);
	}
	memcpy(out, digest, outLen < 32 ? outLen : 32);
	return 0;
}
static inline LONG BCryptDestroyHash(BCRYPT_HASH_HANDLE h) {
	delete (Sf2Sha256Ctx*)h;
	return 0;
}

#endif // __SWITCH__
