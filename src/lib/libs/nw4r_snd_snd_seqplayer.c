/* lib/libs/nw4r_snd_snd_seqplayer.c  0x80200098-0x8020009C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_SeqPlayer_OnUpdateFrameSoundThread(void);
M2C_UNK nw4r_snd_SeqPlayer_Update();

/* 80200098 size 0x4 likely: vtable 802A31B0 slot order */
void nw4r_snd_SeqPlayer_OnUpdateFrameSoundThread(void) {
    nw4r_snd_SeqPlayer_Update();
}
