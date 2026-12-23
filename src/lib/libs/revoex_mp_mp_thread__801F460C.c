/* lib/libs/revoex_mp_mp_thread__801F460C.c: MP_FrameAlarmStart. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F460C size 0x98 guess: sets the next frame alarm and posts to the frame queue */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

OSTime OSGetTime(void);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSTryWaitSemaphore(OSSemaphore *semaphore);
s32 OSSignalSemaphore(OSSemaphore *semaphore);

/* Alarm callback at the start of each radio frame (16.72 ms). Notes when the next frame is due and wakes the
 * main thread with a semaphore and a message. */
void MP_FrameAlarmStart(OSAlarm *alarm, void *context) {
    OSSemaphore *semaphore;
    MPWork *work = MP_Work;

    work->nextFrameTime = OSGetTime() + OSMicrosecondsToTicks(16720);
    semaphore = &work->frameSemaphore;
    /* take the semaphore first, so that its count never goes above 1 */
    OSTryWaitSemaphore(semaphore);
    OSSignalSemaphore(semaphore);
    OSSendMessage(&work->frameQueue, NULL, OS_MESSAGE_NOBLOCK);
}
