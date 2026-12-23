/* lib/libs/revoex_mp_mp__801F14E0.c: MPCleanup. Belongs to lib/libs/revoex_mp_mp.c, kept apart because its declarations differ from its neighbours'. */
/* 801F14E0 size 0x120 likely: local wireless multi-play layer over WD, call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

extern s32 MP_UsedFlag;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void *memset(void *dst, s32 value, u32 size);
s32 OSSendMessage(OSMessageQueue *queue, void *message, s32 flags);
s32 OSJoinThread(OSThread *thread, void **result);
s32 MPCleanup(void);
s32 MPiUnlockWirelessDriver(void);
void MPiCleanupWD(void);
void MP_DestroyNotifyThread(void);
void MP_StopThreads(void);
void MP_AbortSendQueues(void);
void MP_CleanupPorts(void);
void MP_CleanupBeacon(void);
void fn_801F47E0(void);
void MP_ClearThreads(void);
void MP_CleanupSendQueues(void);
void MP_ClearMember(void);

/* everybody else only reads the pointer */
static inline void SetWork(MPWork *work) {
    *(MPWork **)&MP_Work = work;
}

/* Ends the wireless play: stops the driver and all threads, drops waiting messages and frees the work memory.
 * Can also be called when the start has failed halfway. Always returns 0. */
s32 MPCleanup(void) {
    s32 enabled;

    /* stop everything that still runs, first the driver */
    MPiCleanupWD();
    MPiUnlockWirelessDriver();
    MP_DestroyNotifyThread();
    MP_StopThreads();
    MP_AbortSendQueues();
    /* from here on no part may use the work memory */
    enabled = OSDisableInterrupts();
    MP_UsedFlag = 0;
    MP_CleanupPorts();
    MP_CleanupBeacon();
    fn_801F47E0();
    if (MP_Work != (void *)0 && MP_Work->config.mode == MP_MODE_PARENT) {
        MP_ClearThreads();
    }
    MP_CleanupSendQueues();
    MP_ClearMember();
    if (MP_Work != (void *)0) {
        void (*freeFunc)(void *block);

        /* an empty message ends the callback thread; wait for its end */
        if (MP_Work->callbackThread.state != 0) {
            OSSendMessage(&MP_Work->callbackQueue, NULL, OS_MESSAGE_BLOCK);
            OSJoinThread(&MP_Work->callbackThread, NULL);
        }
        /* keep the free function, because the settings are cleared too */
        freeFunc = MP_Work->config.free;
        memset(MP_Work->sendRequests, 0, sizeof(MP_Work->sendRequests));
        memset(MP_Work, 0, sizeof(MPWork));
        /* the byte in front of the work memory tells how far it was moved to be aligned */
        freeFunc((u8 *)MP_Work - ((u8 *)MP_Work)[-1]);
    }
    SetWork(NULL);
    OSRestoreInterrupts(enabled);
    return MP_RESULT_OK;
}
