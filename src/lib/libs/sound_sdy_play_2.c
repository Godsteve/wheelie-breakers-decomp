/* lib/libs/sound_sdy_play_2.c  0x801E60C4-0x801E61C0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 dtor_801E60C4(s32 arg0, s32 arg1);
s32 dtor_801E6118(s32 arg0, s32 arg1);
s32 dtor_801E616C(s32 arg0, s32 arg1);
void nw4r_snd_SeqSoundHandle_DetachSound(void **arg0);
void nw4r_snd_StrmSoundHandle_DetachSound(void **arg0);
void nw4r_snd_WaveSoundHandle_DetachSound(void **arg0);

/* 801E60C4 size 0x54 likely: calls WaveSoundHandle DetachSound */
s32 dtor_801E60C4(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        nw4r_snd_WaveSoundHandle_DetachSound((void **) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 801E6118 size 0x54 likely: calls StrmSoundHandle DetachSound */
s32 dtor_801E6118(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        nw4r_snd_StrmSoundHandle_DetachSound((void **) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 801E616C size 0x54 likely: calls SeqSoundHandle DetachSound */
s32 dtor_801E616C(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        nw4r_snd_SeqSoundHandle_DetachSound((void **) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
