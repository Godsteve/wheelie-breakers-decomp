/* game/race1/system_sound_manager__8005BF6C.c: SoundManager_UpdateEngineSounds. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005BF6C size 0x1AD8 tested: engine sound volume and pitch for eight bikes | live: off: pitch frozen, used flags stay */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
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
    void *handle; /* 0x4 */
    s32 soundId; /* 0x8 */
    s32 nextSoundId; /* 0xC */
    f32 volume; /* 0x10 */
    f32 pitch; /* 0x14 */
    s32 fxSend; /* 0x18 */
    VEC3 pos; /* 0x1C */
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
    s32 i;
    SoundSlot *search;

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
    s32 i = 0;
    s32 kind = 0;

    for (; soundId >= lbl_8024EC38[i].first; i++) {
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
extern const f32 lbl_803B2FA8; /* default volume 1.0 */
void SoundManager_Play3DInSlot(SoundManagerEx *self, SoundSlot *slot, u32 soundId, void **owner, s32 always, s32 loop, s32 a, f32 x, f32 y, f32 z, f32 volume, f32 pitch);
void Sdy_SetPosition(void *handle, f32 x, f32 y, f32 z);
void Sdy_SetFxSend(void *handle, s32 send);

static inline s32 SoundManager_IsHandlePlaying(SoundManagerEx *self, void **handle) {
    if (SoundManager_IsGroupReady(self)) {
        s32 status = Sdy_IsPlaying(*handle);

        if (status == 5 || status == 0) {
            Sdy_Stop(*handle, 0);
        }
        return status != 0 && status != 5;
    }
    return 0;
}

static inline s32 SoundManager_IsSoundPlaying(SoundManagerEx *self, void **handle) {
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindSlot(self, handle);

        if (slot != NULL) {
            if (SoundManager_IsSlotPlaying(self, slot)) {
                return 1;
            }
            SoundSlot_Clear(slot);
            return 0;
        }
    }
    return 0;
}

static inline void SoundManager_StopInline(SoundManagerEx *self, void **handle) {
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindSlot(self, handle);

        if (slot != NULL) {
            Sdy_Stop(slot->handle, 0);
            SoundSlot_Clear(slot);
        }
    }
}

static inline SoundSlot *SoundManager_FindFreeSlot(SoundManagerEx *self) {
    for (s32 i = 0; i < 96; i++) {
        if (!SoundManager_IsSlotPlaying(self, &self->slots[i])) {
            SoundSlot_Clear(&self->slots[i]);
            return &self->slots[i];
        }
    }
    return NULL;
}

static inline void SoundManager_Play3DInline(SoundManagerEx *self, u32 soundId, const VEC3 *pos, void **owner, f32 volume, f32 pitch) {
    f32 x, y, z;

    z = pos->z;
    y = pos->y;
    x = pos->x;
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindFreeSlot(self);

        if (slot != NULL) {
            SoundManager_Play3DInSlot(self, slot, soundId, owner, 0, 0, 0, x, y, z, volume, pitch);
        }
    }
}

/* FindSlot again, its locals in the other order */
static inline SoundSlot *SoundManager_FindSlotForPos(SoundManagerEx *self, void **handle) {
    SoundSlot *search;
    s32 i;

    for (i = 0, search = self->slots; i < 96; search++, i++) {
        if (*handle == search->handle && search->used) {
            return &self->slots[i];
        }
    }
    return NULL;
}

static inline void SoundManager_SetPositionInline(SoundManagerEx *self, void **handle, f32 x, f32 y, f32 z) {
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindSlotForPos(self, handle);

        if (slot != NULL) {
            if (SoundManager_IsSlotPlaying(self, slot)) {
                Sdy_SetPosition(slot->handle, x, y, z);
            } else {
                SoundSlot_Clear(slot);
            }
        }
    }
}

static inline void SoundManager_SetPositionAt(SoundManagerEx *self, void **handle, const VEC3 *pos) {
    SoundManager_SetPositionInline(self, handle, pos->x, pos->y, pos->z);
}

static inline void SoundManager_SetFxSendInline(SoundManagerEx *self, void **handle, s32 mode) {
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindSlot(self, handle);

        if (slot != NULL) {
            if (SoundManager_IsSlotPlaying(self, slot)) {
                if (slot->mode13 != mode) {
                    u8 fxSends[2] = {1, 2};

                    Sdy_SetFxSend(slot->handle, fxSends[mode]);
                    slot->mode13 = mode;
                }
            } else {
                SoundSlot_Clear(slot);
            }
        }
    }
}

