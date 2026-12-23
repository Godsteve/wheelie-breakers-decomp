/* lib/libs/revoex_mp_mp_thread__801F398C.c: MP_StartThreads. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F398C size 0x248 likely: thread entry / control, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

OSTime OSGetTime(void);
void *memset(void *dst, s32 value, u32 size);
void OSInitMessageQueue(OSMessageQueue *queue, void *messages, s32 count);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSCreateThread(OSThread *thread, void *(*start)(void *), void *arg, void *stackTop, u32 stackSize, s32 priority, u16 attributes);
s32 OSResumeThread(OSThread *thread);
void OSSetPeriodicAlarm(OSAlarm *alarm, OSTime start, OSTime period, void (*handler)(OSAlarm *alarm, void *context));
void *MP_ReceiveThread(void *arg);
void *MP_MainThread(void *arg);
void MP_FrameAlarmStart(OSAlarm *alarm, void *context);
void MP_PollAlarmPost(OSAlarm *alarm, void *context);

/* Starts the receive thread and the main thread of the local wireless code, then the two repeating alarms that
 * drive them. Returns an error when a thread cannot be created. */
s32 MP_StartThreads(void) {
    void *message;
    s32 i;

    /* the receive thread; the stack pointer starts at the end of the stack */
    if (!OSCreateThread(&WORK->receiveThread, MP_ReceiveThread, NULL, WORK->receiveStack + sizeof(WORK->receiveStack),
                        sizeof(WORK->receiveStack), WORK->config.threadPriority + 1, 0)) {
        return MP_RESULT_THREAD_ERROR;
    }
    OSResumeThread(&WORK->receiveThread);
    memset(WORK->receivedFrameMessages, 0, sizeof(WORK->receivedFrameMessages));
    /* make all 32 frame records free again */
    OSInitMessageQueue(&WORK->receivedFrameQueue, WORK->receivedFrameMessages, 32);
    memset(WORK->receivedFrames, 0, sizeof(WORK->receivedFrames));
    for (i = 0; i < 32; i++) {
        OSSendMessage(&WORK->receivedFrameQueue, &WORK->receivedFrames[i], OS_MESSAGE_NOBLOCK);
    }
    /* throw away old messages */
    while (OSReceiveMessage(&WORK->receiveQueue, &message, OS_MESSAGE_NOBLOCK)) {
    }
    /* the main thread */
    if (!OSCreateThread(&WORK->mainThread, MP_MainThread, NULL, WORK->mainStack + sizeof(WORK->mainStack),
                        sizeof(WORK->mainStack), WORK->config.threadPriority, 0)) {
        return MP_RESULT_THREAD_ERROR;
    }
    OSResumeThread(&WORK->mainThread);
    /* one alarm every 16.72 ms (one frame), one every second */
    WORK->nextFrameTime = OSGetTime() + OSMicrosecondsToTicks(16720);
    OSSetPeriodicAlarm(&WORK->frameAlarm, OSGetTime(), OSMicrosecondsToTicks(16720), MP_FrameAlarmStart);
    OSSetPeriodicAlarm(&WORK->secondAlarm, OSGetTime(), OSMicrosecondsToTicks(1000000), MP_PollAlarmPost);
    return MP_RESULT_OK;
}
