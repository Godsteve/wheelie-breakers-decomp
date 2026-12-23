/* lib/sdk/rvl_os_osreset__8012D338.c: __OSReturnToMenu. Belongs to lib/sdk/rvl_os_osreset.c, kept apart because its declarations differ from its neighbours'. */
/* 8012D338 size 0x100 proven: decomp-toolkit library signature match */
#include "wb/sdk.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

/* the 0x20 bytes that survive a restart */
typedef struct OSStateFlags {
    /* 0x00 */ u32 checkSum;
    /* 0x04 */ u8 flags;
    /* 0x05 */ u8 lastShutdown;
    /* 0x06 */ u8 lastDiscState;
    /* 0x07 */ u8 menuMode;
    /* 0x08 */ u32 unk08[6];
} OSStateFlags;
enum { OS_SHUTDOWN_STANDBY = 1, OS_SHUTDOWN_RETURN_TO_MENU = 3, OS_SHUTDOWN_IDLE = 5 };

s32 __OSReadStateFlags(OSStateFlags *state);
s32 __OSWriteStateFlags(OSStateFlags *state);
u32 __DVDGetCoverStatus(void);
s32 __OSGetRTCFlags(u32 *flags);
void __OSClearRTCFlags(void);
void __OSStopPlayRecord(void);
void __OSUnRegisterStateEvent(void);
void __DVDPrepareReset(void);
void __OSShutdownDevices(u32 event);
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);
void __OSLaunchMenu(void);

/* 1 = the disc of the last start is still in the drive, 2 = unknown, 3 = the drive is open or empty */
static inline u8 GetDiscState(u8 lastState) {
    u32 flags;

    if (__DVDGetCoverStatus() != 2) {
        return 3;
    }
    if (lastState == 1 && __OSGetRTCFlags(&flags) && flags == 0) {
        return 1;
    }
    return 2;
}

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

void __VISetRGBModeImm(void);

/* Goes back to the Wii Menu. menuMode is stored for the menu: 0 opens it normally, 1 opens the data manager. */
void __OSReturnToMenu(u8 menuMode) {
    OSStateFlags state;

    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    __DVDPrepareReset();
    __OSReadStateFlags(&state);
    /* store the reason and the state of the disc for the menu */
    state.lastDiscState = GetDiscState(state.lastDiscState);
    state.lastShutdown = OS_SHUTDOWN_RETURN_TO_MENU;
    state.menuMode = menuMode;
    __OSClearRTCFlags();
    __OSWriteStateFlags(&state);
    OSDisableScheduler();
    __OSShutdownDevices(5);
    OSEnableScheduler();
    __OSLaunchMenu();

    /* only reached when the menu did not start */
    OSDisableScheduler();
    __VISetRGBModeImm();
    HotResetForError();
}
