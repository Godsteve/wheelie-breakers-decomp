/* lib/libs/revoex_mp_mp_port__801F4AD8.c: MP_CleanupPorts. Belongs to lib/libs/revoex_mp_mp_port.c, kept apart because its declarations differ from its neighbours'. */
/* 801F4AD8 size 0xCC guess: port and callback handling, call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
s32 MPiAllocateFromQueue(OSMessageQueue *queue, void **block, s32 blocking);
s32 MP_FreeCallbackBuffer(OSMessageQueue *queue, void *block);
s32 MPiQueueCallback(void *message);

static inline MPIndication *AllocCallback(OSMessageQueue *queue) {
    MPIndication *indication;

    return MPiAllocateFromQueue(queue, (void **)&indication, OS_MESSAGE_BLOCK) == 0 ? indication : NULL;
}

/* tells the user that the end begins and forgets the sequence numbers */
void MP_CleanupPorts(void) {
    MPWork *work = WORK;
    OSMessageQueue *queue;
    MPIndication *indication;

    if (work == NULL) {
        return;
    }
    queue = &work->callbackBufferQueue;
    indication = AllocCallback(queue);
    if (indication != NULL) {
        indication->result = MP_RESULT_OK;
        indication->type = 2;
        indication->port = -1;
        if (MPiQueueCallback(indication)) {
            MP_FreeCallbackBuffer(queue, indication);
        }
    }
    {
        MPWork *current = WORK;
    memset(current->sendSequence, 0, sizeof(current->sendSequence));
    memset(current->receiveSequence, 0, sizeof(current->receiveSequence));
    }
}
