#define WB_R4H_WPAD
#include "wb/lib_r4h.h"

extern WPADChannelWork *_wpdcb[4];

/* Called after each part of copy 2 of the game information was written to the remote.
   Only the first bad answer is kept: once the result is no longer 0 it stays as it is.
   REMOTE_OK leaves 0 behind, everything else counts as a failed write (-3). */
void __wpadWriteCheck2(s32 chan, s32 result) {
    WPADChannelWork *work = _wpdcb[chan];

    if (work->gameInfoResult[1] == 0) {
        work->gameInfoResult[1] = result == REMOTE_OK ? 0 : -3;
    }
}
