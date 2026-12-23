/* lib/sdk/rvl_os_osnet_2.c  0x801310F8-0x801311F8. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 801310F8 size 0x100 proven: decomp-toolkit library signature match */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

/* errors of the WiiConnect24 library */
enum { NWC24_OK = 0, NWC24_ERR_FATAL = -1, NWC24_ERR_INVALID_VALUE = -3, NWC24_ERR_BUSY = -29, NWC24_ERR_IPC = -42 };
enum { IPC_RESULT_CONNMAX = -6 };

s32 IOS_Open(const char *path, u32 flags);
s32 IOS_Close(s32 fd);
s32 IOS_Ioctl(s32 fd, s32 command, void *in, s32 inSize, void *out, s32 outSize);
s32 IOS_IoctlAsync(s32 fd, s32 command, void *in, s32 inSize, void *out, s32 outSize, void *callback, void *callbackArg);
OSThread *OSGetCurrentThread(void);

static inline s32 OpenDevice(s32 *fd, const char *path, u32 flags) {
    *fd = IOS_Open(path, flags);
    if (*fd < 0) {
        if (*fd == IPC_RESULT_CONNMAX) {
            return NWC24_ERR_BUSY;
        }
        return NWC24_ERR_IPC;
    }
    return NWC24_OK;
}

/* the library may only be used from a thread */
static inline s32 CheckCallingStatus(void) {
    if (OSGetCurrentThread() == NULL) {
        return NWC24_ERR_FATAL;
    }
    return NWC24_OK;
}

static inline s32 CloseDevice(s32 fd) {
    if (IOS_Close(fd) < 0) {
        return NWC24_ERR_IPC;
    }
    return NWC24_OK;
}

static inline s32 IoctlDevice(s32 fd, s32 command, void *in, s32 inSize, void *out, s32 outSize) {
    if (IOS_Ioctl(fd, command, in, inSize, out, outSize) < 0) {
        return NWC24_ERR_IPC;
    }
    return NWC24_OK;
}

enum { NWC24_IOCTL_SUSPEND_SCHEDULER = 1 };

extern const char lbl_8028D6D0[];   /* path of the request device */
extern s32 lbl_802A8F20[8] __attribute__((aligned(32)));         /* answer */

/* Asks the WiiConnect24 scheduler to stop its work for now. Returns the answer of the device, or a negative
 * error. */
s32 NWC24SuspendScheduler(void) {
    /* is the library in a state where this is allowed? */
    s32 result = CheckCallingStatus();
    s32 closeResult;
    s32 fd;

    if (result < 0) {
        return result;
    }
    result = OpenDevice(&fd, lbl_8028D6D0, 0);
    if (result >= 0) {
        result = IoctlDevice(fd, NWC24_IOCTL_SUSPEND_SCHEDULER, NULL, 0, lbl_802A8F20, sizeof(lbl_802A8F20));
        if (result >= 0) {
            result = lbl_802A8F20[0];
        }
        /* an error while closing replaces the result */
        closeResult = CloseDevice(fd);
        if (closeResult < 0) {
            result = closeResult;
        }
    }
    return result;
}
#pragma pop
