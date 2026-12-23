#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

s32 OSReceiveMessage(OSMessageQueue *queue, void *message, s32 flags);
void MP_FinishSendRequest(s32 result, MPSendRequest *request);

/* Called when a beacon was sent. Finishes the oldest waiting beacon request successfully. */
void MP_BeaconDone(void) {
    MPSendRequest *request;

    if (OSReceiveMessage(&MP_Work->beaconQueue, &request, OS_MESSAGE_NOBLOCK)) {
        MP_FinishSendRequest(MP_RESULT_OK, request);
    }
}
