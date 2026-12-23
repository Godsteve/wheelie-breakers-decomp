/* lib/libs/nw4r_snd_snd_externalsoundplayer.c  0x801FE990-0x801FE9B8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_ExternalSoundPlayer_ctor(void *arg0);

/* 801FE990 size 0x28 likely: object order, list of BasicSound */
void nw4r_snd_ExternalSoundPlayer_ctor(void *arg0) {
    void *temp_r5;

    M2C_FIELD(arg0, void **, 4) = NULL;
    temp_r5 = arg0 + 4;
    M2C_FIELD(arg0, void **, 8) = NULL;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, void **, 4) = temp_r5;
    M2C_FIELD(arg0, void **, 8) = temp_r5;
    M2C_FIELD(arg0, s32 *, 0xC) = 1;
}
