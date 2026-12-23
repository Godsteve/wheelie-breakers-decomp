/* lib/sdk/rvl_wpad_wpad_2.c  0x801740E4-0x801740F0. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 WPADSetDisableChannel(void);
void WPADStartSimpleSync(void);
void WUDStartFastSyncSimple(void);

/* 801740E4 size 0x8 none:  */
s32 WPADSetDisableChannel(void) {
    return 1;
}

/* 801740EC size 0x4 proven: calls WUDStartFastSyncSimple */
void WPADStartSimpleSync(void) {
    WUDStartFastSyncSimple();
}
