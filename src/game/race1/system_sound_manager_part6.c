/* game/race1/system_sound_manager_part6.c  0x80060BE4-0x8006108C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
s32 Sdy_IsReady(void);
void Sdy_Stop(void *handle, s32 fadeFrames);
void SoundManager_Play(SoundManager *self, u32 soundId, s32 *owner, s32 a, s32 b, f32 volume, f32 pitch);
void SoundManager_Play3D(SoundManager *self, u32 soundId, RaceVec3 *pos, s32 *owner, s32 a, s32 b, s32 c, f32 volume, f32 pitch);
void SoundManager_Play3DInSlot(SoundManager *self, SoundSlot *slot, u32 soundId, s32 *owner, s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 volume, f32 pitch);
void SoundManager_PlayInSlot(SoundManager *self, SoundSlot *slot, u32 soundId, s32 *owner, s32 a, s32 b, f32 volume, f32 pitch);

/* 80060BE4 size 0x22C likely: id, handle pointer, volume and pitch; 105 callers | live: ran only where expected */
/* Plays a sound without a position in the first free slot. owner is where the caller keeps its handle; a and b
 * are passed on to SoundManager_PlayInSlot. When all 96 slots are busy nothing is played. */
void SoundManager_Play(SoundManager *self, u32 soundId, s32 *owner, s32 a, s32 b, f32 volume, f32 pitch) {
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
        /* Start the sound in the slot that was found. */
        if (slot != NULL) {
            SoundManager_PlayInSlot(self, slot, soundId, owner, a, b, volume, pitch);
        }
    }
}

/* 80060E10 size 0x27C likely: same with a position | live: ran only where expected */
/* Plays a sound at a position in the world, in the first free slot. owner is where the caller keeps its handle;
 * a, b and c are passed on to SoundManager_Play3DInSlot. When all 96 slots are busy nothing is played. */
void SoundManager_Play3D(SoundManager *self, u32 soundId, RaceVec3 *pos, s32 *owner, s32 a, s32 b, s32 c, f32 volume, f32 pitch) {
    s32 systemReady;
    s32 groupLoaded;
    s32 status;
    s32 playing;
    s32 i;
    SoundSlot *search;
    SoundSlot *slot;
    f32 x, y, z;

    z = pos->z;
    y = pos->y;
    x = pos->x;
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
        /* Start the sound in the slot that was found. */
        if (slot != NULL) {
            SoundManager_Play3DInSlot(self, slot, soundId, owner, a, b, c, x, y, z, volume, pitch);
        }
    }
}