/* plays the engine sounds of the four bikes that are nearest to a listener */
void SoundManager_UpdateEngineSounds(SoundManagerEx *self) {
    EngineSoundEntry *nearest[4] = {NULL, NULL, NULL, NULL};
    f32 sorted[8];
    s32 order[8];
    f32 distance[8];
    s32 i;
    s32 fourth;
    s32 third;
    s32 second;
    s32 first;

    for (i = 0; i < 8; i++) {
        distance[i] = -1.0f;
        sorted[i] = -1.0f;
        order[i] = -1;
    }
    first = -1;
    second = -1;
    third = -1;
    fourth = -1;
    for (i = 0; i < 8; i++) {
        if (self->engineSounds[i].used) {
            VEC3 diff;
            VEC3 pos;

            pos = self->engineSounds[i].pos;

            for (s32 j = 0; j < 4; j++) {
                if (self->engineListeners[j].flag && self->engineListeners[j].active) {
                    diff = pos - self->engineListeners[j].pos;
                    f32 length = Vec3_Length(diff);

                    if (distance[i] < 0.0f || length < distance[i]) {
                        distance[i] = length;
                    }
                }
            }
        }
    }
    for (s16 i = 0; i < 4; i++) {
        if (self->engineListeners[i].flag && self->engineListeners[i].active) {
            self->engineListeners[i].flag = 0;
        }
    }

    s32 n;
    s32 j;
    s32 count = 0;
    for (i = 0; i < 8; i++) {
        if (distance[i] >= 0.0f) {
            sorted[count] = distance[i];
            order[count] = i;
            count++;
        }
    }
    for (n = 0; n < count - 1; n++) {
        for (j = n + 1; j < count; j++) {
            if (sorted[j] < sorted[n]) {
                f32 swapDistance = sorted[n];
                s32 swapNo = order[n];

                sorted[n] = sorted[j];
                order[n] = order[j];
                sorted[j] = swapDistance;
                order[j] = swapNo;
            }
        }
    }
    if (order[0] >= 0) {
        first = order[0];
        nearest[0] = &self->engineSounds[order[0]];
    }
    if (order[1] >= 0) {
        second = order[1];
        nearest[1] = &self->engineSounds[order[1]];
    }
    if (order[2] >= 0) {
        third = order[2];
        nearest[2] = &self->engineSounds[order[2]];
    }
    if (order[3] >= 0) {
        fourth = order[3];
        nearest[3] = &self->engineSounds[order[3]];
    }

    for (i = 0; i < 8; i++) {
        if (self->engineSounds[i].used) {
            if (SoundManager_IsHandlePlaying(self, &self->engineSounds[i].handle)) {
                s32 stop = 1;

                if (i == first) {
                    stop = 0;
                } else if (i == second) {
                    stop = 0;
                } else if (i == third) {
                    stop = 0;
                } else if (i == fourth) {
                    stop = 0;
                }
                if (stop) {
                    SoundManager_StopInline(self, &self->engineSounds[i].handle);
                }
            }
        } else {
            SoundManager_StopInline(self, &self->engineSounds[i].handle);
        }
        self->engineSounds[i].used = 0;
    }

    for (i = 0; i < 4; i++) {
        if (nearest[i] != NULL) {
            if ((u32)nearest[i]->soundId != nearest[i]->nextSoundId || !SoundManager_IsSoundPlaying(self, &nearest[i]->handle)) {
                SoundManager_StopInline(self, &nearest[i]->handle);
                SoundManager_Play3DInline(self, nearest[i]->nextSoundId, &nearest[i]->pos, &nearest[i]->handle, lbl_803B2FA8, 1.0f);
            }
            SoundManager_SetPositionAt(self, &nearest[i]->handle, &nearest[i]->pos);
            SoundManager_SetVolumeInline(self, &nearest[i]->handle, nearest[i]->volume, 0);
            SoundManager_SetPitchInline(self, &nearest[i]->handle, nearest[i]->pitch);
            SoundManager_SetFxSendInline(self, &nearest[i]->handle, nearest[i]->fxSend);
            nearest[i]->soundId = nearest[i]->nextSoundId;
        }
    }
}
}
#pragma cplusplus reset
