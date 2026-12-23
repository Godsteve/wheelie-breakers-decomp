/* lib/libs/revoex_mp_mp_wd__801F1E24.c: MP_StartWD. Belongs to lib/libs/revoex_mp_mp_wd.c, kept apart because its declarations differ from its neighbours'. */
/* 801F1E24 size 0x14C likely: WD_Startup caller */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)
extern WDInfo lbl_80377860;

OSTime OSGetTime(void);
void OSSleepTicks(OSTime ticks);
void *memcpy(void *dst, const void *src, u32 size);
s32 WD_Startup(s32 mode);
s32 WD_Cleanup(void);
s32 WD_GetInfo(WDInfo *info);
s32 StartParent(void);

static inline s32 ReadDriverInfo(void) {
    s32 result = WD_GetInfo(&lbl_80377860);

    if (result < 0) {
        return result;
    }
    memcpy(&WORK->macAddress, &lbl_80377860.macAddress, sizeof(MACAddress));
    WORK->channelBitmap = lbl_80377860.channelBitmap;
    return MP_RESULT_OK;
}

/* Starts the wireless driver and then the parent mode; other modes are refused. While the driver answers -6
 * (probably still busy with an earlier stop) it tries again every 10 milliseconds, for up to 30 seconds. Returns
 * MP_RESULT_OK or an error. */
s32 MP_StartWD(void) {
    s32 result;
    s32 driverMode;
    OSTime limit;

    switch (WORK->config.mode) {
    case MP_MODE_PARENT:
        driverMode = 1;
        break;
    default:
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    limit = OSGetTime() + OSMillisecondsToTicks(30000);
    for (;;) {
        result = WD_Startup(driverMode);
        if (result != -6) {
            break;
        }
        OSSleepTicks(OSMillisecondsToTicks((OSTime)10));
        if (OSGetTime() > limit) {
            return MP_RESULT_TIMEOUT;
        }
    }
    if (result < 0) {
        return result;
    }
    ReadDriverInfo();
    result = StartParent();
    if (result < 0) {
        WD_Cleanup();
        return result;
    }
    return MP_RESULT_OK;
}
