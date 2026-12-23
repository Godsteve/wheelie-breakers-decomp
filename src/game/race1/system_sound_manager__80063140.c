/* game/race1/system_sound_manager__80063140.c: SoundManager_StopLoopSound. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 80063140 size 0x228 tested: removes an entry from the loop table | live: loop sound moved 5000 away: stops; off: goes on playing */
#include "wb/race1.h"

s32 Sdy_IsReady(void);
typedef struct LoopSoundEx {
    /* 0x00 */ void *handle;
    /* 0x04 */ u32 soundId;
    /* 0x08 */ f32 volume;
    /* 0x0C */ f32 pitch;
    /* 0x10 */ RaceVec3 pos;
} LoopSoundEx; /* size 0x1C */
s32 Sdy_IsGroupLoading(u8 group);
void Sdy_Stop(void *handle, s32 fadeFrames);

/* Stops one looping sound of the course, fading out over fadeFrames. loopNo points to the index in the loop
 * sound list. */
void SoundManager_StopLoopSound(SoundManager *self, const s32 *loopNo, s32 fadeFrames) {
    s32 systemReady;
    s32 groupLoaded;
    s32 i;
    SoundSlot *search;
    SoundSlot *slot;
    LoopSoundEx *loop = &((LoopSoundEx *)self->loopSounds)[*loopNo];

    do {
        /* The sound group must be loaded. The answer is kept in groupReady, so the library is asked only until it says yes. */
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
        /* Find the slot that plays the handle of this loop sound. */
        for (i = 0, search = self->slots; i < 96; search++, i++) {
            if (loop->handle == search->handle && search->used) {
                slot = &self->slots[i];
                goto found;
            }
        }
        slot = NULL;
        found:
        if (slot != NULL) {
            /* Stop it and set the slot back to its default values. */
            Sdy_Stop(slot->handle, fadeFrames);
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
