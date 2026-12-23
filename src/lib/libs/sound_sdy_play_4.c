/* lib/libs/sound_sdy_play_4.c  0x801F05B4-0x801F0628. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 Sdy_Listener_ctor(s32 arg0);
s32 Sdy_Listener_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);
void *nw4r_snd_Sound3DListener_ctor(void *arg0);

/* 801F05B4 size 0x34 likely: constructs a Sound3DListener at +0x4C */
s32 Sdy_Listener_ctor(s32 arg0) {
    nw4r_snd_Sound3DListener_ctor(arg0 + 0x4C);
    return arg0;
}

/* 801F05E8 size 0x40 guess: array element constructor / empty destructor */
s32 Sdy_Listener_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
