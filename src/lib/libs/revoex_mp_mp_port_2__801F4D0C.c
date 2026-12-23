/* lib/libs/revoex_mp_mp_port_2__801F4D0C.c: MP_PostConnectCallback. Belongs to lib/libs/revoex_mp_mp_port_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801F4D0C size 0xF0 likely: port and callback handling, call structure */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *memcpy(void *dst, const void *src, u32 size);
s32 MPiAllocateFromQueue(OSMessageQueue *queue, void **block, s32 blocking);
s32 MP_FreeCallbackBuffer(OSMessageQueue *queue, void *block);
s32 MPiQueueCallback(void *message);
void MP_PostConnectCallback(u32 aid, const MACAddress *macAddress, const u8 *userData, u32 length);

static inline MPIndication *AllocCallbackBuffer(OSMessageQueue *queue) {
    MPIndication *indication;

    return MPiAllocateFromQueue(queue, (void **)&indication, OS_MESSAGE_BLOCK) == 0 ? indication : NULL;
}

/* Reports that a console has connected. Puts a type 4 record with its number, address and user data in the
 * callback queue. */
void MP_PostConnectCallback(u32 aid, const MACAddress *macAddress, const u8 *userData, u32 length) {
    OSMessageQueue *queue = &WORK->callbackBufferQueue;
    MPIndication *indication = AllocCallbackBuffer(queue);

    if (indication != NULL) {
        indication->result = MP_RESULT_OK;
        indication->value10 = aid;
        indication->value40 = length;
        /* length of the user data without its first 8 bytes */
        indication->value14 = length >= 8 ? length - 8 : 0;
        memcpy(&indication->u18.macAddress, macAddress, sizeof(MACAddress));
        memcpy(indication->u20.userData, userData, sizeof(indication->u20.userData));
        indication->result = MP_RESULT_OK;
        indication->type = 4;
        /* the event belongs to no single port */
        indication->port = -1;
        /* the queue did not take it, so the buffer is free again */
        if (MPiQueueCallback(indication)) {
            MP_FreeCallbackBuffer(queue, indication);
        }
    }
}
