/* lib/libs/nw4r_snd_snd_wavesound_part2.c  0x80214A04-0x80214A54. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
void nw4r_snd_WaveSound_SetChannelPriority(s32 arg0);
void nw4r_snd_WaveSound_SetReleasePriorityFix(s32 arg0);
s32 nw4r_snd_WaveSound_dtor(s32 arg0, s32 arg1);
M2C_UNK nw4r_snd_WsdPlayer_SetChannelPriority(s32);
M2C_UNK nw4r_snd_WsdPlayer_SetReleasePriorityFix(s32);

/* 80214A04 size 0x40 likely: vtable 802A34E0, WsdPlayer at +0x100 */
s32 nw4r_snd_WaveSound_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 80214A44 size 0x8 likely: vtable 802A34E0, WsdPlayer at +0x100 */
void nw4r_snd_WaveSound_SetChannelPriority(s32 arg0) {
    nw4r_snd_WsdPlayer_SetChannelPriority(arg0 + 0x100);
}

/* 80214A4C size 0x8 likely: vtable 802A34E0, WsdPlayer at +0x100 */
void nw4r_snd_WaveSound_SetReleasePriorityFix(s32 arg0) {
    nw4r_snd_WsdPlayer_SetReleasePriorityFix(arg0 + 0x100);
}
