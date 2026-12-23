/* game/race1/system_sound_manager__8005E6A4.c: SoundManager_SetCategoryVolume. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005E6A4 size 0x184 tested: writes +0x784.. and updates playing slots | live: Options, volume of effects/music up: +0x788/+0x78C .8 to .9 */
#include "wb/race1.h"

s32 Sdy_IsReady(void);
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Sdy_IsGroupLoading(u8 group);
void Sdy_SetCategoryVolume(s32 category, s32 frames, f32 volume);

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

static inline s32 SoundManager_IsGroupReady(SoundManager *self) {
    if (self->groupReady == 0) {
        if (SoundManager_IsSystemReady(self)) {
            if (self->group == 0xFF || Sdy_IsGroupLoading(self->group) != 3) {
                return 0;
            }
            self->groupReady = 1;
        } else {
            return 0;
        }
    }
    return 1;
}

/* Sets the volume (0 to 1) of a sound kind, faded over the given number of frames. The library is only called
 * when the value really changes. */
void SoundManager_SetCategoryVolume(SoundManager *self, s32 kind, s32 frames, f32 volume) {

    if (SoundManager_IsGroupReady(self)) {
        /* Keep the volume between 0 and 1. */
        if (volume > 1.0f) {
            volume = 1.0f;
        } else if (volume < 0.0f) {
            volume = 0.0f;
        }
        /* Kinds 1 to 3 share library category 0; kind 4 is category 1 and kind 5 is category 2. */
        switch (kind) {
        case 4:
            if (self->categoryVolume[2] != volume) {
                self->categoryVolume[2] = volume;
                Sdy_SetCategoryVolume(1, frames, volume);
            }
            break;
        case 5:
            if (self->categoryVolume[3] != volume) {
                self->categoryVolume[3] = volume;
                Sdy_SetCategoryVolume(2, frames, volume);
            }
            break;
        case 1:
        case 2:
        case 3:
            if (self->categoryVolume[1] != volume) {
                self->categoryVolume[1] = volume;
                Sdy_SetCategoryVolume(0, frames, volume);
            }
            break;
        }
    }
}
