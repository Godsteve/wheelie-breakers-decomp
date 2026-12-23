/* lib/libs/nw4r_snd_snd_seqsound_part4.c  0x80203D58-0x80203D74. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_SeqSoundHandle_DetachSound(void **arg0);
void nw4r_snd_SeqSound_DetachTempSpecialHandle(void *arg0);
s32 nw4r_snd_SeqSound_IsAttachedTempSpecialHandle(void *arg0);

/* 80203D58 size 0x14 likely: vtable 802A3218, object order */
s32 nw4r_snd_SeqSound_IsAttachedTempSpecialHandle(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x280) != 0;
}

/* 80203D6C size 0x8 likely: vtable 802A3218, object order */
void nw4r_snd_SeqSound_DetachTempSpecialHandle(void *arg0) {
    nw4r_snd_SeqSoundHandle_DetachSound(M2C_FIELD(arg0, void ***, 0x280));
}
