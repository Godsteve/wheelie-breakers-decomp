/* lib/sdk/rvl_os_osnet_2__8013141C.c: NWC24iSetRtcCounter_. Belongs to lib/sdk/rvl_os_osnet_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8013141C size 0x124 likely: /dev/net/kd/time ioctl 0x17 */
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

enum { NWC24_IOCTL_SET_RTC_COUNTER = 0x17 };

extern const char lbl_8028D760[];   /* path of the time device */
extern u32 nwc24TimeCommonBuffer[8] __attribute__((aligned(32)));
extern s32 nwc24TimeCommonResult[8] __attribute__((aligned(32)));

/* Sets the clock counter that WiiConnect24 uses for its time. Returns the answer of the device, or a negative
 * error. */
s32 NWC24iSetRtcCounter_(u32 counter, u32 flags) {
    s32 result = CheckCallingStatus();
    s32 closeResult;
    s32 fd;

    if (result < 0) {
        return result;
    }
    result = OpenDevice(&fd, lbl_8028D760, 0);
    if (result >= 0) {
        /* the two values go to the device in one buffer */
        nwc24TimeCommonBuffer[0] = counter;
        nwc24TimeCommonBuffer[1] = flags;
        result = IoctlDevice(fd, NWC24_IOCTL_SET_RTC_COUNTER, nwc24TimeCommonBuffer, sizeof(nwc24TimeCommonBuffer), nwc24TimeCommonResult,
                             sizeof(nwc24TimeCommonResult));
        if (result >= 0) {
            result = nwc24TimeCommonResult[0];
        }
        closeResult = CloseDevice(fd);
        if (result >= 0) {
            result = closeResult;
        }
    }
    return result;
}
