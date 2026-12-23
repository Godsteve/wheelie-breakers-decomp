/* game/race1/system_sound_manager__80063368.c: SoundManager_IsLoopSoundPlaying. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 80063368 size 0x2F4 tested: searches the loop table | live: returns 0 while it plays: the sound is started anew every frame (handle 70A to 722 in 24 frames) */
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
s32 Sdy_IsPlaying(void *handle);
void Sdy_Stop(void *handle, s32 fadeFrames);

/* Returns 1 while a looping sound of the course is playing. If it has ended, its slot is freed and 0 is
 * returned. */
s32 SoundManager_IsLoopSoundPlaying(SoundManager *self, const s32 *loopNo) {
    s32 systemReady;
    s32 groupLoaded;
    s32 status;
    s32 playing;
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
                return 1;
            }
            /* The sound has ended: free the slot. */
            slot->handle = 0;
            slot->used = 0;
            slot->paused = 0;
            slot->volume = 1.0f;
            slot->pitch = 1.0f;
            slot->category = 0;
            slot->mode13 = 0;
            slot->isVoice = 0;
            return 0;
        }
    }
    return 0;
}
