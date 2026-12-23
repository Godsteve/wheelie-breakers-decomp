/* lib/sdk/rvl_wpad_wpad__80171FEC.c: WPADi_OnShutdown. Belongs to lib/sdk/rvl_wpad_wpad.c, kept apart because its declarations differ from its neighbours'. */
/* 80171FEC size 0x34C likely: shutdown function: allocators, disconnect, WUDShutdown */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto,level=3 */

typedef struct SCBtDeviceInfo {
    u8 address[6];
    u8 name[0x40];
} SCBtDeviceInfo;               /* size 0x46 */

typedef struct SCBtDeviceInfoArray {
    u8 num;
    SCBtDeviceInfo info[16];
} SCBtDeviceInfoArray;

extern u8 _shutdown;                    /* 1 = the shutdown has begun */
extern s32 _startup;
extern s32 _recCnt;
extern s32 __wpadShutdownCounter;       /* the source calls it _recFlag; -1 = nothing to do */
extern SCBtDeviceInfoArray _scArray;
extern OSAlarm _managerAlarm;
extern s32 __OSIsReturnToIdle;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void OSCancelAlarm(OSAlarm *alarm);
void *memset(void *dst, int value, u32 size);
void DEBUGPrint(const char *format, ...);
s32 WUDGetStatus(void);
s32 WUDIsBusy(void);
s32 WUDCancelSyncDevice(void);
s32 WUDStopSyncSimple(void);
void WUDRegisterAllocator(void *(*alloc)(u32 size), u8 (*free)(void *block));
void WUDSetVisibility(u8 discoverable, u8 connectable);
void WUDSetHidRecvCallback(void *callback);
void WUDShutdown(s32 saveSimpleDevices);
void *noAlloc(u32 size);
u8 noFree(void *block);

static void WPADRegisterAllocator(void *(*alloc)(u32 size), u8 (*free)(void *block)) {
    WUDRegisterAllocator(alloc, free);
}

static s32 WPADStopSimpleSync(void) {
    return WUDStopSyncSimple();
}

static void WPADiShutdown(s32 exec) {
    OSCancelAlarm(&_managerAlarm);
    WUDSetHidRecvCallback(NULL);
    WUDShutdown(exec);
}

static void __WPADShutdown(void) {
    s32 enabled = OSDisableInterrupts();
    int i;

    if (_shutdown) {
        OSRestoreInterrupts(enabled);
        return;
    }
    _shutdown = 1;
    WUDSetVisibility(0, 0);
    for (i = 10; i < 14; i++) {
        memset(&_scArray.info[i], 0, sizeof(SCBtDeviceInfo));
    }
    WPADiShutdown(0);
    OSRestoreInterrupts(enabled);
}

static void __WPADReconnect(s32 exec) {
    s32 enabled = OSDisableInterrupts();

    if (!_startup) {
        OSRestoreInterrupts(enabled);
        return;
    }
    if (_shutdown) {
        OSRestoreInterrupts(enabled);
        return;
    }
    _shutdown = 1;
    __wpadShutdownCounter = exec ? 1 : 0;
    DEBUGPrint("Wait for %d ms until start reconnect!\n", _recCnt);
    OSRestoreInterrupts(enabled);
}

/* shutdown function of the Wii Remote library: first call (final 0) until it answers 1, then once with final 1 */
s32 WPADi_OnShutdown(s32 final, u32 event) {
    s32 status;
    s32 done;

    done = 0;
    status = WUDGetStatus();
    if (final == 0) {
        if (status == 3) {
            if (WUDIsBusy()) {
                WUDCancelSyncDevice();
                done = 0;
            } else {
                switch (event) {
                case 0:
                    DEBUGPrint("Deregister allocators because of fatal error.\n");
                    WPADRegisterAllocator(noAlloc, noFree);
                case 2:
                case 3:
                    __WPADShutdown();
                    done = 0;
                    break;
                case 5:
                    if (__OSIsReturnToIdle) {
                        __WPADShutdown();
                    } else {
                        __WPADReconnect(1);
                    }
                    done = 0;
                    break;
                case 1:
                case 4:
                    __WPADReconnect(1);
                    done = 0;
                    break;
                case 6:
                    __WPADReconnect(1);
                    done = 0;
                    break;
                default:
                    break;
                }
            }
        } else if (status == 5) {
            WPADStopSimpleSync();
            done = 0;
        } else if (status == 4 || status == 1 || status == 2) {
            done = 0;
        } else if (status == 0) {
            done = 1;
        }
    } else {
        done = 1;
    }
    return done;
}
