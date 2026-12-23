/* lib/sdk/rvl_wpad_wpadmem__8017FD58.c: __wpadMemEndCallback. Belongs to lib/sdk/rvl_wpad_wpadmem.c, kept apart because its declarations differ from its neighbours'. */
/* 8017FD58 size 0x34 guess: clears the busy flag and calls the user */
#include "wb/sdk.h"

#define WB_R4H_WPAD
#include "wb/lib_r4h.h"

extern WPADMemBlock __wpadMemState[4];

/* Ends a memory transfer of a controller: frees the transfer place of the channel and then calls the function
 * of the user. The place is freed first, so that this function can start the next transfer. */
void __wpadMemEndCallback(s32 chan, s32 result) {
    WPADCallback callback;

    __wpadMemState[chan].busy = 0;
    callback = __wpadMemState[chan].callback;
    __wpadMemState[chan].callback = NULL;
    if (callback) {
        callback(chan, result);
    }
}
