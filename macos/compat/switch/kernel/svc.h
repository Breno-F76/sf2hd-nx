#pragma once
#include <stdint.h>
#include <time.h>
#include <sys/resource.h>
#define CUR_THREAD_HANDLE 0xFFFF8000u
#define CUR_PROCESS_HANDLE 0xFFFF8001u
enum { InfoType_UsedMemorySize = 7 };
static inline void svcSleepThread(int64_t ns) {
	struct timespec t;
	t.tv_sec = (time_t)(ns / 1000000000ll);
	t.tv_nsec = (long)(ns % 1000000000ll);
	nanosleep(&t, 0);
}
static inline uint32_t svcSetThreadCoreMask(uint32_t h, int32_t core, uint64_t mask) { (void)h; (void)core; (void)mask; return 0; }
static inline uint32_t svcGetInfo(uint64_t* out, uint32_t id, uint32_t h, uint64_t sub) {
	struct rusage u;
	(void)id; (void)h; (void)sub;
	getrusage(RUSAGE_SELF, &u);
#ifdef __APPLE__
	*out = (uint64_t)u.ru_maxrss;
#else
	*out = (uint64_t)u.ru_maxrss * 1024u;
#endif
	return 0;
}
