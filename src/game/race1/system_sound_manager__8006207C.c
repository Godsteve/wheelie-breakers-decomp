/* game/race1/system_sound_manager__8006207C.c: SoundManager_GetStatus. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8006207C size 0x250 likely: returns 0 none .. 3 | live: ran only where expected */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Sdy_IsReady(void);
s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);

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

/* 0 no sound or ended, 1 loading, 2 loaded and ready to start, 3 playing */
s32 SoundManager_GetStatus(SoundManager *self, void **handle) {
    s32 status;
    SoundSlot *slot;

    if (SoundManager_IsGroupReady(self)) {
        slot = SoundManager_FindSlot(self, handle);
        if (slot != NULL) {
            switch (Sdy_IsPlaying(slot->handle)) {
            case 4:
                status = 3;
                break;
            case 1:
            case 2:
                status = 1;
                break;
            case 3:
                status = 2;
                break;
            default:
                status = 0;
                slot->handle = 0;
                slot->used = 0;
                slot->paused = 0;
                slot->volume = 1.0f;
                slot->pitch = 1.0f;
                slot->category = 0;
                slot->mode13 = 0;
                slot->isVoice = 0;
                break;
            }
            return status;
        }
    }
    return 0;
}
