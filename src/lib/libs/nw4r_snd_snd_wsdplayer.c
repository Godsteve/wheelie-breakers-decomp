/* lib/libs/nw4r_snd_snd_wsdplayer.c  0x80215470-0x80215480. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_WsdPlayer_SetChannelPriority(void *arg0, s8 arg1);
void nw4r_snd_WsdPlayer_SetReleasePriorityFix(void *arg0, s8 arg1);

/* 80215470 size 0x8 likely: vtable 802A3518, object order */
void nw4r_snd_WsdPlayer_SetChannelPriority(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xF8) = arg1;
}

/* 80215478 size 0x8 likely: vtable 802A3518, object order */
void nw4r_snd_WsdPlayer_SetReleasePriorityFix(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xEC) = arg1;
}
