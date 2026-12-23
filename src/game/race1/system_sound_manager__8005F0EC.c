/* game/race1/system_sound_manager__8005F0EC.c: SoundManager_Play3DInSlot. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005F0EC size 0xA28 tested: starts a positioned sound in a chosen slot | live: 45 new handles; off: 1 */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
extern "C" {
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_RotateY(Mtx34 *self, f32 angle);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Mtx34_Inverse(Mtx34 *self);
VEC3 Mtx34_GetTrans(const Mtx34 *self);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *vec);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
}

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
    SoundSlot *search;
    s32 i;

    for (i = 0, search = self->slots; i < 96; search++, i++) {
        if (*handle == search->handle && search->used) {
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

static inline s32 Sound_GetVoiceKind(u32 soundId) {
    s32 kind;
    s32 i;

    for (i = 0, kind = 0; soundId >= lbl_8024EC38[i].first; i++) {
        if (soundId <= lbl_8024EC38[i].last) {
            kind = lbl_8024EC38[i].kind;
            break;
        }
    }
    return kind;
}

static inline s32 Sound_GetCategory(u32 soundId) {
    switch (Sdy_GetSoundIdType(soundId)) {
    case 4:
        return 1;
    case 5:
        return 2;
    case 1:
        return 4;
    case 2:
        return 5;
    default:
        return 0;
    }
}

static inline s32 Sound_GetIdClass(u32 soundId) {
    switch (Sdy_CheckSoundIdClass(soundId)) {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        return 0;
    }
}

static inline void SoundManager_SetSlotKind(SoundSlot *slot, u32 soundId) {
    slot->isVoice = Sound_GetVoiceKind(soundId);
    if (slot->isVoice) {
        slot->category = 5;
    } else {
        slot->category = Sound_GetCategory(soundId);
    }
    slot->unk10[0] = Sound_GetIdClass(soundId);
}

static inline void SoundManager_SetStream(SoundManagerEx *self, s32 streamNo, SoundSlot *slot, void *handle, u32 soundId, f32 x, f32 y, f32 z, s32 loop, s32 is3D) {
    s32 looped = loop ? 1 : 0;

    self->streams[streamNo].handle = handle;
    self->streams[streamNo].soundId = soundId;
    self->streams[streamNo].is3D = is3D;
    self->streams[streamNo].pos.x = x;
    self->streams[streamNo].pos.y = y;
    self->streams[streamNo].pos.z = z;
    self->streams[streamNo].priority = Sdy_GetPriority(soundId, looped, is3D);
    self->streams[streamNo].isVoice = slot->isVoice;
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

static inline void SoundManager_StopVoice(SoundManagerEx *self, s32 voice) {
    if ((voice == 0x10 || self->unk795) && voice != 0) {
        for (s32 i = 0; i < 96; i++) {
            if (self->slots[i].used && voice == self->slots[i].isVoice) {
                Sdy_Stop(self->slots[i].handle, 0);
                SoundSlot_Clear(&self->slots[i]);
            }
        }
    }
}

s32 SoundManager_AllocStreamPlayer(SoundManagerEx *self, SoundSlot *slot, u32 soundId, s32 is3D, s32 loop);
void *Sdy_Play3D(u32 soundId, s32 a, f32 x, f32 y, f32 z);
void *Sdy_Play3DEx(u32 soundId, s32 a, s32 loop, f32 x, f32 y, f32 z);

/* starts a sound with a place in a free slot. always: also when no listener is near */
void SoundManager_Play3DInSlot(SoundManagerEx *self, SoundSlot *slot, u32 soundId, void **owner, s32 always, s32 loop, s32 a, f32 x, f32 y, f32 z, f32 volume, f32 pitch) {
    s32 heard = 0;

    if (!always) {
        s32 count = self->listenerCount;
        VEC3 pos(x, y, z);
        f32 range = Sound_GetCategory(soundId) != 5 ? self->unkCF8 : self->unkCFC;

        for (s32 i = 0; i < count; i++) {
            if (Vec3_Length(pos - self->listeners[i].pos) <= range) {
                heard = 1;
                break;
            }
        }
    } else {
        heard = 1;
    }
    if (!heard) {
        return;
    }
    SoundManager_SetSlotKind(slot, soundId);
    SoundManager_StopVoice(self, slot->isVoice);

    s32 streamNo = SoundManager_AllocStreamPlayer(self, slot, soundId, 1, loop);
    if (streamNo >= -1) {
        void *handle;

        if (slot->category != 5 || slot->isVoice == 0x10) {
            handle = Sdy_Play3D(soundId, a, x, y, z);
        } else if (loop) {
            handle = Sdy_Play3DEx(soundId, a, 1, x, y, z);
        } else {
            handle = Sdy_Play3DEx(soundId, a, 0, x, y, z);
        }
        if ((s32)handle != -1) {
            slot->handle = handle;
            slot->used = 1;
            if (streamNo >= 0 && slot->isVoice != 0x10) {
                SoundManager_SetStream(self, streamNo, slot, handle, soundId, x, y, z, loop, 1);
            }
            SoundManager_SetVolumeInline(self, &slot->handle, volume, 0);
            SoundManager_SetPitchInline(self, &slot->handle, pitch);
            if (owner != NULL) {
                *owner = slot->handle;
            }
        }
    }
}
}
#pragma cplusplus reset
