/* game/race1/system_sound_manager__8006108C.c: SoundManager_Stop. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8006108C size 0x220 likely: stops a handle with fade frames | live: ran only where expected */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Sdy_IsReady(void);
s32 Sdy_IsGroupLoading(u8 group);
void Sdy_Stop(void *handle, s32 fadeFrames);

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

/* Stops the sound of a handle, fading out over fadeFrames, and frees its slot. */
void SoundManager_Stop(SoundManager *self, void **handle, s32 fadeFrames) {
    SoundSlot *slot;

    if (SoundManager_IsGroupReady(self)) {
        slot = SoundManager_FindSlot(self, handle);
        if (slot != NULL) {
            Sdy_Stop(slot->handle, fadeFrames);
            /* Set the slot back to its default values. */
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
