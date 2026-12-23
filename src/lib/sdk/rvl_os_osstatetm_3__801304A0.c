/* lib/sdk/rvl_os_osstatetm_3__801304A0.c: __OSStateEventHandler. Belongs to lib/sdk/rvl_os_osstatetm_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801304A0 size 0x154 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto,level=8 -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSStateTM.c (branch VERSION == RMGK01) */
enum { STM_IOCTL_EVENT_HOOK = 0x1000 };

typedef void (*OSResetCallback)(void);

volatile u32 __PIRegs[0xC] : 0xCC003000; /* processor interface */

extern s32 StmEhDesc;
extern s32 StmEhRegistered;
extern s32 ResetDown;
extern OSResetCallback ResetCallback;
extern OSResetCallback PowerCallback;
extern u32 StmEhInBuf[8] __attribute__((aligned(32)));
extern u32 StmEhOutBuf[8] __attribute__((aligned(32)));

void OSPanic(const char *file, int line, const char *format, ...);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void VIResetDimmingCount(void);
s32 IOS_IoctlAsync(s32 fd, s32 command, void *in, s32 inSize, void *out, s32 outSize, void *callback, void *callbackArg);
void __OSDefaultResetCallback(void);
void __OSDefaultPowerCallback(void);
s32 __OSStateEventHandler(s32 ret, void *unused);

static s32 __OSGetResetButtonStateRaw(void) {
    u32 reg = __PIRegs[0];
    if (!(reg & 0x10000)) {
        return 1;
    } else {
        return 0;
    }
}

static void __OSRegisterStateEvent(void) {
    int err, enabled;
    enabled = OSDisableInterrupts();

    err = IOS_IoctlAsync(StmEhDesc, STM_IOCTL_EVENT_HOOK, StmEhInBuf, 0x20, StmEhOutBuf, 0x20, __OSStateEventHandler, (void*)0);

    if (err == 0) {
        StmEhRegistered = 1;
    } else {
        StmEhRegistered = 0;
    }

    OSRestoreInterrupts(enabled);
}

/* Called by the firmware when the Reset or the Power button was pressed. Runs the function the game has set for
 * that button; it is used only once and then replaced by the default one. */
s32 __OSStateEventHandler(s32 ret, void* unused) {
    int en;
    OSResetCallback cb;

    if (ret != 0) {
        OSPanic("OSStateTM.c", 788, "Error on STM state event handler\n");
    }

    StmEhRegistered = 0;

    /* Reset button */
    if (StmEhOutBuf[0] == 0x20000) {

        if (__OSGetResetButtonStateRaw()) {
            en = OSDisableInterrupts();
            ResetDown = 1;
            cb = ResetCallback;
            ResetCallback = __OSDefaultResetCallback;
            cb();
            OSRestoreInterrupts(en);
            VIResetDimmingCount();
        }

        /* ask for the next event */
        __OSRegisterStateEvent();
    }

    /* Power button */
    if (StmEhOutBuf[0] == 0x800) {
        en = OSDisableInterrupts();
        cb = PowerCallback;
        PowerCallback = __OSDefaultPowerCallback;
        cb();
        OSRestoreInterrupts(en);
    }

    return 0;
}
