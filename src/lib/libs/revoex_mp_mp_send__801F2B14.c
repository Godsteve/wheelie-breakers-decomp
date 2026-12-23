/* lib/libs/revoex_mp_mp_send__801F2B14.c: MP_ProcessAcks. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F2B14 size 0x1B8 likely: send queue handling, call structure */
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


void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
void MP_SetFatalError(s32 error);
void MPiInsertListData(MPListNode *position, MPListNode *node);
MPListNode *MPiRemoveListData(MPListNode *node);
void MPiNotifyDataSentToPort(s32 result, MPSendRequest *request);
u32 MP_GetConnectedBitmap(void);

static inline s32 GetPriority(u32 port, u32 *priority) {
    u32 value;

    if (priority == (void *)0 || port >= MP_MAX_NODES) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    value = WORK->config.ports[port].priority;
    if (value >= MP_NUM_PRIORITIES) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    *priority = value;
    return MP_RESULT_OK;
}

static inline MPListNode *NewListNode(MPSendRequest *request) {
    MPListNode *node = MPiRemoveListData(WORK->freeList.next);

    if (node != (void *)0) {
        node->request = request;
    }
    return node;
}

static inline void QueueRequest(MPListNode *list, MPSendRequest *request) {
    MPListNode *node;

    OSLockMutex(&WORK->listMutex);
    node = NewListNode(request);
    if (node == (void *)0) {
        MP_SetFatalError(2);
    } else {
        MPiInsertListData(list->prev, node);
    }
    OSUnlockMutex(&WORK->listMutex);
}

/* children that left do not answer any more */
static inline s32 UpdateRestBitmap(MPSendRequest *request) {
    request->restBitmap &= MP_GetConnectedBitmap();
    return request->restBitmap != 0;
}

/* takes the children that answered out of the requests that were sent */
void MP_ProcessAcks(u32 ackBitmap) {
    MPWork *work;
    MPSendRequest *request;
    MPListNode *node;
    u32 connected;
    u32 rest;

    connected = MP_GetConnectedBitmap();
    OSLockMutex(&WORK->listMutex);
    work = WORK;
    while ((node = MPiRemoveListData(work->sentList.next)) != (void *)0) {
        request = node->request;
        node->request = (void *)0;
        MPiInsertListData(work->freeList.prev, node);
        rest = request->restBitmap & ~ackBitmap & connected;
        request->restBitmap = rest;
        if ((request->port & 8) && rest) {
            if (UpdateRestBitmap(request)) {
                u32 priority;

                if (GetPriority(request->port, &priority) == MP_RESULT_OK) {
                    QueueRequest(&WORK->sendLists[priority * 2], request);
                } else {
                    MPiNotifyDataSentToPort(MP_RESULT_ILLEGAL_PARAMETER, request);
                }
            } else {
                MPiNotifyDataSentToPort(MP_RESULT_OK, request);
            }
        } else {
            MPiNotifyDataSentToPort(MP_RESULT_OK, request);
        }
    }
    OSUnlockMutex(&WORK->listMutex);
}
