/* lib/sdk/rvl_wpad_wpadmem__8018067C.c: __wpadWriteMem. Belongs to lib/sdk/rvl_wpad_wpadmem.c, kept apart because its declarations differ from its neighbours'. */
/* 8018067C size 0xCC likely: connection check and WPADiSendWriteData */
#include "wb/sdk.h"

#pragma use_lmw_stmw off
#define WB_R4H_WPAD
#include "wb/lib_r4h.h"

extern WPADChannelWork *_wpdcb[4];
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
s32 WPADiSendWriteData(void *queue, const void *data, u16 len, u32 addr, WPADCallback callback);

/* Sends a command that writes len bytes into the memory of a controller. Returns 0 when it was sent, -2 when
 * that is not possible now, or the error of a missing controller. On an error callback is called at once. */
s32 __wpadWriteMem(s32 chan, const void *data, u16 len, u32 addr, WPADCallback callback) {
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
            result = WPADiSendWriteData(work->stdCmdQueue, data, len, addr, callback) ? 0 : -2;
        }
    }
    if (result != REMOTE_OK && callback) {
        callback(chan, result);
    }
    return result;
}
