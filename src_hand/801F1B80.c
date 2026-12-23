#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
void MP_FinishSendRequest(s32 result, MPSendRequest *request);

static inline s32 QueueMessage(MPWork *work, void *message) {
    return OSSendMessage(&work->callbackQueue, message, OS_MESSAGE_NOBLOCK) ? MP_RESULT_OK : MP_RESULT_QUEUE_FULL;
}

/* Finishes a send request: stores the result and passes the request to the callback thread. If that queue is
 * full, the request goes back to the free ones and the game is not told. */
void MP_FinishSendRequest(s32 result, MPSendRequest *request) {
    MPWork *work = MP_Work;

    request->result = result;
    if (QueueMessage(work, request) != MP_RESULT_OK) {
        OSSendMessage(&work->sendBufferQueue, request, OS_MESSAGE_NOBLOCK);
    }
}
