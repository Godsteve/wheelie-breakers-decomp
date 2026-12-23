/* lib/libs/revoex_ncd_ncdsystem__801F57A0.c: NCDUnlockWirelessDriver. Belongs to lib/libs/revoex_ncd_ncdsystem.c, kept apart because its declarations differ from its neighbours'. */
/* 801F57A0 size 0x108 likely: opens /dev/net/ncd/manage, call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern u32 *ncdCommonBuffer;
extern const char lbl_802A2DA8[];   /* name of the device */

void OSUnlockMutex(OSMutex *mutex);
s32 NCDUnlockWirelessDriver(s32 lockId);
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

/* Releases the wireless driver with the lock number from NCDLockWirelessDriver. Returns 0 or a negative error. */
s32 NCDUnlockWirelessDriver(s32 lockId) {
    s32 result;
    s32 fd;

    /* valid lock numbers are positive */
    if (lockId <= 0) {
        return NCD_RESULT_INVALID_LOCK;
    }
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
        /* input: the lock number, output: the result */
        ncdVectors[0].base = ncdCommonBuffer;
        ncdVectors[0].length = sizeof(s32);
        ncdVectors[1].base = &ncdResult;
        ncdVectors[1].length = sizeof(ncdResult);
        *ncdCommonBuffer = lockId;
        if (IOS_Ioctlv(fd, NCD_IOCTLV_UNLOCK_WIRELESS_DRIVER, 1, 1, ncdVectors) < 0) {
            result = NCD_RESULT_FAILURE;
        } else {
            result = ncdResult.result;
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_RESULT_FATAL_ERROR;
        }
    }
    UnlockWork();
    return result;
}
