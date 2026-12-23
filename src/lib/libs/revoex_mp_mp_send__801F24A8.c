/* lib/libs/revoex_mp_mp_send__801F24A8.c: MP_InitSendQueues. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F24A8 size 0xD0 likely: send queue handling, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *NETMemSet(void *dst, s32 value, u32 size);
void OSInitMutex(OSMutex *mutex);
void OSInitSemaphore(OSSemaphore *semaphore, s32 count);
void MPiInitList(MPListNode *list, MPListNode *nodes, u32 count);

/* Prepares the lists of the wireless send queue: 32 free list nodes, an empty list of sent requests and eight
 * empty send lists. Also makes the lock and the semaphore for waiting. Always returns MP_RESULT_OK. */
s32 MP_InitSendQueues(void) {
    MPListNode *nodes;
    MPWork *work = WORK;
    s32 i;

    nodes = work->listNodes;
    NETMemSet(nodes, 0, sizeof(work->listNodes));
    MPiInitList(&work->freeList, nodes, 32);
    MPiInitList(&work->sentList, NULL, 0);
    /* two lists for each of the four priorities */
    for (i = 0; i < 8; i++) {
        MPiInitList(&work->sendLists[i], NULL, 0);
    }
    {
        MPWork *current = WORK;
        OSInitMutex(&current->listMutex);
        OSInitSemaphore(&current->waitSemaphore, 1);
        current->waitCount = 0;
        current->waiting = 0;
    }
    return MP_RESULT_OK;
}
