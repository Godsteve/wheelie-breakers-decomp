/* game/race1/system_sound_manager__80062938.c: SoundManager_SetPosition. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 80062938 size 0x32C likely: position of a handle | live: ran only where expected */
#include "wb/race1.h"

s32 Sdy_IsReady(void);
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
void Sdy_Stop(void *handle, s32 fadeFrames);
void Sdy_SetPosition(void *handle, f32 x, f32 y, f32 z);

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

/* Moves one playing 3D sound to a new position. A slot whose sound has ended is freed. */
void SoundManager_SetPosition(SoundManager *self, void **handle, const RaceVec3 *pos) {
    s32 status;
    s32 playing;
    SoundSlot *slot;
    f32 x, y, z;

    z = pos->z;
    y = pos->y;
    x = pos->x;
    if (SoundManager_IsGroupReady(self)) {
        slot = SoundManager_FindSlot(self, handle);
        if (slot != NULL) {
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
                Sdy_SetPosition(slot->handle, x, y, z);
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
