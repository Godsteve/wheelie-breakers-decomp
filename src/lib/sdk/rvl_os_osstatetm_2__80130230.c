/* lib/sdk/rvl_os_osstatetm_2__80130230.c: __OSShutdownToSBY. Belongs to lib/sdk/rvl_os_osstatetm_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80130230 size 0x78 proven: string: The firmware doesn't support shutdown feature */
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

/* Asks the firmware to switch the console to standby. Does not return. */
void __OSShutdownToSBY(void) {
    int result;

    /* switch the picture off */
    __VIRegs[1] = 0;

    if (!StmReady) {
        OSPanic("OSStateTM.c", 316, "Error: The firmware doesn't support shutdown feature.\n");
    }

    StmImInBuf[0] = 0;
    /* 0x2003 is the command for standby */
    result = IOS_Ioctl(StmImDesc, 0x2003, StmImInBuf, sizeof(StmImInBuf), StmImOutBuf, sizeof(StmImOutBuf));

    LockUp();
}
