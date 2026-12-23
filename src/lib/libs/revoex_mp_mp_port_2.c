/* lib/libs/revoex_mp_mp_port_2.c  0x801F4BF8-0x801F4D0C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F4BF8 size 0x114 likely: port and callback handling, call structure */
#pragma push
#pragma use_lmw_stmw off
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
s32 MP_PostDataCallback(u32 port, u32 aid, void *data, u32 size, u32 sequence);

static inline MPIndication *AllocCallbackBuffer(OSMessageQueue *queue) {
    MPIndication *indication;

    return MPiAllocateFromQueue(queue, (void **)&indication, OS_MESSAGE_BLOCK) == 0 ? indication : NULL;
}

/* Reports received data to the user of a port. Puts a type 3 record with sender, address, size and packet
 * number in the callback queue. */
s32 MP_PostDataCallback(u32 port, u32 aid, void *data, u32 size, u32 sequence) {
    OSMessageQueue *queue;
    MPIndication *indication;

    /* check the parameters; one packet holds less than 0x204 bytes */
    if (size == 0) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (port >= MP_MAX_NODES) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (size >= 0x204) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    /* take a free buffer and fill it */
    queue = &WORK->callbackBufferQueue;
    indication = AllocCallbackBuffer(queue);
    if (indication != NULL) {
        indication->result = MP_RESULT_OK;
        indication->value10 = aid;
        indication->value14 = (u32)data;
        indication->u18.values[0] = size;
        indication->u18.values[1] = sequence;
        if (port >= MP_MAX_NODES) {
            MP_FreeCallbackBuffer(queue, indication);
            return MP_RESULT_ILLEGAL_PARAMETER;
        }
        indication->result = MP_RESULT_OK;
        indication->port = port;
        indication->type = 3;
        /* the queue did not take it, so the buffer is free again */
        if (MPiQueueCallback(indication)) {
            MP_FreeCallbackBuffer(queue, indication);
        }
        return MP_RESULT_OK;
    }
    return MP_RESULT_ILLEGAL_PARAMETER;
}
#pragma pop
