/* lib/sdk/rvl_os_osstatetm.c  0x8012FF40-0x8013002C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 8012FF40 size 0xEC proven: swaps ResetCallback and registers the state event */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

typedef void (*OSResetCallback)(void);

enum { STM_IOCTL_EVENT_HOOK = 0x1000 };

extern OSResetCallback ResetCallback_803B2194;
extern s32 StmEhDesc_803B2184;
extern s32 StmEhRegistered_803B2188;
extern u32 StmEhInBuf_802A8C20[8] __attribute__((aligned(32)));
extern u32 StmEhOutBuf_802A8C40[8] __attribute__((aligned(32)));

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 IOS_IoctlAsync(s32 fd, s32 command, void *in, s32 inSize, void *out, s32 outSize, void *callback, void *callbackArg);
s32 __OSStateEventHandler_801304A0(s32 result, void *arg);
void __OSDefaultResetCallback_80130498(void);

/* asks the state manager to report the next button event */
static inline void RegisterStateEvent(void) {
    s32 enabled = OSDisableInterrupts();

    if (IOS_IoctlAsync(StmEhDesc_803B2184, STM_IOCTL_EVENT_HOOK, StmEhInBuf_802A8C20, sizeof(StmEhInBuf_802A8C20), StmEhOutBuf_802A8C40,
                       sizeof(StmEhOutBuf_802A8C40), __OSStateEventHandler_801304A0, NULL) == 0) {
        StmEhRegistered_803B2188 = 1;
    } else {
        StmEhRegistered_803B2188 = 0;
    }
    OSRestoreInterrupts(enabled);
}

/* callback for the reset button; NULL = the default, which does nothing. Returns the last one. */
OSResetCallback OSSetResetCallback(OSResetCallback callback) {
    s32 enabled = OSDisableInterrupts();
    OSResetCallback previous = ResetCallback_803B2194;

    if (callback != NULL) {
        ResetCallback_803B2194 = callback;
    } else {
        ResetCallback_803B2194 = __OSDefaultResetCallback_80130498;
    }
    if (!StmEhRegistered_803B2188) {
        RegisterStateEvent();
    }
    OSRestoreInterrupts(enabled);

    if (previous == __OSDefaultResetCallback_80130498) {
        return NULL;
    }
    return previous;
}
#pragma pop
