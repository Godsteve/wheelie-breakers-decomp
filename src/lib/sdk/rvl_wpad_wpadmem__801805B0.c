/* lib/sdk/rvl_wpad_wpadmem__801805B0.c: __wpadReadMem. Belongs to lib/sdk/rvl_wpad_wpadmem.c, kept apart because its declarations differ from its neighbours'. */
/* 801805B0 size 0xCC likely: connection check and WPADiSendReadData */
#include "wb/sdk.h"

#pragma use_lmw_stmw off
#define WB_R4H_WPAD
#include "wb/lib_r4h.h"

extern WPADChannelWork *_wpdcb[4];
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 WPADiSendReadData(void *queue, void *data, u16 len, u32 addr, WPADCallback callback);

/* Sends a command that reads len bytes from the memory of a controller. Returns 0 when it was sent, -2 when
 * that is not possible now, or the error of a missing controller. On an error callback is called at once. */
s32 __wpadReadMem(s32 chan, void *data, u16 len, u32 addr, WPADCallback callback) {
    WPADChannelWork *work = _wpdcb[chan];
    s32 handshakeFinished;
    s32 enabled;
    s32 result;

    enabled = OSDisableInterrupts();
    result = work->status;
    handshakeFinished = work->handshakeFinished;
    OSRestoreInterrupts(enabled);
    if (result != REMOTE_NOT_CONNECTED) {
        /* the controller is still being set up */
        if (!handshakeFinished) {
            result = -2;
        } else {
            result = WPADiSendReadData(work->stdCmdQueue, data, len, addr, callback) ? 0 : -2;
        }
    }
    if (result != REMOTE_OK && callback) {
        callback(chan, result);
    }
    return result;
}
