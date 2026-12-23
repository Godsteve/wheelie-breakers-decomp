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
