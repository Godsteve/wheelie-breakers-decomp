/* lib/libs/revoex_mp_mp_send__801F2DF4.c: MP_WaitCounter. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F2DF4 size 0x6C guess: send queue handling, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 OSWaitSemaphore(OSSemaphore *semaphore);

/* Waits until the counter of the wireless library becomes 0. waiting tells the other side that the semaphore
 * has to be raised. */
void MP_WaitCounter(void) {
    s32 enabled = OSDisableInterrupts();

    if (MP_Work->waitCount) {
        MP_Work->waiting = 1;
        OSWaitSemaphore(&MP_Work->waitSemaphore);
        MP_Work->waiting = 0;
    }
    OSRestoreInterrupts(enabled);
}
