/* lib/sdk/msl_arith.c  0x801528B4-0x801528C4. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 abs(s32 arg0);

/* 801528B4 size 0x10 proven: absolute value */
s32 abs(s32 arg0) {
    s32 temp_r4;

    temp_r4 = arg0 >> 0x1F;
    return (temp_r4 ^ arg0) - temp_r4;
}
