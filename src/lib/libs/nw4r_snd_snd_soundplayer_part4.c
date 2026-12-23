/* lib/libs/nw4r_snd_snd_soundplayer_part4.c  0x8020BDE0-0x8020BDE8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_SoundPlayer_detail_SetPlayableSoundLimit(void *arg0, s32 arg1);

/* 8020BDE0 size 0x8 likely: object order, SoundThread mutex around BasicSound lists */
void nw4r_snd_SoundPlayer_detail_SetPlayableSoundLimit(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x28) = arg1;
}
