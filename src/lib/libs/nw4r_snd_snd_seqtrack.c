/* lib/libs/nw4r_snd_snd_seqtrack.c  0x80203F20-0x80203F28. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_SeqTrack_SetPlayerTrackNo(void *arg0, s8 arg1);

/* 80203F20 size 0x8 likely: vtable 802A3268, object order */
void nw4r_snd_SeqTrack_SetPlayerTrackNo(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 4) = arg1;
}
