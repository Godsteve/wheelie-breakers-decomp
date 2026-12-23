/* lib/libs/nw4r_snd_snd_strmplayer_2.c  0x8020FEB0-0x8020FEB8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_StrmPlayer_OnUpdateFrameSoundThread(void);
void nw4r_snd_StrmPlayer_OnUpdateVoiceSoundThread(void);
M2C_UNK nw4r_snd_StrmPlayer_Update();
M2C_UNK nw4r_snd_StrmPlayer_UpdateBuffer();

/* 8020FEB0 size 0x4 likely: vtable 802A33E8, object order */
void nw4r_snd_StrmPlayer_OnUpdateFrameSoundThread(void) {
    nw4r_snd_StrmPlayer_Update();
}

/* 8020FEB4 size 0x4 likely: vtable 802A33E8, object order */
void nw4r_snd_StrmPlayer_OnUpdateVoiceSoundThread(void) {
    nw4r_snd_StrmPlayer_UpdateBuffer();
}
