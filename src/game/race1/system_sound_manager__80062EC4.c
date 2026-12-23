/* game/race1/system_sound_manager__80062EC4.c: SoundManager_StartLoopSound. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 80062EC4 size 0x27C tested: adds an entry to the loop table | live: injected loop sound next to the listener: starts one looping sound; off: no handle; on: handle again */
#include "wb/race1.h"

s32 Sdy_IsReady(void);
typedef struct LoopSoundEx {
    /* 0x00 */ s32 handle;
    /* 0x04 */ u32 soundId;
    /* 0x08 */ f32 volume;
    /* 0x0C */ f32 pitch;
    /* 0x10 */ RaceVec3 pos;
} LoopSoundEx; /* size 0x1C */
s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
void Sdy_Stop(void *handle, s32 fadeFrames);
void SoundManager_Play3DInSlot(SoundManager *self, SoundSlot *slot, u32 soundId, s32 *owner, s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 volume, f32 pitch);

/* Starts one looping sound of the course at its own position, with its own volume and pitch. loopNo points to
 * the index in the loop sound list. */
void SoundManager_StartLoopSound(SoundManager *self, s32 *loopNo) {
    u32 soundId;
    s32 systemReady;
    s32 groupLoaded;
    s32 status;
    s32 playing;
    s32 i;
    SoundSlot *search;
    SoundSlot *slot;
    LoopSoundEx *loop = &((LoopSoundEx *)self->loopSounds)[*loopNo];
    f32 volume, pitch;
    f32 z, y, x;

    /* Take the values from the list entry. */
    pitch = loop->pitch;
    volume = loop->volume;
    soundId = loop->soundId;
    z = loop->pos.z;
    y = loop->pos.y;
    x = loop->pos.x;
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
        for (i = 0, search = self->slots; i < 96; search++, i++) {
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
        /* Start the sound; the handle is written into the list entry. */
        if (slot != NULL) {
            SoundManager_Play3DInSlot(self, slot, soundId, &loop->handle, 0, 0, 0, x, y, z, volume, pitch);
        }
    }
}
