/* lib/libs/revoex_mp_mp_send__801F2580.c: MP_AbortSendQueues. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F2580 size 0xB8 likely: returns every queued request to the free list with error -0x100 */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
void MPiInsertListData(MPListNode *position, MPListNode *node);
MPListNode *MPiRemoveListData(MPListNode *node);
void MPiNotifyDataSentToPort(s32 result, MPSendRequest *request);

/* every request that still waits ends with "canceled" */
void MP_AbortSendQueues(void) {
    s32 i;
    MPSendRequest *request;
    MPListNode *node;
    MPListNode *freeList;
    MPListNode **last;
    MPWork *work = WORK;
    OSMutex *mutex;

    if (work == NULL) {
        return;
    }
    mutex = &work->listMutex;
    OSLockMutex(mutex);
    node = work->listNodes;
    freeList = &work->freeList;
    last = &freeList->prev;
    for (i = 0; i < 32; i++, node++) {
        if (node->list != NULL && node->list != freeList) {
            request = node->request;
            MPiRemoveListData(node);
            node->request = NULL;
            MPiInsertListData(*last, node);
            MPiNotifyDataSentToPort(MP_RESULT_CANCELED, request);
        }
    }
    OSUnlockMutex(mutex);
}
