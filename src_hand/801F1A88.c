#define WB_R4H_MP
#include "wb/lib_r4h.h"

/* the library was built with the pointer form of NULL; with a plain 0 the compiler folds the comparison */
#undef NULL
#define NULL ((void *)0)

extern MPWork *const MP_Work;

s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);

/* Takes a free send request. With blocking = 1 it waits for one, else it returns MP_RESULT_QUEUE_FULL when
 * there is none. MP_RESULT_CANCELED means that an empty message came instead of a request. */
s32 MP_AllocSendBuffer(MPSendRequest **request, s32 blocking) {
    MPSendRequest *message;

    if (blocking == 1) {
        OSReceiveMessage(&MP_Work->sendBufferQueue, &message, OS_MESSAGE_BLOCK);
    } else if (!OSReceiveMessage(&MP_Work->sendBufferQueue, &message, OS_MESSAGE_NOBLOCK)) {
        *request = NULL;
        return MP_RESULT_QUEUE_FULL;
    }
    *request = message;
    return message == NULL ? MP_RESULT_CANCELED : MP_RESULT_OK;
}
