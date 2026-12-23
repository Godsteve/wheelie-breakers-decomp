#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);

/* Passes a message to the callback thread. Returns MP_RESULT_QUEUE_FULL when there is no room. */
s32 MPiQueueCallback(void *message) {
    MPWork *work = MP_Work;

    return OSSendMessage(&work->callbackQueue, message, OS_MESSAGE_NOBLOCK) ? MP_RESULT_OK : MP_RESULT_QUEUE_FULL;
}
