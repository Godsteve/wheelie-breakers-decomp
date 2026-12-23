/* lib/libs/revoex_mp_mp_send__801F2D94.c: MP_SignalWaitCounter. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F2D94 size 0x60 guess: send queue handling, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 OSSignalSemaphore(OSSemaphore *semaphore);

/* the data of the finished message is passed, but not used */
void MP_SignalWaitCounter(u32 data) {
    s32 enabled = OSDisableInterrupts();

    if (--MP_Work->waitCount == 0 && MP_Work->waiting) {
        OSSignalSemaphore(&MP_Work->waitSemaphore);
    }
    OSRestoreInterrupts(enabled);
}
