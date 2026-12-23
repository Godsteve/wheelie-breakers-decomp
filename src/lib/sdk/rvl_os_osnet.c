/* lib/sdk/rvl_os_osnet.c  0x80130FAC-0x80131064. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 80130FAC size 0xB8 proven: decomp-toolkit library signature match */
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
    const char *name = path;

    if (fd == NULL) {
        return NWC24_ERR_INVALID_VALUE;
    }
    *fd = IOS_Open(name, flags);
    if (*fd < 0) {
        if (*fd == IPC_RESULT_CONNMAX) {
            return NWC24_ERR_BUSY;
        }
        return NWC24_ERR_IPC;
    }
    return NWC24_OK;
}

typedef struct OSShutdownFunctionInfo {
    /* 0x00 */ s32 (*func)(s32 final, u32 event);
    /* 0x04 */ u32 priority;
    /* 0x08 */ struct OSShutdownFunctionInfo *next;
    /* 0x0C */ struct OSShutdownFunctionInfo *prev;
} OSShutdownFunctionInfo;

extern OSShutdownFunctionInfo lbl_802A8F00;   /* ShutdownFuncInfo */
extern s32 lbl_803B1920;                      /* device handle, negative = closed */
extern const char lbl_8028D6D0[];             /* path of the request device */
extern s32 nwc24ShtRetryRest;

s32 NWC24Shutdown_(s32 final, u32 event);
void OSRegisterShutdownFunction(OSShutdownFunctionInfo *info);

/* Prepares WiiConnect24 for switching off the console: registers a function that is called then, and opens the
 * device it will need. Returns 1 on success, else the error. */
s32 NWC24iPrepareShutdown(void) {
    s32 result = NWC24_OK;

    lbl_802A8F00.func = NWC24Shutdown_;
    lbl_802A8F00.priority = 110;
    OSRegisterShutdownFunction(&lbl_802A8F00);

    if (lbl_803B1920 < 0) {
        result = OpenDevice(&lbl_803B1920, lbl_8028D6D0, 1);
    }
    /* number of tries for the shutdown request */
    nwc24ShtRetryRest = 5;
    if (result == NWC24_OK) {
        result = 1;
    }
    return result;
}
#pragma pop
