/* lib/libs/nw4r_snd_snd_seqsound_part2.c  0x80203AA0-0x80203B14. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_BasicSound_Stop(void *arg0, s32 arg1);
void nw4r_snd_SeqPlayer_SetSeqData(void *arg0, s32 arg1, s32 arg2);
void nw4r_snd_SeqPlayer_Skip(void *arg0, s32 arg1, s32 arg2);
void nw4r_snd_SeqSound_NotifyLoadAsyncEndSeqData(s32 arg0, s32 arg1, void *arg2);

/* 80203AA0 size 0x74 likely: vtable 802A3218, object order */
void nw4r_snd_SeqSound_NotifyLoadAsyncEndSeqData(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_r5;

    M2C_FIELD(arg2, s8 *, 0x294) = 0;
    if (arg0 == 0) {
        nw4r_snd_BasicSound_Stop(arg2, 0);
        return;
    }
    nw4r_snd_SeqPlayer_SetSeqData(arg2 + 0x100, arg1, M2C_FIELD(arg2, s32 *, 0x288));
    temp_r5 = M2C_FIELD(arg2, s32 *, 0x290);
    if (temp_r5 > 0) {
        nw4r_snd_SeqPlayer_Skip(arg2 + 0x100, M2C_FIELD(arg2, s32 *, 0x28C), temp_r5);
    }
    M2C_FIELD(arg2, s8 *, 0x295) = 1;
}
