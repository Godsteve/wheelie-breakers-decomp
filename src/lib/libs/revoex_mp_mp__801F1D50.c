/* lib/libs/revoex_mp_mp__801F1D50.c: MPiQueueCallback. Belongs to lib/libs/revoex_mp_mp.c, kept apart because its declarations differ from its neighbours'. */
/* 801F1D50 size 0x48 likely: local wireless multi-play layer over WD, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);

/* Passes a message to the callback thread. Returns MP_RESULT_QUEUE_FULL when there is no room. */
s32 MPiQueueCallback(void *message) {
    MPWork *work = MP_Work;

    return OSSendMessage(&work->callbackQueue, message, OS_MESSAGE_NOBLOCK) ? MP_RESULT_OK : MP_RESULT_QUEUE_FULL;
}
