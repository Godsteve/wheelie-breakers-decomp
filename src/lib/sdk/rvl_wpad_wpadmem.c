/* lib/sdk/rvl_wpad_wpadmem.c  0x8017FD8C-0x8017FEFC. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 8017FD8C size 0x170 guess: sends the next 16 bytes */
#pragma push
#define WB_R4H_WPAD
#include "wb/lib_r4h.h"
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

extern WPADMemBlock __wpadMemState[4];
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 __wpadWriteMem(s32 chan, const void *data, u16 len, u32 addr, WPADCallback callback);
void __wpadMemWriteNextCallback(s32 chan, s32 result);

static inline void EndTransfer(s32 chan, s32 result) {
    WPADCallback callback;

    __wpadMemState[chan].busy = 0;
    callback = __wpadMemState[chan].callback;
    __wpadMemState[chan].callback = NULL;
    if (callback) {
        callback(chan, result);
    }
}

static inline s32 SendBlock(s32 chan, u16 len) {
    s32 result;
    s32 enabled = OSDisableInterrupts();

    result = __wpadWriteMem(chan, __wpadMemState[chan].data, len, __wpadMemState[chan].addr, __wpadMemWriteNextCallback);
    OSRestoreInterrupts(enabled);
    return result;
}

/* Goes on with writing into the memory of a controller after a block was sent. */
void __wpadMemWriteNextCallback(s32 chan, s32 result) {
    u16 len;

    /* everything is sent */
    if (__wpadMemState[chan].len == 0) {
        EndTransfer(chan, result);
        return;
    }
    len = MIN(WPAD_MAX_BLOCK_LENGTH, __wpadMemState[chan].len);
    /* next block */
    if (result == REMOTE_OK) {
        __wpadMemState[chan].len -= len;
        __wpadMemState[chan].addr += WPAD_MAX_BLOCK_LENGTH;
        __wpadMemState[chan].data += WPAD_MAX_BLOCK_LENGTH;
        SendBlock(chan, len);
    /* the controller was busy: send again */
    } else if (result == REMOTE_BUSY) {
        SendBlock(chan, len);
    } else {
        EndTransfer(chan, result);
    }
}
#pragma pop
