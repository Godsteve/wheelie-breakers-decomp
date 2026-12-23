/* lib/sdk/rvl_wpad_wpadmem__801800AC.c: WPADWriteGameData. Belongs to lib/sdk/rvl_wpad_wpadmem.c, kept apart because its declarations differ from its neighbours'. */
/* 801800AC size 0x3B0 likely: header with time and title, then data */
#include "wb/sdk.h"

#pragma use_lmw_stmw off
#define WB_R4H_WPAD
#include "wb/lib_r4h.h"

extern WPADChannelWork *_wpdcb[4];
extern WPADMemBlock __wpadMemState[4];
extern const char *_gamecode;
extern u8 _gametype;
extern u16 __wpadGameTitle[17];
s64 OSGetTime(void);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void *memcpy(void *dst, const void *src, unsigned long size);
s32 __CanPushCmdQueue(void *queue, s8 count);
void __wpadWriteCheck1(s32 chan, s32 result);
void __wpadWriteCheck2(s32 chan, s32 result);
void __wpadMemWriteHeaderCallback(s32 chan, s32 result);
s32 __wpadWriteMem(s32 chan, const void *data, u16 len, u32 addr, WPADCallback callback);

/* Writes data of the game into the memory of a controller. First a block of game information (game code, title,
 * time, checksum) is written twice, then the data. Returns 0 when it was started, else a negative error;
 * callback gets the result, too. */
s32 WPADWriteGameData(s32 chan, const void *data, u16 len, u16 addr, WPADCallback callback) {
    s32 enabled;
    WPADChannelWork *work = _wpdcb[chan];
    s32 handshakeFinished;
    s32 result;
    WPADGameInfo *info;
    u8 *bytes;
    u8 i;

    enabled = OSDisableInterrupts();
    result = work->status;
    handshakeFinished = work->handshakeFinished;
    if (result == REMOTE_NOT_CONNECTED) {
        goto end;
    }
    /* the controller is still being set up */
    if (!handshakeFinished) {
        result = -2;
        goto end;
    }
    if (!__wpadMemState[chan].busy) {
        /* room for nine commands is needed */
        if (!__CanPushCmdQueue(work->stdCmdQueue, 9)) {
            result = -2;
            goto end;
        }
        __wpadMemState[chan].busy = 1;
        __wpadMemState[chan].callback = callback;
        __wpadMemState[chan].len = len;
        /* the first 0x9A bytes are used by the system and the game information */
        __wpadMemState[chan].addr = addr + 0x9A;
        __wpadMemState[chan].data = data;
        info = &work->gameInfo;
        memcpy(info->gameCode, _gamecode, sizeof(info->gameCode));
        memcpy(info->gameTitle, __wpadGameTitle, sizeof(info->gameTitle));
        info->timestamp = OSGetTime();
        info->gameType = _gametype;
        info->checksum = 0;
        bytes = (u8 *)info;
        /* sum of the first 0x2F bytes plus 0x55 */
        for (i = 0; i < 0x2F; i++) {
            info->checksum += bytes[i];
        }
        info->checksum += 0x55;
        work->gameInfoResult[0] = 0;
        work->gameInfoResult[1] = 0;
        /* first copy at 0x2A; at most 16 bytes fit in one command */
        __wpadWriteMem(chan, (u8 *)info, 0x10, 0x2A, __wpadWriteCheck1);
        __wpadWriteMem(chan, (u8 *)info + 0x10, 0x10, 0x3A, __wpadWriteCheck1);
        __wpadWriteMem(chan, (u8 *)info + 0x20, 0x10, 0x4A, __wpadWriteCheck1);
        __wpadWriteMem(chan, (u8 *)info + 0x30, 8, 0x5A, __wpadWriteCheck1);
        /* second copy at 0x62; the last callback starts the data */
        __wpadWriteMem(chan, (u8 *)info, 0x10, 0x62, __wpadWriteCheck2);
        __wpadWriteMem(chan, (u8 *)info + 0x10, 0x10, 0x72, __wpadWriteCheck2);
        __wpadWriteMem(chan, (u8 *)info + 0x20, 0x10, 0x82, __wpadWriteCheck2);
        __wpadWriteMem(chan, (u8 *)info + 0x30, 8, 0x92, __wpadMemWriteHeaderCallback);
        OSRestoreInterrupts(enabled);
        return REMOTE_OK;
    } else {
        result = -2;
    }
end:
    OSRestoreInterrupts(enabled);
    if (callback) {
        callback(chan, result);
    }
    return result;
}
