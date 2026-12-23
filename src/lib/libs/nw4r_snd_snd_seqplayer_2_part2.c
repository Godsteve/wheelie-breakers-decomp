/* lib/libs/nw4r_snd_snd_seqplayer_2_part2.c  0x80202D40-0x80202D5C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_SeqPlayer_SetChannelPriority(void *arg0, s8 arg1);
void nw4r_snd_SeqPlayer_SetReleasePriorityFix(void *arg0, s8 arg1);
void nw4r_snd_SeqPlayer_SetSeqUserprocCallback(void *arg0, s32 arg1, s32 arg2);

/* 80202D40 size 0x8 likely: vtable 802A31B0, object order */
void nw4r_snd_SeqPlayer_SetChannelPriority(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x105) = arg1;
}

/* 80202D48 size 0x8 likely: vtable 802A31B0, object order */
void nw4r_snd_SeqPlayer_SetReleasePriorityFix(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xEB) = arg1;
}

/* 80202D50 size 0xC likely: vtable 802A31B0, object order */
void nw4r_snd_SeqPlayer_SetSeqUserprocCallback(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x114) = arg1;
    M2C_FIELD(arg0, s32 *, 0x118) = arg2;
}
