/* lib/sdk/rvl_wpad_wpadmem__8018045C.c: WPADReadGameData. Belongs to lib/sdk/rvl_wpad_wpadmem.c, kept apart because its declarations differ from its neighbours'. */
/* 8018045C size 0x154 likely: compares the game id, then reads */
#include "wb/sdk.h"

#pragma use_lmw_stmw off
#define WB_R4H_WPAD
#include "wb/lib_r4h.h"

extern WPADChannelWork *_wpdcb[4];
extern WPADMemBlock __wpadMemState[4];
extern const char *_gamecode;
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
int memcmp(const void *a, const void *b, unsigned long size);
void __wpadMemEndCallback(s32 chan, s32 result);
s32 __wpadReadMem(s32 chan, void *data, u16 len, u32 addr, WPADCallback callback);

/* Reads data of the game from the memory of a controller. This works only when the data belongs to this game.
 * Returns 0 when it was started, else a negative error; callback gets the result, too. */
s32 WPADReadGameData(s32 chan, void *data, u16 len, u16 addr, WPADCallback callback) {
    WPADChannelWork *work = _wpdcb[chan];
    s32 handshakeFinished;
    s32 enabled;
    s32 result;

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
        /* one of the two copies of the game information must be good */
        result = work->gameInfoResult[0] == 0 || work->gameInfoResult[1] == 0 ? 0 : -6;
        if (result != REMOTE_OK) {
            goto end;
        }
        /* -5: the data was written by another game */
        if (memcmp(_gamecode, work->gameInfo.gameCode, sizeof(work->gameInfo.gameCode)) == 0) {
            __wpadMemState[chan].busy = 1;
            __wpadMemState[chan].callback = callback;
            OSRestoreInterrupts(enabled);
            return __wpadReadMem(chan, data, len, addr + 0x9A, __wpadMemEndCallback);
        }
        result = -5;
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
