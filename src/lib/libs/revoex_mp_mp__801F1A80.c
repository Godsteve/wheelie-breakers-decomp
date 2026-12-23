/* lib/libs/revoex_mp_mp__801F1A80.c: MP_FreeCallbackBuffer. Belongs to lib/libs/revoex_mp_mp.c, kept apart because its declarations differ from its neighbours'. */
/* 801F1A80 size 0x8 likely: local wireless multi-play layer over WD, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);

/* Puts a block back into the queue of free blocks. Returns 0 when the queue is full. */
s32 MP_FreeCallbackBuffer(OSMessageQueue *queue, void *block) {
    return OSSendMessage(queue, block, OS_MESSAGE_NOBLOCK);
}
