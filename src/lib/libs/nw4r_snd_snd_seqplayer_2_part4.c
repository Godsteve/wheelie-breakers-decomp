/* lib/libs/nw4r_snd_snd_seqplayer_2_part4.c  0x8020378C-0x802037A0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_SeqPlayer_InvalidateWaveData(void);
M2C_UNK nw4r_snd_SeqPlayer_dtor(s32);
void nw4r_snd_SeqPlayer_dtor_thunk_D0(s32 arg0);
void nw4r_snd_SeqPlayer_dtor_thunk_DC(s32 arg0);

/* 8020378C size 0x4 likely: vtable 802A31B0, object order */
void nw4r_snd_SeqPlayer_InvalidateWaveData(void) {

}

/* 80203790 size 0x8 likely: adjusts this by -0xD0 and jumps to 80202480 */
void nw4r_snd_SeqPlayer_dtor_thunk_D0(s32 arg0) {
    nw4r_snd_SeqPlayer_dtor(arg0 - 0xD0);
}

/* 80203798 size 0x8 likely: adjusts this by -0xDC and jumps to 80202480 */
void nw4r_snd_SeqPlayer_dtor_thunk_DC(s32 arg0) {
    nw4r_snd_SeqPlayer_dtor(arg0 - 0xDC);
}
