/* lib/sdk/rvl_wpad_wpadmem__80180074.c: __wpadWriteCheck2. Belongs to lib/sdk/rvl_wpad_wpadmem.c, kept apart because its declarations differ from its neighbours'. */
/* 80180074 size 0x38 likely: result of the second copy at +0x3C */
#include "wb/sdk.h"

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
