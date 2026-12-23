/* lib/sdk/rvl_wpad_wpadmem__8017FEFC.c: __wpadMemWriteHeaderCallback. Belongs to lib/sdk/rvl_wpad_wpadmem.c, kept apart because its declarations differ from its neighbours'. */
/* 8017FEFC size 0x140 guess: first copy done, starts the second copy */
#include "wb/sdk.h"

void callback(s32 arg0);
#define WB_R4H_WPAD
#include "wb/lib_r4h.h"
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

extern WPADChannelWork *_wpdcb[4];
extern WPADMemBlock __wpadMemState[4];
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 __wpadWriteMem(s32 chan, const void *data, u16 len, u32 addr, WPADCallback callback);
void __wpadMemWriteNextCallback(s32 chan, s32 result);

static inline s32 SendBlock(s32 chan, u16 len) {
    s32 result;
    s32 enabled = OSDisableInterrupts();

    result = __wpadWriteMem(chan, __wpadMemState[chan].data, len, __wpadMemState[chan].addr, __wpadMemWriteNextCallback);
    OSRestoreInterrupts(enabled);
    return result;
}

/* Runs when both copies of the game information were written to the controller. When at least one of them is
 * good, the first block of the data itself is sent. */
void __wpadMemWriteHeaderCallback(s32 chan, s32 result) {
    WPADChannelWork *work = _wpdcb[chan];
    u16 len;

    /* result of the second copy */
    if (work->gameInfoResult[1] == 0) {
        work->gameInfoResult[1] = result == REMOTE_OK ? 0 : -3;
    }
    if (result == REMOTE_OK) {
        /* one good copy is enough */
        if (work->gameInfoResult[0] == 0 || work->gameInfoResult[1] == 0) {
            len = MIN(WPAD_MAX_BLOCK_LENGTH, __wpadMemState[chan].len);
            __wpadMemState[chan].len -= len;
            SendBlock(chan, len);
            return;
        }
        result = REMOTE_SEND_FAILED;
    }
    /* failed: tell the user */
    if (__wpadMemState[chan].callback) {
        __wpadMemState[chan].busy = 0;
        __wpadMemState[chan].callback(chan, result);
        __wpadMemState[chan].callback = NULL;
    }
}
