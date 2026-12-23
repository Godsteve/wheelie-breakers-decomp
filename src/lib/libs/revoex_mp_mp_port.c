/* lib/libs/revoex_mp_mp_port.c  0x801F48A8-0x801F4AD8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F48A8 size 0x184 likely: port and callback handling, call structure */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
void OSInitMessageQueue(OSMessageQueue *queue, void *messages, s32 count);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);

/* Resets the packet numbers of all ports and puts all 32 callback buffers in the queue of free buffers. */
s32 MP_InitPorts(void) {
    MPWork *work = WORK;
    s32 i;
    s32 j;

    memset(work->sendSequence, 0, sizeof(work->sendSequence));
    memset(work->receiveSequence, 0, sizeof(work->receiveSequence));
    for (i = 0; i < MP_MAX_NODES; i++) {
        for (j = 0; j < 8; j++) {
            /* the next packet expected from each console on each of the 8 ports is number 1 */
            work->receiveSequence[j][i] = 1;
        }
    }
    {
        MPIndication *buffers;
        MPWork *current = WORK;
        OSMessageQueue *queue;
        s32 i;

        /* every buffer is free at the start */
        buffers = current->callbackBuffers;
        memset(buffers, 0, sizeof(current->callbackBuffers));
        queue = &current->callbackBufferQueue;
        OSInitMessageQueue(queue, current->callbackBufferMessages, 32);
        for (i = 0; i < 32; i++) {
            OSSendMessage(queue, &buffers[i], OS_MESSAGE_NOBLOCK);
        }
    }
    return MP_RESULT_OK;
}

/* 801F4A2C size 0xAC guess: port and callback handling, call structure */
#pragma push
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
#pragma pop
