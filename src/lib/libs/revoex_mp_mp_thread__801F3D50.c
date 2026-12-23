/* lib/libs/revoex_mp_mp_thread__801F3D50.c: MP_ReceiveThread. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F3D50 size 0xEC likely: OS thread entry */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 MPiReceiveFrame(void *buffer, u32 size);

/* fills two buffers in turn and passes the frames to the main thread until the driver stops */
void *MP_ReceiveThread(void *arg) {
    s32 length;
    OSMessageQueue *freeFrames;
    OSMessageQueue *queue;
    void *buffer;
    MPWork *work = WORK;
    s32 i;
    void *buffers[2];
    MPReceivedFrame *frame;
    void *message;

    if (work == NULL) {
        return NULL;
    }
    for (i = 0; i < 2; i++) {
        buffers[i] = work->receiveBuffers[i];
    }
    i = 0;
    freeFrames = &work->receivedFrameQueue;
    queue = &work->receiveQueue;
    for (;;) {
        {
            buffer = buffers[i];
            length = MPiReceiveFrame(buffer, sizeof(work->receiveBuffers[0]));
            if (length == WD_RESULT_NOT_INITIALIZED) {
                OSSendMessage(&work->receiveQueue, NULL, OS_MESSAGE_BLOCK);
                break;
            }
            if (length >= 0) {
                OSReceiveMessage(freeFrames, &message, OS_MESSAGE_BLOCK);
                frame = message;
                frame->data = buffer;
                frame->length = length;
                OSSendMessage(queue, frame, OS_MESSAGE_BLOCK);
            }
            i++;
            if (i >= 2) {
                i = 0;
            }
        }
    }
    return NULL;
}
