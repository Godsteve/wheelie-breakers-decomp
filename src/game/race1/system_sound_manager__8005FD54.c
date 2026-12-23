/* game/race1/system_sound_manager__8005FD54.c: SoundManager_AllocStreamPlayer. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005FD54 size 0xE90 tested: picks one of four stream players by priority | live: forced 3: music is in stream player 3 */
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

s32 SoundManager_AllocStreamPlayer(SoundManagerEx *self, SoundSlot *slot, u32 soundId, s32 is3D, s32 loop);
s8 Sdy_CanPlay(u32 soundId, s32 loop, s32 is3D);
s8 Sdy_IsStopRequested(void *handle);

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

static inline void SoundManager_StopInline(SoundManagerEx *self, void **handle, s32 fadeFrames) {
    if (SoundManager_IsGroupReady(self)) {
        SoundSlot *slot = SoundManager_FindSlot(self, handle);

        if (slot != NULL) {
            Sdy_Stop(slot->handle, fadeFrames);
            SoundSlot_Clear(slot);
        }
    }
}

/* finds one of the 4 stream players for the sound and returns its number. Another sound is stopped when all are
   taken or when Sdy_CanPlay returns 1. -1: the sound needs no stream, -2: it can not be played */
s32 SoundManager_AllocStreamPlayer(SoundManagerEx *self, SoundSlot *slot, u32 soundId, s32 is3D, s32 loop) {
    u8 priorities[4];
    u8 playing[4];
    u8 replaceable[4];
    bool stopping[4];

    if (slot->category != 5 || slot->isVoice == 0x10) {
        return -1;
    }

    s32 looped = loop != 0;
    s32 placed = is3D != 0;
    s32 canPlay = Sdy_CanPlay(soundId, looped, placed);
    if (canPlay == -1) {
        return -2;
    }

    s32 playingCount = 0;
    s32 playerNo = -2;
    s32 stopNo = -1;
    u8 priority = Sdy_GetPriority(soundId, looped, placed);

    for (s32 i = 0; i < 4; i++) {
        if (SoundManager_IsHandlePlaying(self, &self->streams[i].handle)) {
            priorities[i] = self->streams[i].priority;
            playing[i] = 1;
            playingCount++;
            replaceable[i] = 0;
        } else {
            if (playerNo < 0) {
                playerNo = i;
            }
            priorities[i] = 0xFF;
            playing[i] = 0;
            replaceable[i] = 1;
        }
        stopping[i] = Sdy_IsStopRequested(self->streams[i].handle) == 1;
    }

    /* a sound can be replaced when it has the greatest priority number and the new sound has no greater one */
    for (s32 i = 0; i < 4; i++) {
        if (playing[i] && self->streams[i].isVoice != 0x10 && !stopping[i] && priority < priorities[i]) {
            priority = priorities[i];
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (playing[i] && self->streams[i].isVoice != 0x10 && !stopping[i] && priority <= priorities[i]) {
            replaceable[i] = 1;
        }
    }
    u8 stoppingPriority = 0;
    for (s32 i = 0; i < 4; i++) {
        if (playing[i] && self->streams[i].isVoice != 0x10 && stopping[i] && stoppingPriority < priorities[i]) {
            stoppingPriority = priorities[i];
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (playing[i] && self->streams[i].isVoice != 0x10 && stopping[i] && stoppingPriority <= priorities[i]) {
            replaceable[i] = 1;
        }
    }

    if (canPlay == 1) {
        s32 i;
        s32 count = 0;

        for (i = 0; i < 4; i++) {
            if (playing[i] && self->streams[i].isVoice != 0x10 && !stopping[i] && replaceable[i]) {
                stopNo = i;
                count++;
            }
        }
        if (stopNo >= 0 && count > 1) {
            stopNo = -1;
        }
        if (stopNo < 0) {
            /* the one farthest away from a listener */
            f32 farthest = 0.0f;
            s32 listenerCount = self->listenerCount;

            for (i = 0; i < 4; i++) {
                if (playing[i] && self->streams[i].is3D && self->streams[i].isVoice != 0x10 && !stopping[i] && replaceable[i]) {
                    for (s32 j = 0; j < listenerCount; j++) {
                        f32 distance = Vec3_Length(self->streams[i].pos - self->listeners[j].pos);

                        if (farthest < distance) {
                            farthest = distance;
                            stopNo = i;
                        }
                    }
                }
            }
        }
        if (stopNo < 0) {
            for (s32 i = 0; i < 4; i++) {
                if (playing[i] && self->streams[i].isVoice != 0x10 && !stopping[i] && replaceable[i]) {
                    stopNo = i;
                    break;
                }
            }
        }
        if (stopNo < 0) {
            return -2;
        }
    }

    if (playingCount >= 4) {
        s32 oldNo = -1;

        for (s32 i = 0; i < 4; i++) {
            if (self->streams[i].isVoice != 0x10 && stopping[i] && replaceable[i]) {
                oldNo = i;
                break;
            }
        }
        if (oldNo < 0) {
            for (s32 i = 0; i < 4; i++) {
                if (self->streams[i].isVoice != 0x10 && stopping[i]) {
                    oldNo = i;
                    break;
                }
            }
        }
        if (oldNo < 0) {
            if (stopNo >= 0) {
                SoundManager_StopInline(self, &self->streams[stopNo].handle, 0);
                playerNo = stopNo;
                stopNo = -1;
            }
        } else {
            SoundManager_StopInline(self, &self->streams[oldNo].handle, 0);
            playerNo = oldNo;
        }
    }
    if (stopNo >= 0) {
        SoundManager_StopInline(self, &self->streams[stopNo].handle, 50);
    }
    return playerNo;
}
}
#pragma cplusplus reset
