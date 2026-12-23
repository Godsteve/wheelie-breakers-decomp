/* lib/sdk/rvl_os_osreset.c  0x8012D0DC-0x8012D338. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 8012D0DC size 0x6C likely: cover state plus RTC flags */
enum { DVD_COVER_CLOSED = 2 };
/* what was in the drive before the restart */
enum { OS_DISC_STATE_SAME = 1, OS_DISC_STATE_UNKNOWN = 2, OS_DISC_STATE_OPEN = 3 };

u32 __DVDGetCoverStatus(void);
s32 __OSGetRTCFlags(u32 *flags);

/* Tells whether the disc is still the one from before: OPEN when the cover is open, SAME when it was the same
 * before and no flag in the clock chip is set, else UNKNOWN. */
s32 __OSGetDiscState(u32 lastState) {
    u32 flags;

    if (__DVDGetCoverStatus() != DVD_COVER_CLOSED) {
        return OS_DISC_STATE_OPEN;
    }
    if (lastState == OS_DISC_STATE_SAME && __OSGetRTCFlags(&flags) && flags == 0) {
        return OS_DISC_STATE_SAME;
    }
    return OS_DISC_STATE_UNKNOWN;
}

/* 8012D148 size 0x11C likely: prepares reset, writes state flags and calls __OSShutdownToSBY or __OSLaunchMenu */
#pragma push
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

typedef struct SCIdleModeInfo {
    /* 0x00 */ u8 mode;                        /* 1 = keep the network part running (WiiConnect24) */
    /* 0x01 */ u8 led;
} SCIdleModeInfo;

typedef struct OSIOSRev {
    /* 0x00 */ u8 reserved;
    /* 0x01 */ u8 major;
    /* 0x02 */ u8 minor;
    /* 0x03 */ u8 micro;
    /* 0x04 */ u8 month;
    /* 0x05 */ u8 date;
    /* 0x06 */ u16 year;
} OSIOSRev;

extern volatile s32 __OSIsReturnToIdle;

void *memset(void *dest, int value, u32 size);
void SCInit(void);
u32 SCCheckStatus(void);
s32 SCSetIdleMode(SCIdleModeInfo *info);       /* reads the setting: really SCGetIdleMode */
void __OSGetIOSRev(OSIOSRev *revision);
void __OSShutdownToSBY(void);

/* Switches the console off. It goes to idle mode when the settings of the console ask for that, else to
 * standby. */
void OSShutdownSystem(void) {
    SCIdleModeInfo idleMode;
    OSIOSRev revision;
    OSStateFlags state;

    memset(&idleMode, 0, sizeof(idleMode));
    SCInit();
    /* wait until the console settings are loaded */
    while (SCCheckStatus() == 1) {
    }
    SCSetIdleMode(&idleMode);

    /* finish the play time record and stop listening to the buttons */
    __OSStopPlayRecord();
    __OSUnRegisterStateEvent();
    __DVDPrepareReset();
    /* store how the console was switched off for the next start */
    __OSReadStateFlags(&state);
    state.lastDiscState = GetDiscState(state.lastDiscState);
    /* the first of the two tests only fills in the stored state */
    if (idleMode.mode == 1) {
        state.lastShutdown = OS_SHUTDOWN_IDLE;
    } else {
        state.lastShutdown = OS_SHUTDOWN_STANDBY;
    }
    __OSClearRTCFlags();
    __OSWriteStateFlags(&state);
    __OSGetIOSRev(&revision);

    if (idleMode.mode == 1) {
        /* idle mode is entered through the system menu */
        __OSIsReturnToIdle = 1;
        OSDisableScheduler();
        __OSShutdownDevices(5);
        OSEnableScheduler();
        __OSLaunchMenu();
    } else {
        OSDisableScheduler();
        __OSShutdownDevices(2);
        __OSShutdownToSBY();
    }
}
#pragma pop

/* 8012D264 size 0xD4 likely: resets by app type with __OSReboot, __OSRelaunchTitle or __OSHotReset */
#pragma push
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
#pragma pop
