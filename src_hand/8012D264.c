#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

extern s32 __OSInNandBoot;
extern s32 __OSInReboot;

s32 __OSInitSTM(void);
void __OSHotReset(void);
void OSPanic(const char *file, int line, const char *message, ...);

static inline void HotResetForError(void) {
    if (__OSInNandBoot || __OSInReboot) {
        __OSInitSTM();
    }
    __OSHotReset();
    OSPanic("OSReset.c", 979, "__OSHotReset(): Falied to reset system.\n");
}

enum { OS_APP_TYPE_DVD = 0x80, APP_FROM_NAND = 0x81 };

extern u32 lbl_803B2150;   /* bootThisDol */

u8 OSGetAppType(void);
void __OSStopPlayRecord(void);
void __OSUnRegisterStateEvent(void);
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);
void __OSShutdownDevices(u32 event);
void __OSRelaunchTitle(u32 resetCode);
void __OSReboot(u32 resetCode, u32 bootDol);

/* Starts the program again with resetCode, depending on where it was started from: a channel or a disc. */
void OSRestart(u32 resetCode) {
    u8 appType = OSGetAppType();

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();

    /* channel: start the same title again */
    if (appType == APP_FROM_NAND) {
        OSDisableScheduler();
        __OSShutdownDevices(4);
        OSEnableScheduler();
        __OSRelaunchTitle(resetCode);
    /* disc: load the program again */
    } else if (appType == OS_APP_TYPE_DVD) {
        OSDisableScheduler();
        __OSShutdownDevices(4);
        OSEnableScheduler();
        __OSReboot(resetCode, lbl_803B2150);
    }

    OSDisableScheduler();
    /* only reached when the program came from somewhere else or the restart failed */
    __OSShutdownDevices(1);
    HotResetForError();
}
