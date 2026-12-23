/* lib/sdk/rvl_os_osnet_2__801312F8.c: NWC24iRequestShutdown. Belongs to lib/sdk/rvl_os_osnet_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801312F8 size 0x6C likely: async ioctl 0x28 on the kd request fd */
#include "wb/sdk.h"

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

enum { NWC24_IOCTL_REQUEST_SHUTDOWN = 0x28 };

extern s32 lbl_803B1920;                      /* device handle */
extern u32 lbl_802A8F60[8] __attribute__((aligned(32)));                   /* request: the event */
extern s32 lbl_802A8F80[8] __attribute__((aligned(32)));                   /* answer */
extern s32 NWC24ShutdownBusy;

s32 NWC24iRequestShutdownCallback(s32 result, void *arg);

/* Tells the WiiConnect24 device that the console is being switched off, without waiting for the answer. event
 * is passed on to the device; NWC24iRequestShutdownCallback receives the answer and resultOut. */
s32 NWC24iRequestShutdown(u32 event, s32 *resultOut) {
    s32 result;

    lbl_802A8F60[0] = event;
    result = IOS_IoctlAsync(lbl_803B1920, NWC24_IOCTL_REQUEST_SHUTDOWN, lbl_802A8F60, sizeof(lbl_802A8F60), lbl_802A8F80,
                            sizeof(lbl_802A8F80), NWC24iRequestShutdownCallback, resultOut);
    if (result < 0) {
        return NWC24_ERR_IPC;
    }
    NWC24ShutdownBusy = 1;
    return NWC24_OK;
}
