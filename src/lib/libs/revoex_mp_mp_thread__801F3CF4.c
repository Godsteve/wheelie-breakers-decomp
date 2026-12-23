/* lib/libs/revoex_mp_mp_thread__801F3CF4.c: MP_NotifyMainThread. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F3CF4 size 0x5C likely: thread entry / control, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);

/* Sends an empty frame record to the main thread. This wakes it when it waits for received data that will not
 * come. */
void MP_NotifyMainThread(void) {
    MPWork *work = MP_Work;
    MPReceivedFrame *frame;
    void *message;

    /* take a free record; waits until one is available */
    OSReceiveMessage(&work->receivedFrameQueue, &message, OS_MESSAGE_BLOCK);
    frame = message;
    frame->data = NULL;
    frame->length = 0;
    OSSendMessage(&work->receiveQueue, frame, OS_MESSAGE_BLOCK);
}
