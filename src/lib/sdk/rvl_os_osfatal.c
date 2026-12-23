/* lib/sdk/rvl_os_osfatal.c  0x8012A32C-0x8012A544. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 8012A32C size 0x218 proven: decomp-toolkit library signature match */
#pragma fp_contract off
#pragma use_lmw_stmw off

typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

/* what the error screen shows */
typedef struct OSFatalParam {
    /* 0x00 */ GXColor foreground;
    /* 0x04 */ GXColor background;
    /* 0x08 */ const char *message;
} OSFatalParam;

#define OS_BUS_CLOCK (*(u32 *)0x800000F8)
#define OS_MILLISECONDS_TO_TICKS(ms) ((ms) * ((OS_BUS_CLOCK / 4) / 1000))
#define OS_BOOT_INFO_FST (*(void **)0x80000038)
#define OS_BOOT_ARENA_HI (*(void **)0x80003110)
#define EXI_CHANNEL0_CONTROL (*(volatile u32 *)0xCD00680C)

extern OSContext lbl_802A7EE0;   /* FatalContext */
extern OSFatalParam FatalParam;

s32 OSDisableInterrupts(void);
s32 OSEnableInterrupts(void);
s32 OSDisableScheduler(void);
void OSClearContext(OSContext *context);
void OSSetCurrentContext(OSContext *context);
void __OSStopAudioSystem(void);
void VIInit(void);
u32 __OSUnmaskInterrupts(u32 mask);
void VISetBlack(s32 black);
void VIFlush(void);
void *VISetPreRetraceCallback(void *callback);
void *VISetPostRetraceCallback(void *callback);
u32 VIGetRetraceCount(void);
s64 OSGetTime(void);
s32 __OSCallShutdownFunctions(s32 final, u32 event);
void *EXISetExiCallback(s32 channel, void *callback);
s32 EXILock(s32 channel, u32 device, void *unlockedCallback);
s32 EXISync(s32 channel);
s32 EXIDeselect(s32 channel);
s32 EXIUnlock(s32 channel);
void OSDefaultExceptionHandler(u8 exception, OSContext *context);
void *__OSSetExceptionHandler(u8 exception, void *handler);
void GXAbortFrame(void);
void OSSetArenaLo(void *address);
void OSSetArenaHi(void *address);
void *OSGetArenaHi(void);
void OSSwitchFiber(u32 function, u32 stack);
void Halt(void);

/* stops everything and shows a message; does not return */
void OSFatal(GXColor foreground, GXColor background, const char *message) {
    u32 retraceCount;
    s64 startTime;

    OSDisableInterrupts();
    OSDisableScheduler();
    OSClearContext(&lbl_802A7EE0);
    OSSetCurrentContext(&lbl_802A7EE0);
    __OSStopAudioSystem();
    VIInit();
    __OSUnmaskInterrupts(0x80);
    VISetBlack(1);
    VIFlush();
    VISetPreRetraceCallback(NULL);
    VISetPostRetraceCallback(NULL);
    OSEnableInterrupts();

    retraceCount = VIGetRetraceCount();
    while ((s32)VIGetRetraceCount() - (s32)retraceCount < 1) {
    }

    startTime = OSGetTime();
    while (!__OSCallShutdownFunctions(0, 0) && OSGetTime() - startTime < OS_MILLISECONDS_TO_TICKS(1000)) {
    }
    OSDisableInterrupts();
    __OSCallShutdownFunctions(1, 0);

    EXISetExiCallback(0, NULL);
    EXISetExiCallback(2, NULL);
    while (!EXILock(0, 1, NULL)) {
        EXISync(0);
        EXIDeselect(0);
        EXIUnlock(0);
    }
    EXIUnlock(0);
    while ((EXI_CHANNEL0_CONTROL & 1) == 1) {
    }

    __OSSetExceptionHandler(8, OSDefaultExceptionHandler);
    GXAbortFrame();
    OSSetArenaLo((void *)0x81400000);
    if (OS_BOOT_INFO_FST == NULL) {
        OSSetArenaHi(OS_BOOT_ARENA_HI);
    } else {
        OSSetArenaHi(OS_BOOT_INFO_FST);
    }

    FatalParam.foreground = foreground;
    FatalParam.background = background;
    FatalParam.message = message;
    OSSwitchFiber((u32)Halt, (u32)OSGetArenaHi());
}
