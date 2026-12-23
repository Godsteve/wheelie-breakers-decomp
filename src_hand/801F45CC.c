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
