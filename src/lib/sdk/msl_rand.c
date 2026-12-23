/* lib/sdk/msl_rand.c  0x80155D88-0x80155DB0. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 rand(void);
extern u32 rand_next;
void srand(s32 arg0);

/* 80155D88 size 0x20 proven: seed*0x41C64E6D+0x3039 */
s32 rand(void) {
    u32 temp_r0;

    temp_r0 = (rand_next * 0x41C64E6D) + 0x3039;
    rand_next = temp_r0;
    return (temp_r0 >> 0x10U) & 0x7FFF;
}

/* 80155DA8 size 0x8 proven: stores the seed */
#define rand_next (*(s32 *)&rand_next)
void srand(s32 arg0) {
    rand_next = arg0;
}
#undef rand_next
