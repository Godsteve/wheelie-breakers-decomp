/* lib/libs/nw4r_snd_snd_wavesound_3.c  0x80215F9C-0x80215FA4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK nw4r_snd_WsdPlayer_dtor(s32);
void nw4r_snd_WsdPlayer_dtor_thunk_DC(s32 arg0);

/* 80215F9C size 0x8 likely: adjusts this by -0xDC and jumps to 80214888 */
void nw4r_snd_WsdPlayer_dtor_thunk_DC(s32 arg0) {
    nw4r_snd_WsdPlayer_dtor(arg0 - 0xDC);
}
