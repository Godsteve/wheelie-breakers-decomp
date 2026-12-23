/* lib/libs/nw4r_snd_snd_seqsound_part3.c  0x80203C5C-0x80203C74. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK nw4r_snd_SeqPlayer_SetChannelPriority(s32);
M2C_UNK nw4r_snd_SeqPlayer_SetReleasePriorityFix(s32);
M2C_UNK nw4r_snd_SeqPlayer_SetSeqUserprocCallback(s32);
void nw4r_snd_SeqSound_SetChannelPriority(s32 arg0);
void nw4r_snd_SeqSound_SetReleasePriorityFix(s32 arg0);
void nw4r_snd_SeqSound_SetSeqUserprocCallback(s32 arg0);

/* 80203C5C size 0x8 likely: vtable 802A3218, object order */
void nw4r_snd_SeqSound_SetChannelPriority(s32 arg0) {
    nw4r_snd_SeqPlayer_SetChannelPriority(arg0 + 0x100);
}

/* 80203C64 size 0x8 likely: vtable 802A3218, object order */
void nw4r_snd_SeqSound_SetReleasePriorityFix(s32 arg0) {
    nw4r_snd_SeqPlayer_SetReleasePriorityFix(arg0 + 0x100);
}

/* 80203C6C size 0x8 likely: vtable 802A3218, object order */
void nw4r_snd_SeqSound_SetSeqUserprocCallback(s32 arg0) {
    nw4r_snd_SeqPlayer_SetSeqUserprocCallback(arg0 + 0x100);
}
