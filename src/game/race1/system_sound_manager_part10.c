/* game/race1/system_sound_manager_part10.c  0x8006374C-0x80063810. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void SoundManager_ResetEngineSounds(SoundManager *self);
void SoundManager_SetEngineListenerActive(s32 arg0, s32 arg1, s8 arg2);

/* 8006374C size 0xB4 likely: clears 8 x 0x28 entries at +0xDE4 | live: ran only where expected */
void SoundManager_ResetEngineSounds(SoundManager *self) {
    self->engineListenerFlag = 0;
    self->engineListenerActive = 1;
    self->unkDB4[0] = 0;
    self->unkDB4[1] = 1;
    self->unkDB4[0x10] = 0;
    self->unkDB4[0x11] = 1;
    self->unkDB4[0x20] = 0;
    self->unkDB4[0x21] = 1;
    self->engineSounds[0].unk0[0] = 0;
    M2C_FIELD(self, s32 *, 0xDE8) = 0;
    M2C_FIELD(self, s32 *, 0xDEC) = 0xFFFF;
    M2C_FIELD(self, s32 *, 0xDF0) = 0xFFFF;
    self->engineSounds[1].unk0[0] = 0;
    M2C_FIELD(self, s32 *, 0xE10) = 0;
    M2C_FIELD(self, s32 *, 0xE14) = 0xFFFF;
    M2C_FIELD(self, s32 *, 0xE18) = 0xFFFF;
    self->engineSounds[2].unk0[0] = 0;
    M2C_FIELD(self, s32 *, 0xE38) = 0;
    M2C_FIELD(self, s32 *, 0xE3C) = 0xFFFF;
    M2C_FIELD(self, s32 *, 0xE40) = 0xFFFF;
    self->engineSounds[3].unk0[0] = 0;
    M2C_FIELD(self, s32 *, 0xE60) = 0;
    M2C_FIELD(self, s32 *, 0xE64) = 0xFFFF;
    M2C_FIELD(self, s32 *, 0xE68) = 0xFFFF;
    self->engineSounds[4].unk0[0] = 0;
    M2C_FIELD(self, s32 *, 0xE88) = 0;
    M2C_FIELD(self, s32 *, 0xE8C) = 0xFFFF;
    M2C_FIELD(self, s32 *, 0xE90) = 0xFFFF;
    self->engineSounds[5].unk0[0] = 0;
    M2C_FIELD(self, s32 *, 0xEB0) = 0;
    M2C_FIELD(self, s32 *, 0xEB4) = 0xFFFF;
    M2C_FIELD(self, s32 *, 0xEB8) = 0xFFFF;
    self->engineSounds[6].unk0[0] = 0;
    M2C_FIELD(self, s32 *, 0xED8) = 0;
    M2C_FIELD(self, s32 *, 0xEDC) = 0xFFFF;
    M2C_FIELD(self, s32 *, 0xEE0) = 0xFFFF;
    self->engineSounds[7].unk0[0] = 0;
    M2C_FIELD(self, s32 *, 0xF00) = 0;
    M2C_FIELD(self, s32 *, 0xF04) = 0xFFFF;
    M2C_FIELD(self, s32 *, 0xF08) = 0xFFFF;
}

/* 80063800 size 0x10 likely: writes +0xDA5 | live: ran only where expected */
void SoundManager_SetEngineListenerActive(s32 arg0, s32 arg1, s8 arg2) {
    M2C_FIELD((arg0 + (arg1 * 0x10)), s8 *, 0xDA5) = arg2;
}
