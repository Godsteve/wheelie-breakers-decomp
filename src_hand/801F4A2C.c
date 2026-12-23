#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 MPiAllocateFromQueue(OSMessageQueue *queue, void **block, s32 blocking);
s32 MP_FreeCallbackBuffer(OSMessageQueue *queue, void *block);
s32 MPiQueueCallback(void *message);
void MP_SetFatalError(s32 error);

static inline MPIndication *AllocCallback(OSMessageQueue *queue) {
    MPIndication *indication;

    return MPiAllocateFromQueue(queue, (void **)&indication, OS_MESSAGE_BLOCK) == 0 ? indication : NULL;
}

/* tells the user that the start is over */
s32 MP_StartupCallback(void) {
    OSMessageQueue *queue = &WORK->callbackBufferQueue;
    MPIndication *indication = AllocCallback(queue);

    if (indication != NULL) {
        indication->result = MP_RESULT_OK;
        indication->type = 1;
        indication->port = -1;
        if (MPiQueueCallback(indication)) {
            MP_FreeCallbackBuffer(queue, indication);
        }
        return MP_RESULT_OK;
    }
    MP_SetFatalError(1);
    return MP_RESULT_FATAL_ERROR;
}
