/* lib/libs/revoex_mp_mp_thread__801F45CC.c: MP_PollAlarmHandler. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F45CC size 0x40 guess: thread entry / control, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSTryWaitSemaphore(OSSemaphore *semaphore);
s32 OSSignalSemaphore(OSSemaphore *semaphore);

/* Alarm callback that lets the main thread continue with its next poll. Taking the semaphore first keeps its
 * count at 1 at most. */
void MP_PollAlarmHandler(OSAlarm *alarm, void *context) {
    OSSemaphore *semaphore = &MP_Work->pollSemaphore;

    OSTryWaitSemaphore(semaphore);
    OSSignalSemaphore(semaphore);
}
