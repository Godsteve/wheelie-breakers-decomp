/* lib/libs/nw4r_snd_snd_sound3dactor.c  0x802056B8-0x80205704. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void detail_UpdateAmbientArg__Q34nw4r3snd12Sound3DActorFPvPCQ44nw4r3snd6detail10BasicSound(void *arg0, void *arg1);
void nw4r_snd_Sound3DActor_UpdateAmbientArg_thunk_54(s32 arg0);
M2C_UNK nw4r_snd_Sound3DActor_dtor(s32);
void nw4r_snd_Sound3DActor_dtor_thunk_54(s32 arg0);

/* 802056B8 size 0x3C likely: vtable 802A3278, object order */
void detail_UpdateAmbientArg__Q34nw4r3snd12Sound3DActorFPvPCQ44nw4r3snd6detail10BasicSound(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0x64);
    M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x68);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x6C);
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
    M2C_FIELD(arg1, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
    M2C_FIELD(arg1, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
    M2C_FIELD(arg1, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x60);
}

/* 802056F4 size 0x8 likely: adjusts this by -0x54 and jumps to 802056B8 */
#define detail_UpdateAmbientArg__Q34nw4r3snd12Sound3DActorFPvPCQ44nw4r3snd6detail10BasicSound ((M2C_UNK (*)(s32))detail_UpdateAmbientArg__Q34nw4r3snd12Sound3DActorFPvPCQ44nw4r3snd6detail10BasicSound)
void nw4r_snd_Sound3DActor_UpdateAmbientArg_thunk_54(s32 arg0) {
    detail_UpdateAmbientArg__Q34nw4r3snd12Sound3DActorFPvPCQ44nw4r3snd6detail10BasicSound(arg0 - 0x54);
}
#undef detail_UpdateAmbientArg__Q34nw4r3snd12Sound3DActorFPvPCQ44nw4r3snd6detail10BasicSound

/* 802056FC size 0x8 likely: adjusts this by -0x54 and jumps to 80205418 */
void nw4r_snd_Sound3DActor_dtor_thunk_54(s32 arg0) {
    nw4r_snd_Sound3DActor_dtor(arg0 - 0x54);
}
