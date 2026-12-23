/* lib/libs/nw4r_snd_snd_sound3dmanager_2_part3.c  0x80206AB0-0x80206AC8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

M2C_UNK __dt__Q34nw4r3snd14Sound3DManagerFv(s32);
M2C_UNK detail_AllocAmbientArg__Q34nw4r3snd14Sound3DManagerFUl(s32);
M2C_UNK detail_FreeAmbientArg__Q34nw4r3snd14Sound3DManagerFPvPCQ44nw4r3snd6detail10BasicSound(s32);
void nw4r_snd_Sound3DManager_detail_AllocAmbientArg_thunk_4(s32 arg0);
void nw4r_snd_Sound3DManager_detail_FreeAmbientArg_thunk_4(s32 arg0);
void nw4r_snd_Sound3DManager_dtor_thunk_4(s32 arg0);

/* 80206AB0 size 0x8 likely: adjusts this by -0x4 and jumps to 80206A2C */
void nw4r_snd_Sound3DManager_detail_FreeAmbientArg_thunk_4(s32 arg0) {
    detail_FreeAmbientArg__Q34nw4r3snd14Sound3DManagerFPvPCQ44nw4r3snd6detail10BasicSound(arg0 - 4);
}

/* 80206AB8 size 0x8 likely: adjusts this by -0x4 and jumps to 802069C0 */
void nw4r_snd_Sound3DManager_detail_AllocAmbientArg_thunk_4(s32 arg0) {
    detail_AllocAmbientArg__Q34nw4r3snd14Sound3DManagerFUl(arg0 - 4);
}

/* 80206AC0 size 0x8 likely: adjusts this by -0x4 and jumps to 801F0554 */
void nw4r_snd_Sound3DManager_dtor_thunk_4(s32 arg0) {
    __dt__Q34nw4r3snd14Sound3DManagerFv(arg0 - 4);
}
