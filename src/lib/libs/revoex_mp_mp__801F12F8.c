/* lib/libs/revoex_mp_mp__801F12F8.c: MPStartup. Belongs to lib/libs/revoex_mp_mp.c, kept apart because its declarations differ from its neighbours'. */
/* 801F12F8 size 0x1E8 likely: start-up entry called by the game (80106E88) */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

extern s32 MP_UsedFlag;
extern s32 MPi_ncdLockId;
extern s32 lbl_803B2858;            /* the version was registered */
extern const char *lbl_803B1DD0;    /* version text */

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void OSRegisterVersion(const char *version);
s32 NWC24SuspendScheduler(void);
s32 NCDLockWirelessDriver(void);
s32 MPCleanup(void);
s32 MP_InitWork(const MPConfig *config);
s32 MP_InitMembers(void);
s32 MP_InitSendQueues(void);
s32 MP_InitThreads(void);
s32 MP_InitNotifyThread(void);
s32 MP_InitBeacon(void);
s32 MP_InitPorts(void);
s32 MPiUnlockWirelessDriver(void);
s32 fn_801F2578(void);
s32 MP_StartupCallback(void);
s32 MP_StartWD(void);
s32 MP_StartThreads(void);
s32 MP_CreateNotifyThread(void);

static inline s32 LockWirelessDriver(void) {
    s32 lockId;

    if (NWC24SuspendScheduler() < 0) {
        return MP_RESULT_FATAL_ERROR;
    }
    if (MPi_ncdLockId >= 0) {
        return MP_RESULT_DRIVER_LOCKED;
    }
    lockId = NCDLockWirelessDriver();
    if (lockId < 0 && lockId != -2) {
        return MP_RESULT_DRIVER_LOCKED;
    }
    MPi_ncdLockId = lockId;
    return MP_RESULT_OK;
}

/* Starts the wireless play between the Wii and Nintendo DS systems. config holds the settings and the memory
 * functions of the game. When a step fails, everything is cleaned up and the error is returned. */
s32 MPStartup(const MPConfig *config) {
    s32 enabled;
    s32 result = LockWirelessDriver();

    if (result < 0) {
        return result;
    }
    enabled = OSDisableInterrupts();
    /* already started; this error code is used for that too */
    if (MP_UsedFlag == 1) {
        OSRestoreInterrupts(enabled);
        MPiUnlockWirelessDriver();
        return MP_RESULT_NOT_INITIALIZED;
    }
    MP_UsedFlag = 0;
    /* register the version text of the library, once */
    if (lbl_803B2858 == 0) {
        lbl_803B2858 = 1;
        OSRegisterVersion(lbl_803B1DD0);
    }
    /* prepare all parts with interrupts off; the poll threads are needed only by the parent, the one that others join */
    if ((result = MP_InitWork(config)) >= 0 && (result = MP_InitMembers()) >= 0 && (result = MP_InitSendQueues()) >= 0 &&
        (MP_Work->config.mode != MP_MODE_PARENT || (result = MP_InitThreads()) >= 0) && (result = MP_InitNotifyThread()) >= 0 &&
        (result = MP_InitBeacon()) >= 0 && (result = MP_InitPorts()) >= 0) {
        MP_UsedFlag = 1;
    }
    OSRestoreInterrupts(enabled);
    if (result < 0) {
        MPCleanup();
        return result;
    }
    /* then start the driver and the threads; fn_801F2578 does nothing and returns 0 */
    if ((result = fn_801F2578()) >= 0 && (result = MP_StartupCallback()) >= 0 && (result = MP_StartWD()) >= 0 &&
        (MP_Work->config.mode != MP_MODE_PARENT || (result = MP_StartThreads()) >= 0)) {
        result = MP_CreateNotifyThread();
    }
    if (result < 0) {
        MPCleanup();
        return result;
    }
    return MP_RESULT_OK;
}
