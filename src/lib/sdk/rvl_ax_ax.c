/* lib/sdk/rvl_ax_ax.c  0x80142010-0x80142018. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 AXIsInit(void);
extern s32 __init;

/* 80142010 size 0x8 proven: returns the init flag */
s32 AXIsInit(void) {
    return __init;
}
