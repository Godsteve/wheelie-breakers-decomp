#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

/* the library itself declares both handles volatile: libs/ipl/libs/RevoEX/include/private/wd.h */
typedef struct WDiWork {
    /* 0x00 */ volatile s32 fd;     /* driver, -1 when closed */
    /* 0x04 */ s32 initialized;
    /* 0x08 */ volatile s32 heap;
} WDiWork;

extern WDiWork wdifWork;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 IOS_Ioctlv(s32 fd, s32 command, u32 inCount, u32 outCount, IOSVector *vectors);

/* sends a command to the wireless driver */
s32 WDi_Ioctlv(s32 command, u32 inCount, u32 outCount, IOSVector *vectors) {
    s32 result;
    s32 enabled = OSDisableInterrupts();

    if (wdifWork.fd < 0) {
        result = WD_RESULT_NOT_INITIALIZED;
    } else {
        result = IOS_Ioctlv(wdifWork.fd, command, inCount, outCount, vectors);
    }
    OSRestoreInterrupts(enabled);
    return result;
}
