/* lib/libs/sound_sdy_play_4_part2.c  0x801F0644-0x801F0684. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 nw4r_snd_Sound3DEngine_dtor(s32 arg0, s32 arg1);

/* 801F0644 size 0x40 likely: registered with the engine object in the static initialiser 80206A68 */
s32 nw4r_snd_Sound3DEngine_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
