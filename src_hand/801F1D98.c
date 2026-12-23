#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *MP_Work;
extern s32 MP_UsedFlag;
extern s32 MP_Error;
extern MPErrorMessage lbl_80377840;

void *memset(void *dst, s32 value, u32 size);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);

/* Stores an error after which the wireless library cannot be used any more; later calls return
 * MP_RESULT_FATAL_ERROR. It also sends a message to the callback thread, but with the type -1, which belongs to none
 * of the groups that MP_CallbackThread (801F1600) handles, so the game is not told. This looks like a mistake of the
 * original. */
void MP_SetFatalError(s32 error) {
    MP_Error = error;
    if (MP_UsedFlag) {
        /* this message has its own memory, so it can be sent even when no request is free */
        memset(&lbl_80377840, 0, sizeof(lbl_80377840));
        lbl_80377840.error = error;
        if (MP_Work != NULL) {
            lbl_80377840.type = MP_RESULT_FATAL_ERROR;
            /* 0x2FF01 looks like a message type of the error group (0x2xxxx), but it is stored as the result */
            lbl_80377840.result = 0x2FF01;
            OSSendMessage(&MP_Work->callbackQueue, &lbl_80377840, OS_MESSAGE_NOBLOCK);
        }
    }
}
