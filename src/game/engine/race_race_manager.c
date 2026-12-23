/* game/engine/race_race_manager.c  0x8003D064-0x8003D1CC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

M2C_UNK Mtx34_ctor(s32);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
M2C_UNK RaceCamera_PreDraw(s32);
void RaceManager_PreDrawCallback(s32 arg0, void *arg1);
void *RaceManager_ctor(void *arg0);
s32 RaceManager_dtor(RaceManager *self, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *gSoundManager;

/* 8003D064 size 0x28 proven: registered with SetPreDrawCallback, layer - 6 selects the view */
void RaceManager_PreDrawCallback(s32 arg0, void *arg1) {
    s32 temp_r3;

    temp_r3 = arg0 - 6;
    if ((temp_r3 >= 0) && (temp_r3 < (s32) M2C_FIELD(arg1, s32 *, 0xE0))) {
        RaceCamera_PreDraw(M2C_FIELD((arg1 + (temp_r3 * 4)), s32 *, 0x30));
    }
}

/* 8003D08C size 0xD8 proven: clears fields */
void *RaceManager_ctor(void *arg0) {
    Mtx34_ctor(arg0 + 0x94);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
    M2C_FIELD(arg0, s32 *, 0x110) = 0;
    M2C_FIELD(arg0, s8 *, 0x408) = 1;
    M2C_FIELD(arg0, s8 *, 0x400) = 0;
    M2C_FIELD(arg0, s8 *, 0x409) = 1;
    M2C_FIELD(arg0, s8 *, 0x401) = 0;
    M2C_FIELD(arg0, s8 *, 0x115) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s8 *, 0x418) = 1;
    M2C_FIELD(arg0, s8 *, 0x319) = 0;
    M2C_FIELD(arg0, s8 *, 0x31A) = 1;
    M2C_FIELD(arg0, s8 *, 0x2DD) = 0;
    M2C_FIELD(arg0, s32 *, 0x118) = 0;
    return arg0;
}

/* 8003D164 size 0x68 proven: deletes parts */
s32 RaceManager_dtor(RaceManager *self, s32 arg1) {
    if (self != NULL) {
        M2C_FIELD(gSoundManager, s8 *, 0x795) = 1;
        Mtx34_dtor((s32) &self->unk88[0xC], -1);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}
