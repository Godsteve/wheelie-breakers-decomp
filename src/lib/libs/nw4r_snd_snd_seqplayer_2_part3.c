/* lib/libs/nw4r_snd_snd_seqplayer_2_part3.c  0x80202FC0-0x80202FE0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 nw4r_snd_SeqPlayer_GetPlayerTrack(s32 arg0, s32 arg1);

/* 80202FC0 size 0x20 likely: vtable 802A31B0, object order */
s32 nw4r_snd_SeqPlayer_GetPlayerTrack(s32 arg0, s32 arg1) {
    if (arg1 > 0xF) {
        return 0;
    }
    return M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x11C);
}
