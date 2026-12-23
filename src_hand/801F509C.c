#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);
void MP_FinishSendRequest(s32 result, MPSendRequest *request);

/* Cancels all waiting beacon updates and clears the beacon data. */
void MP_CleanupBeacon(void) {
    OSMessageQueue *queue;
    MPSendRequest *request;
    MPWork *work = WORK;

    if (work == NULL) {
        return;
    }
    queue = &work->beaconQueue;
    /* tell everyone who still waits for a beacon that it was canceled */
    while (OSReceiveMessage(queue, &request, OS_MESSAGE_NOBLOCK)) {
        MP_FinishSendRequest(MP_RESULT_CANCELED, request);
    }
    {
        MPWork *current = WORK;
        memset(current->beaconMessages, 0, sizeof(current->beaconMessages));
        memset(&current->gameInfo, 0, sizeof(current->gameInfo));
        current->vtsf = 0;
        memset(current->tsfHistory, 0, sizeof(current->tsfHistory));
        current->tsfIndex = 0;
        current->tsfCount = 0;
    }
}
