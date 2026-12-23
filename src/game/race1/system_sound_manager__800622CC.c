/* game/race1/system_sound_manager__800622CC.c: SoundManager_SetVolume. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 800622CC size 0x354 likely: volume of a handle | live: ran only where expected */
#include "wb/race1.h"

s32 Sdy_IsReady(void);
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
void Sdy_Stop(void *handle, s32 fadeFrames);
void Sdy_SetVolume(void *handle, s32 frames, f32 volume);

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

static inline SoundSlot *SoundManager_FindSlot(SoundManager *self, void **handle) {
    SoundSlot *search;
    s32 i;

    for (i = 0, search = self->slots; i < 96; search++, i++) {
        if (*handle == search->handle && search->used) {
            return &self->slots[i];
        }
    }
    return NULL;
}

/* Sets the volume (0 to 1) of one playing sound, faded over the given number of frames. The library gets the
 * value multiplied by the overall volume categoryVolume[0]. A slot whose sound has ended is freed. */
void SoundManager_SetVolume(SoundManager *self, void **handle, f32 volume, s32 frames) {
    s32 status;
    s32 playing;
    SoundSlot *slot;

    if (SoundManager_IsGroupReady(self)) {
        slot = SoundManager_FindSlot(self, handle);
        if (slot != NULL) {
            /* Keep the volume between 0 and 1. */
            if (volume > 1.0f) {
                volume = 1.0f;
            } else if (volume < 0.0f) {
                volume = 0.0f;
            }
            if (SoundManager_IsGroupReady(self)) {
                /* Status 0 and 5 both count as "not playing"; the handle is then stopped to release it. */
                status = Sdy_IsPlaying(slot->handle);
                if (status == 5 || status == 0) {
                    Sdy_Stop(slot->handle, 0);
                }
                playing = 0;
                if (status != 0 && status != 5) {
                    playing = 1;
                }
            } else {
                playing = 0;
            }
            if (playing) {
                /* A negative stored volume blocks the change. */
                if (slot->volume >= 0.0f) {
                    Sdy_SetVolume(slot->handle, frames, self->categoryVolume[0] * volume);
                    slot->volume = volume;
                }
            } else {
                /* The sound has ended: free the slot. */
                slot->handle = 0;
                slot->used = 0;
                slot->paused = 0;
                slot->volume = 1.0f;
                slot->pitch = 1.0f;
                slot->category = 0;
                slot->mode13 = 0;
                slot->isVoice = 0;
            }
        }
    }
}
