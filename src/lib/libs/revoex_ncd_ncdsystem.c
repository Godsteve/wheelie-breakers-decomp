/* lib/libs/revoex_ncd_ncdsystem.c  0x801F569C-0x801F57A0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F569C size 0x104 likely: opens /dev/net/ncd/manage, call structure */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern const char lbl_802A2DA8[];   /* name of the device */

void OSUnlockMutex(OSMutex *mutex);
s32 IOS_Open(const char *path, u32 flags);
s32 IOS_Ioctlv(s32 fd, s32 command, u32 inCount, u32 outCount, IOSVector *vectors);
OSThread *OSGetCurrentThread(void);
s32 IOS_Close(s32 fd);
void NCDi_Init(void);

/* one block from 0x803779A0 on */
static OSMutex ncdMutex __attribute__((aligned(32))) = {0};
static NCDResult ncdResult __attribute__((aligned(32))) = {0};
static IOSVector ncdVectors[4] __attribute__((aligned(32))) = {0};

static inline void UnlockWork(void) {
    OSUnlockMutex(&ncdMutex);
}

static inline s32 GetLockId(void) {
    s32 lockId = ncdResult.value;

    if (lockId > 0) {
        return lockId;
    }
    return NCD_RESULT_FATAL_ERROR;
}

/* Locks the wireless driver for this program through the network configuration device. Returns a positive lock
 * number that is needed for unlocking, or a negative error. */
s32 NCDLockWirelessDriver(void) {
    s32 result;
    s32 fd;

    if (OSGetCurrentThread() == NULL) {
        return NCD_RESULT_NOT_A_THREAD;
    }
    /* prepares the buffers and takes the lock that is released at the end */
    NCDi_Init();
    fd = IOS_Open(lbl_802A2DA8, 0);
    if (fd < 0) {
        /* -6: the device does not exist */
        if (fd == -6) {
            result = NCD_RESULT_NOT_FOUND;
        } else {
            result = NCD_RESULT_FAILURE;
        }
    } else {
        /* one output buffer: result and lock number */
        ncdVectors[0].base = &ncdResult;
        ncdVectors[0].length = sizeof(ncdResult);
        if (IOS_Ioctlv(fd, NCD_IOCTLV_LOCK_WIRELESS_DRIVER, 0, 1, ncdVectors) < 0) {
            result = NCD_RESULT_FAILURE;
        } else {
            result = ncdResult.result;
            if (result == 0) {
                /* the call worked, so read the lock number */
                result = GetLockId();
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_RESULT_FATAL_ERROR;
        }
    }
    UnlockWork();
    return result;
}
#pragma pop
