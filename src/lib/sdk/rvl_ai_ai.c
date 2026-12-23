/* lib/sdk/rvl_ai_ai.c  0x80141B64-0x80141B6C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 AICheckInit(void);
extern s32 __AI_init_flag;

/* 80141B64 size 0x8 proven: returns __AI_init_flag */
/* Tells whether the audio interface was started. */
s32 AICheckInit(void) {
    return __AI_init_flag;
}
