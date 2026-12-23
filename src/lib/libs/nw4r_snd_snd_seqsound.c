/* lib/libs/nw4r_snd_snd_seqsound.c  0x80203894-0x802038C8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_BasicSound_InitParam(void *arg0);
void nw4r_snd_SeqSound_InitParam(void *arg0);

/* 80203894 size 0x34 likely: vtable 802A3218, object order */
void nw4r_snd_SeqSound_InitParam(void *arg0) {
    nw4r_snd_BasicSound_InitParam(arg0);
    M2C_FIELD(arg0, s32 *, 0x290) = 0;
}
