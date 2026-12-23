/* lib/libs/revoex_mp_mp_send__801F2CCC.c: MP_CancelSends. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F2CCC size 0xC8 likely: send queue handling, call structure */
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
u32 MP_GetConnectedBitmap(void);

/* ends the requests whose last missing children are gone */
void MP_CancelSends(void) {
    u32 connected;
    MPListNode *next;
    MPSendRequest *request;
    MPListNode *freeList;
    OSMutex *mutex;
    MPWork *work;
    u32 i;
    MPListNode *node;

    connected = MP_GetConnectedBitmap();
    work = WORK;
    mutex = &work->listMutex;
    OSLockMutex(mutex);
    freeList = &work->freeList;
    for (i = 0; i < 8; i++) {
        node = work->sendLists[i].next;
        while (node != node->list) {
            request = node->request;
            next = node->next;
            request->restBitmap &= connected;
            request->restBitmap &= connected;
            if (request->restBitmap == 0) {
                MPiRemoveListData(node);
                node->request = NULL;
                MPiInsertListData(freeList->prev, node);
                MPiNotifyDataSentToPort(MP_RESULT_OK, request);
            }
            node = next;
        }
    }
    OSUnlockMutex(mutex);
}
