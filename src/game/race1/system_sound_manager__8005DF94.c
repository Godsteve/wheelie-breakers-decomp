/* game/race1/system_sound_manager__8005DF94.c: SoundManager_ResumeAll. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005DF94 size 0x334 tested: clears the pause flag of all 96 slots, optionally keeps slots that were paused alone | live: off: stays 1 after pause */
#include "wb/race1.h"

s32 Sdy_IsReady(void);
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
void Sdy_Stop(void *handle, s32 fadeFrames);
void Sdy_Pause(void *handle, s32 pause);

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

/* Ends the pause of all sounds. With resumeSlots the 96 slots are resumed one by one and slots with their own
 * pause flag stay paused; without it everything is resumed at once and the pause flags are cleared. Slots whose
 * sound has ended are set back to default in both cases. */
void SoundManager_ResumeAll(SoundManager *self, s32 resumeSlots) {
    s32 status;
    s32 playing;
    s32 i;

    if (SoundManager_IsGroupReady(self)) {
        /* Way 1: resume each playing slot separately. */
        if (resumeSlots) {
            for (i = 0; i < 96; i++) {
                if (self->slots[i].used) {
                    if (SoundManager_IsGroupReady(self)) {
                        /* Status 0 and 5 both count as "not playing"; the handle is then stopped to release it. */
                        status = Sdy_IsPlaying(self->slots[i].handle);
                        if (status == 5 || status == 0) {
                            Sdy_Stop(self->slots[i].handle, 0);
                        }
                        playing = 0;
                        if (status != 0 && status != 5) {
                            playing = 1;
                        }
                    } else {
                        playing = 0;
                    }
                    if (playing) {
                        /* A slot that was paused on its own keeps its pause. */
                        if (!self->slots[i].paused) {
                            Sdy_Pause(self->slots[i].handle, 0);
                        }
                    } else {
                        /* The sound has ended: free the slot. */
                        SoundSlot *slot = &self->slots[i];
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
        } else {
            for (i = 0; i < 96; i++) {
                if (self->slots[i].used) {
                    if (SoundManager_IsGroupReady(self)) {
                        status = Sdy_IsPlaying(self->slots[i].handle);
                        if (status == 5 || status == 0) {
                            Sdy_Stop(self->slots[i].handle, 0);
                        }
                        playing = 0;
                        if (status != 0 && status != 5) {
                            playing = 1;
                        }
                    } else {
                        playing = 0;
                    }
                    if (playing) {
                        /* Way 2: clear the slot's own pause flag; the library resumes everything below. */
                        self->slots[i].paused = 0;
                    } else {
                        SoundSlot *slot = &self->slots[i];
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
            Sdy_PauseAll(0);
        }
        self->paused = 0;
    }
}
