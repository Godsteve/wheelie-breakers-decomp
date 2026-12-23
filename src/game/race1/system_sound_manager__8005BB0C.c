/* game/race1/system_sound_manager__8005BB0C.c: SoundManager_UpdateDistanceSounds. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005BB0C size 0x420 likely: volume of area sounds by listener distance | live: ran only where expected */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

/* ear of one player */
typedef struct SoundListener {
    RaceVec3 pos; /* 0x0 */
    RaceVec3 dir; /* 0xC */
    RaceVec3 up; /* 0x18 */
    f32 range; /* 0x24 */
} SoundListener; /* size 0x28 */
typedef struct LoopSoundEx {
    s32 handle; /* 0x0 */
    u32 soundId; /* 0x4 */
    f32 volume; /* 0x8 */
    f32 pitch; /* 0xC */
    RaceVec3 pos; /* 0x10 */
} LoopSoundEx; /* size 0x1C */
/* place where a surrounding sound is heard */
typedef struct SoundAreaDef {
    u32 soundId; /* 0x0 */
    s32 unk4; /* 0x4 */
    f32 minVolume; /* 0x8 volume outside of the area */
    f32 fadeFrames; /* 0xC */
} SoundAreaDef; /* size not known, at least 0x4C */
typedef struct SoundAreaSet {
    void *handle; /* 0x0 */
    u8 active; /* 0x4 */
    f32 fade; /* 0x8 frames inside, up to fadeFrames */
    s32 areaCount; /* 0xC */
    SoundAreaDef *areas[32]; /* 0x10 */
} SoundAreaSet; /* size 0x90 */
typedef struct SoundAreaListener {
    u8 active; /* 0x0 */
    RaceVec3 pos; /* 0x4 */
} SoundAreaListener; /* size 0x10 */
typedef struct SoundManagerEx {
    SoundSlot slots[96]; /* 0x0 */
    u8 unk780[0x18];
    s32 loopSoundCount; /* 0x798 */
    LoopSoundEx loopSounds[32]; /* 0x79C */
    SoundAreaSet areaSets[2]; /* 0xB1C */
    s32 areaListenerCount; /* 0xC3C */
    SoundAreaListener areaListeners[4]; /* 0xC40 */
    u8 unkC80[0x74];
    s32 listenerCount; /* 0xCF4 */
    f32 soundRange; /* 0xCF8 */
    u8 unkCFC[0x8];
    SoundListener listeners[4]; /* 0xD04 */
} SoundManagerEx;

void SoundVec3_ctor(RaceVec3 *self);
void SoundVec3_Sub(RaceVec3 *out, RaceVec3 *a, RaceVec3 *b);
void SoundVec3_Copy(RaceVec3 *self, RaceVec3 *other);
f32 Vec3_Length(RaceVec3 *self);
s32 SoundManager_IsLoopSoundPlaying(SoundManagerEx *self, s32 *index);
void SoundManager_StopLoopSound(SoundManagerEx *self, s32 *index, s32 fadeFrames);
void SoundManager_StartLoopSound(SoundManagerEx *self, s32 *index);
void SoundManager_Play(SoundManagerEx *self, u32 soundId, void *slot, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_Stop(SoundManagerEx *self, void *slot, s32 fadeFrames);
void SoundManager_SetVolume(SoundManagerEx *self, void *slot, f32 volume, s32 frames);
s32 SoundManager_IsHandleSlotPlaying(SoundManagerEx *self, void *slot);
s32 SoundManager_FindSoundArea(SoundManagerEx *self, s32 set);

/* loop sounds run while a listener is near, surrounding sounds fade with the areas that hold a listener */
void SoundManager_UpdateDistanceSounds(SoundManagerEx *self) {
    s32 i;
    f32 volume; /* in the first part the range of the loop sounds */
    f32 fadeFrames;

    if (self->listenerCount > 0) {
        RaceVec3 diff;
        RaceVec3 result;
        RaceVec3 copy;
        s32 index;
        s32 count;
        s32 listenerCount;
        s32 j;

        SoundVec3_ctor(&diff);
        count = self->loopSoundCount;
        listenerCount = self->listenerCount;
        volume = self->soundRange;
        for (index = 0; index < count; index++) {
            if (SoundManager_IsLoopSoundPlaying(self, &index)) {
                s32 tooFar = 1;

                for (j = 0; j < listenerCount; j++) {
                    SoundVec3_Sub(&result, &self->loopSounds[index].pos, &self->listeners[j].pos);
                    SoundVec3_Copy(&diff, &result);
                    copy = diff;
                    if (Vec3_Length(&copy) <= volume) {
                        tooFar = 0;
                        break;
                    }
                }
                if (tooFar) {
                    SoundManager_StopLoopSound(self, &index, 0);
                }
            } else {
                SoundManager_StartLoopSound(self, &index);
            }
        }
    }
    if (self->areaListenerCount > 0) {
        s32 any;

        for (i = 0, any = 0; i < self->areaListenerCount; i++) {
            if (self->areaListeners[i].active) {
                any = 1;
                break;
            }
        }
        if (any) {
            for (i = 0; i < 2; i++) {
                SoundAreaSet *set = &self->areaSets[i];

                if (set->areaCount > 0) {
                    volume = set->areas[0]->minVolume;
                    fadeFrames = set->areas[0]->fadeFrames;

                    if (volume > 0.0f && !set->active) {
                        SoundManager_Play(self, set->areas[0]->soundId, set, 0, 0, volume, 1.0f);
                        set->active = 1;
                    } else {
                        s32 area = SoundManager_FindSoundArea(self, i);

                        if (area >= 0) {
                            if (set->fade < fadeFrames) {
                                if (set->fade < 0.0f) {
                                    set->fade = 0.0f;
                                }
                                set->fade += 1.0f;
                                if (set->fade > fadeFrames) {
                                    set->fade = fadeFrames;
                                }
                                volume += set->fade * (1.0f - volume) / fadeFrames;
                                if (volume > 1.0f) {
                                    volume = 1.0f;
                                } else if (volume < 0.0f) {
                                    volume = 0.0f;
                                }
                                if (!SoundManager_IsHandleSlotPlaying(self, set)) {
                                    SoundManager_Play(self, set->areas[area]->soundId, set, 0, 0, volume, 1.0f);
                                } else {
                                    SoundManager_SetVolume(self, set, volume, 0);
                                }
                            }
                        } else if (set->fade > 0.0f) {
                            set->fade -= 1.0f;
                            if (set->fade <= 0.0f && volume <= 0.0f) {
                                SoundManager_Stop(self, set, 0);
                                set->handle = NULL;
                                set->fade = 0.0f;
                            } else {
                                if (set->fade < 0.0f) {
                                    set->fade = 0.0f;
                                }
                                volume += set->fade * (1.0f - volume) / fadeFrames;
                                if (volume > 1.0f) {
                                    volume = 1.0f;
                                } else if (volume < 0.0f) {
                                    volume = 0.0f;
                                }
                                if (!SoundManager_IsHandleSlotPlaying(self, set)) {
                                    SoundManager_Play(self, set->areas[0]->soundId, set, 0, 0, volume, 1.0f);
                                } else {
                                    SoundManager_SetVolume(self, set, volume, 0);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            for (i = 0; i < 2; i++) {
                SoundAreaSet *set = &self->areaSets[i];

                if (SoundManager_IsHandleSlotPlaying(self, set)) {
                    SoundManager_Stop(self, set, 0);
                    set->handle = NULL;
                    set->fade = 0.0f;
                }
            }
        }
    }
}
