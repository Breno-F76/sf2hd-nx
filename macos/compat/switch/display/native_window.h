#pragma once
#include <stdint.h>
typedef struct NWindow NWindow;
#ifdef __cplusplus
extern "C" {
#endif
NWindow* nwindowGetDefault(void);
uint32_t nwindowSetDimensions(NWindow* nw, uint32_t w, uint32_t h);
#ifdef __cplusplus
}
#endif
