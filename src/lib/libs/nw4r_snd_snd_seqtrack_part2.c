/* lib/libs/nw4r_snd_snd_seqtrack_part2.c  0x80204268-0x80204294. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_SeqTrack_Open(void *arg0);
void nw4r_snd_SeqTrack_SetSeqData(void *arg0, s32 arg1, s32 arg2);

/* 80204268 size 0x10 likely: vtable 802A3268, object order */
void nw4r_snd_SeqTrack_SetSeqData(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x50) = arg1;
    M2C_FIELD(arg0, s32 *, 0x54) = (s32) (arg1 + arg2);
}

/* 80204278 size 0x1C likely: vtable 802A3268, object order */
void nw4r_snd_SeqTrack_Open(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x7E) = 0;
    M2C_FIELD(arg0, s8 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 1;
}
