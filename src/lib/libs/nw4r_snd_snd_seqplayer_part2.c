/* lib/libs/nw4r_snd_snd_seqplayer_part2.c  0x802000AC-0x802000EC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void fn_802000AC(void);
void fn_802000B0(void);
void fn_802000CC(s32 arg0);
M2C_UNK nw4r_snd_SeqPlayer_InvalidateData(s32);
void nw4r_snd_SeqPlayer_InvalidateData_thunk_D0(s32 arg0);
u8 nw4r_snd_SeqPlayer_IsActive(void *arg0);
u8 nw4r_snd_SeqPlayer_IsPause(void *arg0);
u8 nw4r_snd_SeqPlayer_IsStarted(void *arg0);
void nw4r_snd_SeqPlayer_OnShutdownSoundThread(void **arg0);
void nw4r_snd_SeqPlayer_OnShutdownSoundThread_thunk_DC(s32 arg0);
M2C_UNK nw4r_snd_SeqPlayer_OnUpdateFrameSoundThread(s32);
void nw4r_snd_SeqPlayer_OnUpdateFrameSoundThread_thunk_DC(s32 arg0);

/* 802000AC size 0x4 none:  */
void fn_802000AC(void) {

}

/* 802000B0 size 0x4 none:  */
void fn_802000B0(void) {

}

/* 802000B4 size 0x8 likely: vtable 802A31B0 slot order */
u8 nw4r_snd_SeqPlayer_IsPause(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xEA);
}

/* 802000BC size 0x8 likely: vtable 802A31B0 slot order */
u8 nw4r_snd_SeqPlayer_IsStarted(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xE9);
}

/* 802000C4 size 0x8 likely: vtable 802A31B0 slot order */
u8 nw4r_snd_SeqPlayer_IsActive(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xE8);
}

/* 802000CC size 0x8 none:  */
#define fn_802000AC ((M2C_UNK (*)(s32))fn_802000AC)
void fn_802000CC(s32 arg0) {
    fn_802000AC(arg0 - 0xD0);
}
#undef fn_802000AC

/* 802000D4 size 0x8 likely: adjusts this by -0xD0 and jumps to 80202DF4 */
void nw4r_snd_SeqPlayer_InvalidateData_thunk_D0(s32 arg0) {
    nw4r_snd_SeqPlayer_InvalidateData(arg0 - 0xD0);
}

/* 802000DC size 0x8 likely: adjusts this by -0xDC and jumps to 8020009C */
void nw4r_snd_SeqPlayer_OnShutdownSoundThread_thunk_DC(s32 arg0) {
    nw4r_snd_SeqPlayer_OnShutdownSoundThread(arg0 - 0xDC);
}

/* 802000E4 size 0x8 likely: adjusts this by -0xDC and jumps to 80200098 */
void nw4r_snd_SeqPlayer_OnUpdateFrameSoundThread_thunk_DC(s32 arg0) {
    nw4r_snd_SeqPlayer_OnUpdateFrameSoundThread(arg0 - 0xDC);
}
