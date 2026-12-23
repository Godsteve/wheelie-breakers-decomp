/* game/race1/system_sound_manager_part7.c  0x80061598-0x80061794. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
s32 Sdy_IsReady(void);
void Sdy_Stop(void *handle, s32 fadeFrames);
void SoundManager_Prepare(SoundManager *self, u32 soundId, void **owner, s32 a, s32 b);
void SoundManager_PrepareInSlot(SoundManager *self, SoundSlot *slot, u32 soundId, void **owner, s32 a, s32 b);

/* 80061598 size 0x1FC likely: prepares a handle | live: ran only where expected */
/* Finds a free slot and prepares a sound in it (SoundManager_PrepareInSlot). a and b are passed on. When all 96
 * slots are busy nothing happens. */
void SoundManager_Prepare(SoundManager *self, u32 soundId, void **owner, s32 a, s32 b) {
    s32 systemReady;
    s32 groupLoaded;
    s32 status;
    s32 playing;
    s32 i;
    SoundSlot *search;
    SoundSlot *slot;

    do {
        /* The sound group must be loaded. The answer is kept in groupReady, so the library is asked only until it says yes. */
        if (self->groupReady == 0) {
            do {
                /* The same for the sound library itself. */
                if (self->systemReady == 0) {
                    if (Sdy_IsReady() == 0) {
                        systemReady = 0;
                        break;
                    }
                    self->systemReady = 1;
                }
                systemReady = 1;
            } while (0);
            if (systemReady) {
                /* 0xFF = no group chosen; library state 3 = group loaded. */
                if (self->group == 0xFF || Sdy_IsGroupLoading(self->group) != 3) {
                    groupLoaded = 0;
                    break;
                }
                self->groupReady = 1;
            } else {
                groupLoaded = 0;
                break;
            }
        }
        groupLoaded = 1;
    } while (0);
    if (groupLoaded) {
        /* Look for the first of the 96 slots that is not playing. */
        for (i = 0, search = self->slots; i < 96; i++, search++) {
            do {
                if (self->groupReady == 0) {
                    do {
                        if (self->systemReady == 0) {
                            if (Sdy_IsReady() == 0) {
                                systemReady = 0;
                                break;
                            }
                            self->systemReady = 1;
                        }
                        systemReady = 1;
                    } while (0);
                    if (systemReady) {
                        if (self->group == 0xFF || Sdy_IsGroupLoading(self->group) != 3) {
                            groupLoaded = 0;
                            break;
                        }
                        self->groupReady = 1;
                    } else {
                        groupLoaded = 0;
                        break;
                    }
                }
                groupLoaded = 1;
            } while (0);
            if (groupLoaded) {
                /* Status 0 and 5 both count as "not playing"; the handle is then stopped to release it. */
                status = Sdy_IsPlaying(search->handle);
                if (status == 5 || status == 0) {
                    Sdy_Stop(search->handle, 0);
                }
                playing = 0;
                if (status != 0 && status != 5) {
                    playing = 1;
                }
            } else {
                playing = 0;
            }
            if (!playing) {
                /* Free slot found: set it back to its default values. */
                slot = &self->slots[i];
                slot->handle = 0;
                slot->used = 0;
                slot->paused = 0;
                slot->volume = 1.0f;
                slot->pitch = 1.0f;
                slot->category = 0;
                slot->mode13 = 0;
                slot->isVoice = 0;
                goto found;
            }
        }
        slot = NULL;
        found:
        /* Prepare the sound in the slot that was found. */
        if (slot != NULL) {
            SoundManager_PrepareInSlot(self, slot, soundId, owner, a, b);
        }
    }
}
