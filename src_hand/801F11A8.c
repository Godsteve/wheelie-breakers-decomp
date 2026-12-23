#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern const char lbl_802A2CE0[];   /* name of the driver's device */

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void *memset(void *dst, s32 value, u32 size);
s32 IOS_Open(const char *path, u32 flags);
WDWork *WDi_GetWork(void);
s32 WDi_SetupHeap(u32 size);

static inline s32 OpenDriver(s32 mode) {
    if (WDi_GetWork()->initialized == 0) {
        memset(WDi_GetWork(), 0, sizeof(WDWork));
        WDi_GetWork()->initialized = 1;
        WDi_GetWork()->heap = -1;
    }
    WDi_GetWork()->fd = IOS_Open(lbl_802A2CE0, mode | 0x10000);
    if (WDi_GetWork()->fd < 0) {
        return WDi_GetWork()->fd;
    }
    return WDi_SetupHeap(0x1000);
}

/* Opens the wireless driver, with interrupts off. mode is handed on to the driver. Returns
 * WD_RESULT_ALREADY_STARTED when it is open already. */
s32 WD_Startup(s32 mode) {
    s32 result;
    s32 enabled = OSDisableInterrupts();

    /* a valid file number means that the driver is open */
    if (WDi_GetWork()->fd >= 0) {
        result = WD_RESULT_ALREADY_STARTED;
    } else {
        result = OpenDriver(mode);
    }
    OSRestoreInterrupts(enabled);
    return result;
}
