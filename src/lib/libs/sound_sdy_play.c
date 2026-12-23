/* lib/libs/sound_sdy_play.c  0x801E5C80-0x801E5CDC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void DetachSound__Q34nw4r3snd11SoundHandleFv(void **arg0);
void __dl__FPv(s32 arg0);
s32 dtor_801E5C80(s32 arg0, s32 arg1);

/* 801E5C80 size 0x5C likely: detaches the SoundHandle at +0x1C, element destructor of the request table */
s32 dtor_801E5C80(s32 arg0, s32 arg1) {
    void **temp_r3;

    if (arg0 != 0) {
        temp_r3 = arg0 + 0x1C;
        if (temp_r3 != NULL) {
            DetachSound__Q34nw4r3snd11SoundHandleFv(temp_r3);
        }
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
