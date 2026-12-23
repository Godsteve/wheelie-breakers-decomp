/* lib/libs/nw4r_snd_snd_soundarchiveplayer_5.c  0x8020B118-0x8020B130. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void detail_ConvertLabelStringToSoundId__Q34nw4r3snd18SoundArchivePlayerFPCc(void *arg0);
void fn_8020B118(s32 arg0);
M2C_UNK nw4r_snd_SoundArchivePlayer_detail_SetupSound(s32);
void nw4r_snd_SoundArchivePlayer_detail_SetupSound_thunk_C(s32 arg0);
M2C_UNK nw4r_snd_SoundArchivePlayer_dtor(s32);
void nw4r_snd_SoundArchivePlayer_dtor_thunk_C(s32 arg0);

/* 8020B118 size 0x8 none:  */
void fn_8020B118(s32 arg0) {
    detail_ConvertLabelStringToSoundId__Q34nw4r3snd18SoundArchivePlayerFPCc(arg0 - 0xC);
}

/* 8020B120 size 0x8 likely: adjusts this by -0xC and jumps to 80209C28 */
void nw4r_snd_SoundArchivePlayer_detail_SetupSound_thunk_C(s32 arg0) {
    nw4r_snd_SoundArchivePlayer_detail_SetupSound(arg0 - 0xC);
}

/* 8020B128 size 0x8 likely: adjusts this by -0xC and jumps to 80208CBC */
void nw4r_snd_SoundArchivePlayer_dtor_thunk_C(s32 arg0) {
    nw4r_snd_SoundArchivePlayer_dtor(arg0 - 0xC);
}
