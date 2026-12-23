/* lib/libs/nw4r_snd_snd_soundplayer.c  0x8020B4E4-0x8020B5F8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
void *__dt__Q44nw4r2ut6detail12LinkListImplFv(void *arg0, s32 arg1);
void nw4r_snd_SoundPlayer_TmpList_ctor(void *arg0);
s32 nw4r_snd_SoundPlayer_TmpList_dtor(s32 arg0, s32 arg1);
s32 nw4r_snd_SoundPlayer_ctor(void *arg0);

/* 8020B4E4 size 0x9C likely: object order, SoundThread mutex around BasicSound lists */
s32 nw4r_snd_SoundPlayer_ctor(void *arg0) {
    void *temp_r7;
    void *temp_r8;
    void *temp_r9;

    M2C_FIELD(arg0, void **, 4) = NULL;
    temp_r7 = arg0 + 4;
    M2C_FIELD(arg0, void **, 8) = NULL;
    temp_r8 = arg0 + 0x10;
    temp_r9 = arg0 + 0x1C;
    M2C_FIELD(arg0, void **, 0x10) = NULL;
    M2C_FIELD(arg0, void **, 0x14) = NULL;
    M2C_FIELD(arg0, void **, 0x1C) = NULL;
    M2C_FIELD(arg0, void **, 0x20) = NULL;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, void **, 4) = temp_r7;
    M2C_FIELD(arg0, void **, 8) = temp_r7;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, void **, 0x10) = temp_r8;
    M2C_FIELD(arg0, void **, 0x14) = temp_r8;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, void **, 0x1C) = temp_r9;
    M2C_FIELD(arg0, void **, 0x20) = temp_r9;
    M2C_FIELD(arg0, s32 *, 0x24) = 1;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x7FFFFFFF;
    M2C_FIELD(arg0, f32 *, 0x2C) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    M2C_FIELD(arg0, f32 *, 0x38) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x4C) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x3C) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x40) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x44) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x48) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x50) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x58) = 0.0f;
    return (s32) arg0;
}

/* 8020B580 size 0x20 likely: 128 list heads at 80377FB8 used by detail_SortPriorityList */
void nw4r_snd_SoundPlayer_TmpList_ctor(void *arg0) {
    void *temp_r4;

    temp_r4 = arg0 + 4;
    M2C_FIELD(arg0, void **, 4) = NULL;
    M2C_FIELD(arg0, void **, 8) = NULL;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, void **, 4) = temp_r4;
    M2C_FIELD(arg0, void **, 8) = temp_r4;
}

/* 8020B5A0 size 0x58 likely: 128 list heads at 80377FB8 used by detail_SortPriorityList */
s32 nw4r_snd_SoundPlayer_TmpList_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        __dt__Q44nw4r2ut6detail12LinkListImplFv((void *) arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
