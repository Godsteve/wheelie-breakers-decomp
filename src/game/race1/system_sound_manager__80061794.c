/* game/race1/system_sound_manager__80061794.c: SoundManager_StartPrepared. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 80061794 size 0x8E8 likely: starts a prepared handle | live: ran only where expected */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"

/* place and direction the sounds are heard from, one for each player */
typedef struct SoundListener {
    VEC3 pos; /* 0x0 in front of the camera */
    VEC3 direction; /* 0xC */
    VEC3 up; /* 0x18 */
    f32 unk24; /* 0x24 */
} SoundListener; /* size 0x28 */
typedef struct LoopSoundEntry {
    s32 handle; /* 0x0 0 = free */
    u8 unk4[0xC];
    VEC3 pos; /* 0x10 */
} LoopSoundEntry; /* size 0x1C */
/* a sound played as a stream */
typedef struct SoundStream {
    void *handle; /* 0x0 */
    u32 soundId; /* 0x4 */
    u8 is3D; /* 0x8 */
    VEC3 pos; /* 0xC */
    s8 priority; /* 0x18 */
    u8 isVoice; /* 0x19 */
} SoundStream; /* size 0x1C */
typedef struct EngineListener {
    u8 flag; /* 0x0 */
    u8 active; /* 0x1 */
    VEC3 pos; /* 0x4 */
} EngineListener; /* size 0x10 */
typedef struct EngineSoundEntry {
    u8 used; /* 0x0 */
    s32 handle; /* 0x4 */
    s32 soundId; /* 0x8 */
    s32 nextSoundId; /* 0xC */
    u8 unk10[0x18];
} EngineSoundEntry; /* size 0x28 */
typedef struct SoundManagerEx {
    SoundSlot slots[96]; /* 0x0 */
    u8 group; /* 0x780 0xFF none */
    u8 systemReady; /* 0x781 */
    u8 groupReady; /* 0x782 */
    f32 categoryVolume[4]; /* 0x784 */
    u8 paused; /* 0x794 */
    u8 unk795; /* 0x795 */
    s32 loopSoundCount; /* 0x798 */
    LoopSoundEntry loopSounds[32]; /* 0x79C */
    u8 unkB1C[0x164];
    s32 voicesPerListener; /* 0xC80 */
    SoundStream streams[4]; /* 0xC84 */
    s32 listenerCount; /* 0xCF4 */
    f32 unkCF8; /* 0xCF8 */
    f32 unkCFC; /* 0xCFC */
    f32 listenerDistance; /* 0xD00 */
    SoundListener listeners[4]; /* 0xD04 */
    EngineListener engineListeners[4]; /* 0xDA4 */
    EngineSoundEntry engineSounds[8]; /* 0xDE4 */
} SoundManagerEx; /* size 0xF24 */
/* number range of the voices */
typedef struct SoundVoiceRange {
    s32 kind; /* 0x0 */
    u32 first; /* 0x4 */
    u32 last; /* 0x8 */
} SoundVoiceRange; /* size 0xC */
extern "C" {
extern const SoundVoiceRange lbl_8024EC38[];
s32 Sdy_IsReady(void);
void Sdy_StartHeld(void *handle);
s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
void Sdy_Stop(void *handle, s32 fadeFrames);
void Sdy_SetVolume(void *handle, s32 frames, f32 volume);
void Sdy_SetPitch(void *handle, f32 pitch);
s32 Sdy_GetSoundIdType(u32 soundId);
s32 Sdy_CheckSoundIdClass(u32 soundId);
u8 Sdy_GetPriority(u32 soundId, s32 loop, s32 is3D);

/* small functions of SoundManager that were built into their callers */
static inline s32 SoundManager_IsSystemReady(SoundManagerEx *self) {
    if (self->systemReady == 0) {
        if (Sdy_IsReady() == 0) {
            return 0;
        }
        self->systemReady = 1;
    }
    return 1;
}

static inline s32 SoundManager_IsGroupReady(SoundManagerEx *self) {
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

static inline SoundSlot *SoundManager_FindSlot(SoundManagerEx *self, void **handle) {
    for (s32 i = 0; i < 96; i++) {
        if (*handle == self->slots[i].handle && self->slots[i].used) {
            return &self->slots[i];
        }
    }
    return NULL;
}

static inline void SoundSlot_Clear(SoundSlot *slot) {
    slot->handle = 0;
    slot->used = 0;
    slot->paused = 0;
    slot->volume = 1.0f;
    slot->pitch = 1.0f;
    slot->category = 0;
    slot->mode13 = 0;
    slot->isVoice = 0;
}

static inline s32 SoundManager_IsSlotPlaying(SoundManagerEx *self, SoundSlot *slot) {
    if (SoundManager_IsGroupReady(self)) {
        s32 status = Sdy_IsPlaying(slot->handle);

        if (status == 5 || status == 0) {
            Sdy_Stop(slot->handle, 0);
        }
        return status != 0 && status != 5;
    }
    return 0;
}

static inline f32 ClampVolume(f32 volume) {
    if (volume > 1.0f) {
        return 1.0f;
    }
    if (volume < 0.0f) {
        return 0.0f;
    }
    return volume;
}

static inline void SoundManager_SetVolumeInline(SoundManagerEx *self, void **handle, f32 volume, s32 frames) {
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindSlot(self, handle);

        if (slot != NULL) {
            volume = ClampVolume(volume);
            if (SoundManager_IsSlotPlaying(self, slot)) {
                if (slot->volume >= 0.0f) {
                    Sdy_SetVolume(slot->handle, frames, self->categoryVolume[0] * volume);
                    slot->volume = volume;
                }
            } else {
                SoundSlot_Clear(slot);
            }
        }
    }
}

static inline void SoundManager_SetPitchInline(SoundManagerEx *self, void **handle, f32 pitch) {
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindSlot(self, handle);

        if (slot != NULL) {
            if (pitch < 0.0f) {
                pitch = 0.0f;
            }
            if (SoundManager_IsSlotPlaying(self, slot)) {
                Sdy_SetPitch(slot->handle, pitch);
                slot->pitch = pitch;
            } else {
                SoundSlot_Clear(slot);
            }
        }
    }
}

