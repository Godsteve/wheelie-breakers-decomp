/* lib/sdk/rvl_os_osstatetm_2__801302A8.c: __OSHotReset. Belongs to lib/sdk/rvl_os_osstatetm_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801302A8 size 0x70 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto,level=8 -fp_contract off -Cpp_exceptions off */
/* source: libs/petari/src/RVL_SDK/os/OSStateTM.c (branch VERSION == RMGK01) */
volatile u16 __VIRegs[0x3B] : 0xCC002000; /* video hardware */

extern s32 StmReady;
extern s32 StmImDesc;
extern u32 StmImInBuf[8] __attribute__((aligned(32)));
extern u32 StmImOutBuf[8] __attribute__((aligned(32)));

void OSPanic(const char *file, int line, const char *format, ...);
s32 OSDisableInterrupts(void);
void ICFlashInvalidate(void);
s32 IOS_Ioctl(s32 fd, s32 command, void *in, s32 inSize, void *out, s32 outSize);

static void LockUp(void) {
    s32 en = OSDisableInterrupts();

    ICFlashInvalidate();

    while (1) {
    }
}

/* Asks the firmware to reset the console. Does not return. */
void __OSHotReset(void) {
    int result;
    /* switch the picture off */
    __VIRegs[1] = 0;

    if (!StmReady) {
        OSPanic("OSStateTM.c", 380, "Error: The firmware doesn't support reboot feature.\n");
    }

    /* 0x2001 is the command for a reset */
    result = IOS_Ioctl(StmImDesc, 0x2001, StmImInBuf, sizeof(StmImInBuf), StmImOutBuf, sizeof(StmImOutBuf));
    LockUp();
}
