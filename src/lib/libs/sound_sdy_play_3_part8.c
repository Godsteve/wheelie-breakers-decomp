/* lib/libs/sound_sdy_play_3_part8.c  0x801F04FC-0x801F0554. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
void *nw4r_snd_SoundArchivePlayer_dtor(void *arg0, s32 arg1);
s32 nw4r_snd_SoundArchivePlayer_dtorWrapper(s32 arg0, s32 arg1);

/* 801F04FC size 0x58 likely: calls the SoundArchivePlayer destructor */
s32 nw4r_snd_SoundArchivePlayer_dtorWrapper(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        nw4r_snd_SoundArchivePlayer_dtor((void *) arg0, -1);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
