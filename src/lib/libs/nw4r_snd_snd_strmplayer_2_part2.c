/* lib/libs/nw4r_snd_snd_strmplayer_2_part2.c  0x8020FEC8-0x8020FF00. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u8 nw4r_snd_StrmPlayer_IsActive(void *arg0);
u8 nw4r_snd_StrmPlayer_IsPause(void *arg0);
u8 nw4r_snd_StrmPlayer_IsStarted(void *arg0);
void nw4r_snd_StrmPlayer_OnShutdownSoundThread(void **arg0);
void nw4r_snd_StrmPlayer_OnShutdownSoundThread_thunk_D0(s32 arg0);
M2C_UNK nw4r_snd_StrmPlayer_OnUpdateFrameSoundThread(s32);
void nw4r_snd_StrmPlayer_OnUpdateFrameSoundThread_thunk_D0(s32 arg0);
M2C_UNK nw4r_snd_StrmPlayer_OnUpdateVoiceSoundThread(s32);
void nw4r_snd_StrmPlayer_OnUpdateVoiceSoundThread_thunk_D0(s32 arg0);
M2C_UNK nw4r_snd_StrmPlayer_dtor(s32);
void nw4r_snd_StrmPlayer_dtor_thunk_D0(s32 arg0);

/* 8020FEC8 size 0x8 likely: vtable 802A33E8, object order */
u8 nw4r_snd_StrmPlayer_IsPause(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x123);
}

/* 8020FED0 size 0x8 likely: vtable 802A33E8, object order */
u8 nw4r_snd_StrmPlayer_IsStarted(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x11E);
}

/* 8020FED8 size 0x8 likely: vtable 802A33E8, object order */
u8 nw4r_snd_StrmPlayer_IsActive(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x11D);
}

/* 8020FEE0 size 0x8 likely: adjusts this by -0xD0 and jumps to 8020FEB8 */
void nw4r_snd_StrmPlayer_OnShutdownSoundThread_thunk_D0(s32 arg0) {
    nw4r_snd_StrmPlayer_OnShutdownSoundThread(arg0 - 0xD0);
}

/* 8020FEE8 size 0x8 likely: adjusts this by -0xD0 and jumps to 8020FEB4 */
void nw4r_snd_StrmPlayer_OnUpdateVoiceSoundThread_thunk_D0(s32 arg0) {
    nw4r_snd_StrmPlayer_OnUpdateVoiceSoundThread(arg0 - 0xD0);
}

/* 8020FEF0 size 0x8 likely: adjusts this by -0xD0 and jumps to 8020FEB0 */
void nw4r_snd_StrmPlayer_OnUpdateFrameSoundThread_thunk_D0(s32 arg0) {
    nw4r_snd_StrmPlayer_OnUpdateFrameSoundThread(arg0 - 0xD0);
}

/* 8020FEF8 size 0x8 likely: adjusts this by -0xD0 and jumps to 8020D6AC */
void nw4r_snd_StrmPlayer_dtor_thunk_D0(s32 arg0) {
    nw4r_snd_StrmPlayer_dtor(arg0 - 0xD0);
}
