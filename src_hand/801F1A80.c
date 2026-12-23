#define WB_R4H_MP
#include "wb/lib_r4h.h"

s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);

/* Puts a block back into the queue of free blocks. Returns 0 when the queue is full. */
s32 MP_FreeCallbackBuffer(OSMessageQueue *queue, void *block) {
    return OSSendMessage(queue, block, OS_MESSAGE_NOBLOCK);
}
