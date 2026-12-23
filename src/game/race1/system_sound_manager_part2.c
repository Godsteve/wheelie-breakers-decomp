/* game/race1/system_sound_manager_part2.c  0x8005B968-0x8005BA38. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void Sdy_Reset(void);
void SoundManager_Destroy(SoundManager *self);
void __dl__FPv(s32 arg0);
extern SoundManager *gSoundManager;

/* 8005B968 size 0x48 proven: deletes gSoundManager */
/* Shuts down the sound library and deletes the sound manager. The global object is used, not self. */
void SoundManager_Destroy(SoundManager *self) {
    SoundManager *manager = gSoundManager;

    if (manager != NULL) {
        if (manager != NULL) {
            Sdy_Reset();
            __dl__FPv(manager);
        }
        gSoundManager = NULL;
    }
}

/* 8005B9B0 size 0x88 likely: loads a sound group, stores +0x780 | live: ran only where expected */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* small functions of SoundManager that were built into their callers */
static inline s32 SoundManager_IsSystemReady(SoundManager *self) {
    if (self->systemReady == 0) {
        if (Sdy_IsReady() == 0) {
            return 0;
        }
        self->systemReady = 1;
    }
    return 1;
}

/* Starts loading a group of sounds. Nothing happens when a group is ready already or the sound library has not
 * started yet. */
void SoundManager_LoadGroup(SoundManager *self, s32 group) {

    if (self->groupReady == 0) {
        if (SoundManager_IsSystemReady(self)) {
            Sdy_LoadGroup(group);
            self->group = group;
            self->groupReady = 0;
        }
    }
}
#pragma pop
