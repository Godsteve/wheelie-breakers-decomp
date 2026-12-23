/* lib/libs/revoex_mp_mp_send__801F265C.c: MP_SendRequest. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F265C size 0x2B4 likely: send queue handling, call structure */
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

extern s32 MP_UsedFlag;
extern s32 MP_Error;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
s32 MP_AllocSendBuffer(MPSendRequest **request, s32 blocking);
s32 MP_FreeSendBuffer(MPSendRequest *request);
void MPiWaitForResponse(MPSendRequest *request, s32 blocking);
void MP_SetFatalError(s32 error);
void MPiInsertListData(MPListNode *position, MPListNode *node);
MPListNode *MPiRemoveListData(MPListNode *node);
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

/* header, data, sequence number and list of receivers */
static inline u32 GetBlockSize(u32 size, u32 port, u32 destBitmap) {
    return 2 + size + ((port & 8) ? 2 : 0) + ((destBitmap & 0xFFFE) != 0xFFFE ? 2 : 0);
}

static inline u16 NextSequence(u32 stream) {
    s32 enabled = OSDisableInterrupts();
    u16 sequence = WORK->sendSequence[stream]++;

    OSRestoreInterrupts(enabled);
    return sequence;
}

/* Puts data into the send queue of the wireless library. With blocking it waits until the data is sent, else
 * callback is called later. destBitmap has one bit for each receiver; size must be even. Returns MP_RESULT_OK
 * or an error. */
s32 MP_SendRequest(const void *data, u32 size, u32 port, u32 destBitmap, u32 *restBitmapOut,
                   void (*callback)(s32 result, MPIndication *indication), void *arg, s32 blocking) {
    MPSendRequest *request;
    u32 priority;
    s32 result;
    s32 enabled;

    if (!MP_UsedFlag) {
        return MP_RESULT_NOT_INITIALIZED;
    }
    if (MP_Error) {
        return MP_RESULT_FATAL_ERROR;
    }
    /* data with its header must fit into one frame */
    if (GetBlockSize(size, port, destBitmap) > WORK->maxSendSize) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (size & 1) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    /* take a free request and fill it */
    result = MP_AllocSendBuffer(&request, blocking);
    if (result < 0) {
        return result;
    }
    request->type = MP_REQUEST_SEND;
    request->callback = callback;
    request->blocking = blocking;
    request->arg = arg;
    request->data = data;
    request->size = size;
    request->port = port;
    request->destBitmap = destBitmap;
    request->restBitmap = destBitmap;
    request->restBitmapOut = restBitmapOut;
    /* ports 8 to 15 number their packets */
    if (port & 8) {
        request->sequence = NextSequence(port & 7);
    } else {
        request->sequence = 0;
    }
    /* wait only for receivers that are connected now */
    UpdateRestBitmap(request);
    /* each port has a priority; new requests go into the second list of it */
    result = GetPriority(port, &priority);
    if (result == MP_RESULT_OK) {
        enabled = OSDisableInterrupts();
        QueueRequest(&WORK->sendLists[priority * 2 + 1], request);
        MPiWaitForResponse(request, blocking);
        OSRestoreInterrupts(enabled);
    }
    /* nobody else gives the request back in these cases */
    if (blocking || result != MP_RESULT_OK) {
        MP_FreeSendBuffer(request);
    }
    if (result < 0) {
        return result;
    }
    return MP_RESULT_OK;
}
