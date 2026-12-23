/* game/race1/system_sound_manager_part3.c  0x8005BAD8-0x8005BB0C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void SoundManager_Update(SoundManager *self);
void SoundManager_UpdateDistanceSounds(SoundManager *self);
void SoundManager_UpdateEngineSounds(u32 *arg0);

/* 8005BAD8 size 0x34 likely: per frame update | live: ran only where expected */
void SoundManager_Update(SoundManager *self) {
    SoundManager_UpdateDistanceSounds(self);
    SoundManager_UpdateEngineSounds((u32 *) self);
}
