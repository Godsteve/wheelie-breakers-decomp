/* lib/libs/revoex_mp_mp_thread__801F37B4.c: MP_InitThreads. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F37B4 size 0x1D8 likely: thread entry / control, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
void OSInitMessageQueue(OSMessageQueue *queue, void *messages, s32 count);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
void OSInitSemaphore(OSSemaphore *semaphore, s32 count);
void OSCreateAlarm(OSAlarm *alarm);

/* Prepares everything that the wireless threads need: packet sizes, alarms, semaphores, message queues and
 * cleared thread stacks. The threads are not started here. */
s32 MP_InitThreads(void) {
    s32 i;

    MP_Work->pollsLeft = 0;
    /* the largest packets, with room for the header (6 bytes from the parent, 4 from a child) */
    MP_Work->maxSendSize = MP_Work->config.parentMaxSize + 6;
    MP_Work->maxReceiveSize = MP_Work->config.childMaxSize + 4;
    /* timers and the semaphores they signal */
    OSCreateAlarm(&MP_Work->pollAlarm);
    OSCreateAlarm(&WORK->frameAlarm);
    OSCreateAlarm(&WORK->secondAlarm);
    OSInitSemaphore(&WORK->frameSemaphore, 0);
    OSInitSemaphore(&WORK->pollSemaphore, 0);
    /* queues between the driver, the alarms and the threads */
    OSInitMessageQueue(&WORK->frameQueue, WORK->frameMessages, 1);
    OSInitMessageQueue(&WORK->receiveQueue, WORK->receiveMessages, 32);
    OSInitMessageQueue(&WORK->pollQueue, WORK->pollMessages, 1);
    memset(WORK->receivedFrameMessages, 0, sizeof(WORK->receivedFrameMessages));
    OSInitMessageQueue(&WORK->receivedFrameQueue, WORK->receivedFrameMessages, 32);
    /* put all 32 frame records in the queue of free records */
    memset(WORK->receivedFrames, 0, sizeof(WORK->receivedFrames));
    for (i = 0; i < 32; i++) {
        OSSendMessage(&WORK->receivedFrameQueue, &WORK->receivedFrames[i], OS_MESSAGE_NOBLOCK);
    }
    /* clear both threads and their stacks */
    memset(WORK->receiveStack, 0, sizeof(WORK->receiveStack));
    memset(&WORK->receiveThread, 0, sizeof(WORK->receiveThread));
    memset(WORK->mainStack, 0, sizeof(WORK->mainStack));
    memset(&WORK->mainThread, 0, sizeof(WORK->mainThread));
    return MP_RESULT_OK;
}
