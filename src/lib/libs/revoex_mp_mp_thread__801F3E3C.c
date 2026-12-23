/* lib/libs/revoex_mp_mp_thread__801F3E3C.c: MP_MainThread. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F3E3C size 0x3B0 likely: OS thread entry */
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


s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void *memset(void *dst, s32 value, u32 size);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSWaitSemaphore(OSSemaphore *semaphore);
void OSSetAlarm(OSAlarm *alarm, OSTime delay, void (*handler)(OSAlarm *alarm, void *context));
s32 MPiSendFrame(void *data, u32 size, const WDMpFrameParam *frameParam);
s32 MPiChangeVTSF(void);
s32 MP_BuildSendPacketB(u16 *frame, u32 capacity, u32 pollBitmap, s32 lastPoll);
void MP_CancelSends(void);
void MP_CheckKeepAlive(void);
void MP_WaitCounter(void);
u16 MP_ComputePollTime(u32 bytesToSend, u16 childSize, u16 pollBitmap);
u32 ParseMPEndIndication(void *indication, u32 length, u32 pollBitmap);
void MP_PollAlarmHandler(OSAlarm *alarm, void *context);

static inline s32 GetPollsPerFrame(void) {
    s32 polls = WORK->config.pollsPerFrame;

    if (polls <= 0 || polls > 6) {
        polls = 6;
    }
    return polls;
}

static inline s32 HasNoChildren(MPWork *work) {
    return work->connectedBitmap == 0;
}

/* one round for each frame of the radio: sends the queues with polls and evaluates the answers */
static inline s32 RunMainLoop(void) {
    MPWork *work = WORK;
    u32 pollBitmap;
    s32 lastPoll;
    u32 length;
    void *data;
    u32 bitmap;
    MPReceivedFrame *frame;
    s32 size;
    u32 answered;
    s32 result;
    void *stop;
    void *received;
    void *message;

    pollBitmap = 0;
    for (;;) {
        while (HasNoChildren(work)) {
            if (OSReceiveMessage(&WORK->receiveQueue, &message, OS_MESSAGE_NOBLOCK) && message == (void *)0) {
                return MP_RESULT_CANCELED;
            }
            MP_CancelSends();
            OSSetAlarm(&WORK->pollAlarm, OSMicrosecondsToTicks(500), MP_PollAlarmHandler);
            OSWaitSemaphore(&WORK->pollSemaphore);
            OSWaitSemaphore(&WORK->frameSemaphore);
        }
        if (OSReceiveMessage(&work->pollQueue, &message, OS_MESSAGE_NOBLOCK)) {
            MP_CheckKeepAlive();
            if (WORK->config.pollsPerFrame == 0) {
                MPiChangeVTSF();
            }
        }
        if (OSReceiveMessage(&WORK->frameQueue, &message, OS_MESSAGE_NOBLOCK)) {
            if (WORK->config.pollsPerFrame != 0) {
                MPiChangeVTSF();
            }
            WORK->pollsLeft = GetPollsPerFrame();
            pollBitmap = (u16)WORK->connectedBitmap;
        }
        lastPoll = WORK->pollsLeft <= 1 ? 1 : 0;
        MP_CancelSends();
        result = MP_BuildSendPacketB((u16 *)WORK->sendBuffer, WORK->maxSendSize, pollBitmap, lastPoll);
        if (result < 0) {
            answered = 0;
            continue;
        }
        size = result;
        memset(&WORK->frameParam, 0, sizeof(WORK->frameParam));
        WORK->frameParam.unk0 = 0;
        WORK->frameParam.unk2 = 0;
        WORK->frameParam.unk4 = 0;
        WORK->frameParam.childSize = WORK->config.childMaxSize + 4;
        WORK->frameParam.pollBitmap = pollBitmap;
        if (lastPoll) {
            WORK->frameParam.pollTime = MP_ComputePollTime(size, WORK->frameParam.childSize, WORK->frameParam.pollBitmap);
        } else {
            WORK->frameParam.pollTime = 0;
        }
        WORK->frameParam.unkC = 0;
        bitmap = WORK->frameParam.pollBitmap;
        if (MPiSendFrame(WORK->sendBuffer, size, &WORK->frameParam) == MP_RESULT_OK) {
            OSReceiveMessage(&WORK->receiveQueue, &received, OS_MESSAGE_BLOCK);
            frame = received;
            if (frame == (void *)0) {
                return MP_RESULT_CANCELED;
            }
            data = frame->data;
            length = frame->length;
            memset(frame, 0, sizeof(MPReceivedFrame));
            OSSendMessage(&WORK->receivedFrameQueue, frame, OS_MESSAGE_BLOCK);
            MP_WaitCounter();
            if (length > 0x2000) {
                length = 0;
            }
            answered = ParseMPEndIndication(data, length, bitmap);
        } else {
            if (OSReceiveMessage(&WORK->receiveQueue, &stop, OS_MESSAGE_NOBLOCK) == 1 && stop == (void *)0) {
                return MP_RESULT_CANCELED;
            }
            answered = 0;
        }
        if ((bitmap & 0xFFFE) == answered) {
            s32 enabled = OSDisableInterrupts();

            WORK->pollsLeft--;
            OSRestoreInterrupts(enabled);
        } else if (lastPoll) {
            pollBitmap &= ~answered;
        }
        OSSetAlarm(&WORK->pollAlarm, OSMicrosecondsToTicks(500), MP_PollAlarmHandler);
        OSWaitSemaphore(&WORK->pollSemaphore);
        if (WORK->pollsLeft <= 0) {
            OSWaitSemaphore(&WORK->frameSemaphore);
        }
    }
}

/* Main thread of the local wireless code. For each radio frame it sends the queued data together with polls to
 * the connected consoles and evaluates their answers. A frame has up to six exchanges; one counts as done only
 * when all polled consoles have answered. An empty message in the receive queue ends the thread. */
void *MP_MainThread(void *arg) {
    RunMainLoop();
    return NULL;
}