/* 0 free, 1 loading, 2 prepared, 3 playing; a finished slot is given back */
static inline s32 GetSlotStatus(SoundSlot *slot) {
    s32 status;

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
            SoundSlot_Clear(slot);
            break;
    }
    return status;
}

/* a voice ends the other voices of the same speaker */
static inline void StopSameVoice(SoundManagerEx *self, SoundSlot *slot) {
    s32 i;

    if ((slot->isVoice == 0x10 || self->unk795) && slot->category == 5) {
        for (i = 0; i < 96; i++) {
            SoundSlot *other = &self->slots[i];

            if (other->used && slot->isVoice == other->isVoice && slot->handle != other->handle) {
                Sdy_Stop(other->handle, 0);
                SoundSlot_Clear(other);
            }
        }
    }
}

static inline void SoundManager_StartSlot(SoundManagerEx *self, SoundSlot *slot, f32 volume, f32 pitch) {
    StopSameVoice(self, slot);
    Sdy_StartHeld(slot->handle);
    SoundManager_SetVolumeInline(self, &slot->handle, volume, 0);
    SoundManager_SetPitchInline(self, &slot->handle, pitch);
}

/* plays a sound that SoundManager_Prepare has loaded */
void SoundManager_StartPrepared(SoundManagerEx *self, void **handle, f32 volume, f32 pitch) {
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindSlot(self, handle);

        if (slot != NULL && GetSlotStatus(slot) == 2) {
            SoundManager_StartSlot(self, slot, volume, pitch);
        }
    }
}
}
#pragma cplusplus reset
