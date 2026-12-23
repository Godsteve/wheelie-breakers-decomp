/* lib/libs/nw4r_snd_snd_wavesound.c  0x80214888-0x802148C8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 nw4r_snd_WsdPlayer_dtor(s32 arg0, s32 arg1);

/* 80214888 size 0x40 likely: vtable 802A34E0, WsdPlayer at +0x100 */
s32 nw4r_snd_WsdPlayer_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
