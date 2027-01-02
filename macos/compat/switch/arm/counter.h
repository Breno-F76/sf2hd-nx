#pragma once
#include <stdint.h>
#include <time.h>
// One tick = one nanosecond. Plain C: upstream includes this inside extern "C".
static inline uint64_t armGetSystemTick(void) {
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return (uint64_t)t.tv_sec * 1000000000ull + (uint64_t)t.tv_nsec;
}
static inline uint64_t armGetSystemTickFreq(void) { return 1000000000ull; }
static inline uint64_t armTicksToNs(uint64_t t) { return t; }
