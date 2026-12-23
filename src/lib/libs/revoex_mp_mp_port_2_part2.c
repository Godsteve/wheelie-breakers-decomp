/* lib/libs/revoex_mp_mp_port_2_part2.c  0x801F4EBC-0x801F4FC8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F4EBC size 0x10C likely: port and callback handling, call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 MP_FreeCallbackBuffer(OSMessageQueue *queue, void *block);
void MP_SignalWaitCounter(u32 data);

static inline void CallPort(MPWork *work, s32 port, MPIndication *indication) {
    void (*callback)(s32 type, MPIndication *indication) = work->config.ports[port].callback;

    if (callback != NULL) {
        indication->arg = work->config.ports[port].arg;
        callback(indication->type, indication);
    }
    switch (indication->type) {
    case 3:
        MP_SignalWaitCounter(indication->value14);
        break;
    default:
        break;
    }
}

/* port -1: the message is for every port */
void MP_DispatchCallback(MPIndication *indication) {
    MPWork *work;
    u32 i;

    if ((u32)indication->port == 0xFFFFFFFF) {
        work = WORK;
        for (i = 0; i < MP_MAX_NODES; i++) {
            indication->port = i;
            CallPort(work, i, indication);
        }
    } else {
        work = WORK;
        CallPort(work, indication->port, indication);
    }
    MP_FreeCallbackBuffer(&work->callbackBufferQueue, indication);
}
#pragma pop
