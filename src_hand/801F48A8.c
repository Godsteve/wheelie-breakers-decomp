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
