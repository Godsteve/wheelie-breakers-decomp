/* lib/libs/nw4r_snd_snd_strmsound_part2.c  0x80210508-0x80210564. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
void *nw4r_snd_StrmPlayer_dtor(void *arg0, s32 arg1);
s32 nw4r_snd_StrmSound_dtor(s32 arg0, s32 arg1);

/* 80210508 size 0x5C likely: vtable 802A3460, StrmPlayer at +0x100 */
s32 nw4r_snd_StrmSound_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        nw4r_snd_StrmPlayer_dtor(arg0 + 0x100, -1);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
