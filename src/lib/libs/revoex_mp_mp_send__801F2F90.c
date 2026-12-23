/* lib/libs/revoex_mp_mp_send__801F2F90.c: MP_BuildSendPacketB. Belongs to lib/libs/revoex_mp_mp_send.c, kept apart because its declarations differ from its neighbours'. */
/* 801F2F90 size 0x158 guess: send queue handling, call structure */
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
s32 AppendBlockToFrame(u16 *frame, u32 capacity, const MPSendRequest *request);

/* Fills a frame with waiting requests. It takes those whose missing receivers are all asked by this poll. When there
 * is none, the frame gets an empty header. Returns the number of bytes. */
s32 MP_BuildSendPacketB(u16 *frame, u32 capacity, u32 pollBitmap, s32 lastPoll) {
    MPListNode *next;
    u32 otherChildren;
    MPListNode *sentList;
    u32 portBit;
    OSMutex *mutex;
    MPWork *work;
    s32 added;
    u8 *position;
    u32 length;
    u32 i;
    u32 usedPorts;
    MPListNode *node;
    s32 size;
    u32 port;
    MPSendRequest *request;

    if (capacity < 2) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    position = (u8 *)frame;
    length = 0;
    work = MP_Work;
    mutex = &work->listMutex;
    OSLockMutex(mutex);
    otherChildren = ~pollBitmap;        /* children this poll does not ask */
    sentList = &work->sentList;
    added = 0;
    usedPorts = 0;
    for (i = 0; i < 8; i++) {
        for (node = work->sendLists[i].next; node != node->list; node = next) {
            request = node->request;
            port = request->port;
            next = node->next;
            if (request->restBitmap == 0 || (request->restBitmap & otherChildren) || (usedPorts & (portBit = 1 << port))) {
                usedPorts &= 1 << port;
                continue;
            }
            size = AppendBlockToFrame((u16 *)position, capacity - length, request);
            if (size <= 0) {
                usedPorts &= portBit;
                continue;
            }
            added = 1;
            MPiRemoveListData(node);
            MPiInsertListData(sentList->prev, node);
            position += size;
            length += size;
        }
    }
    OSUnlockMutex(mutex);
    if (!added) {
        *(u16 *)position = 0;
        length += 2;
    }
    if (lastPoll) {
        *frame |= 0x80;
    }
    return length;
}
