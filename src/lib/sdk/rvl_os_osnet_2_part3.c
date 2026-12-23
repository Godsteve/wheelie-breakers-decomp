/* lib/sdk/rvl_os_osnet_2_part3.c  0x80131540-0x8013155C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

extern s32 NWC24ShutdownBusy;
s32 NWC24iRequestShutdownCallback(s32 arg0, s32 *arg1);

/* 80131540 size 0x1C guess: stores the async result and clears the busy flag */
s32 NWC24iRequestShutdownCallback(s32 arg0, s32 *arg1) {
    if (arg1 != NULL) {
        *arg1 = arg0;
    }
    NWC24ShutdownBusy = 0;
    return 0;
}
