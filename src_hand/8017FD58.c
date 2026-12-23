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
