/* lib/libs/nw4r_snd_snd_wsdplayer_part3.c  0x80215F34-0x80215F84. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK nw4r_snd_WsdPlayer_InvalidateData(s32);
void nw4r_snd_WsdPlayer_InvalidateData_thunk_D0(s32 arg0);
void nw4r_snd_WsdPlayer_InvalidateWaveData(void);
void nw4r_snd_WsdPlayer_InvalidateWaveData_thunk_D0(s32 arg0);
s32 nw4r_snd_WsdPlayer_IsActive(void *arg0);
s32 nw4r_snd_WsdPlayer_IsPause(void *arg0);
s32 nw4r_snd_WsdPlayer_IsStarted(void *arg0);

/* 80215F34 size 0x4 likely: vtable 802A3518, object order */
void nw4r_snd_WsdPlayer_InvalidateWaveData(void) {

}

/* 80215F38 size 0x14 likely: vtable 802A3518, object order */
s32 nw4r_snd_WsdPlayer_IsPause(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xEA) != 0;
}

/* 80215F4C size 0x14 likely: vtable 802A3518, object order */
s32 nw4r_snd_WsdPlayer_IsStarted(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xE9) != 0;
}

/* 80215F60 size 0x14 likely: vtable 802A3518, object order */
s32 nw4r_snd_WsdPlayer_IsActive(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xE8) != 0;
}

/* 80215F74 size 0x8 likely: adjusts this by -0xD0 and jumps to 80215F34 */
#define nw4r_snd_WsdPlayer_InvalidateWaveData ((M2C_UNK (*)(s32))nw4r_snd_WsdPlayer_InvalidateWaveData)
void nw4r_snd_WsdPlayer_InvalidateWaveData_thunk_D0(s32 arg0) {
    nw4r_snd_WsdPlayer_InvalidateWaveData(arg0 - 0xD0);
}
#undef nw4r_snd_WsdPlayer_InvalidateWaveData

/* 80215F7C size 0x8 likely: adjusts this by -0xD0 and jumps to 80215480 */
void nw4r_snd_WsdPlayer_InvalidateData_thunk_D0(s32 arg0) {
    nw4r_snd_WsdPlayer_InvalidateData(arg0 - 0xD0);
}
