/* game/race1/system_sound_manager__8005FB14.c: SoundManager_PrepareInSlot. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005FB14 size 0x240 tested: prepares a sound without starting it | live: off: race stays in state 4 waiting for the music */
#include "wb/race1.h"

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
s32 Sdy_IsGroupLoading(u8 group);
s32 Sdy_IsPlaying(void *handle);
void Sdy_Stop(void *handle, s32 fadeFrames);
void Sdy_SetVolume(void *handle, s32 frames, f32 volume);
void Sdy_SetPitch(void *handle, f32 pitch);
s32 Sdy_GetSoundIdType(u32 soundId);
s32 Sdy_CheckSoundIdClass(u32 soundId);
u8 Sdy_GetPriority(u32 soundId, s32 loop, s32 is3D);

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

s32 SoundManager_AllocStreamPlayer(SoundManagerEx *self, SoundSlot *slot, u32 soundId, s32 is3D, s32 loop);
void *Sdy_Hold(u32 soundId, s32 a);
void *Sdy_HoldEx(u32 soundId, s32 a, s32 loop);

/* loads a sound into a slot without starting it */
void SoundManager_PrepareInSlot(SoundManagerEx *self, SoundSlot *slot, u32 soundId, void **owner, s32 loop, s32 a) {
    SoundManager_SetSlotKind(slot, soundId);

    s32 streamNo = SoundManager_AllocStreamPlayer(self, slot, soundId, 0, loop);
    if (streamNo >= -1) {
        void *handle;

        if (slot->category != 5 || slot->isVoice == 0x10) {
            handle = Sdy_Hold(soundId, a);
        } else if (loop) {
            handle = Sdy_HoldEx(soundId, a, 1);
        } else {
            handle = Sdy_HoldEx(soundId, a, 0);
        }
        if ((s32)handle != -1) {
            slot->handle = handle;
            slot->used = 1;
            if (streamNo >= 0 && slot->isVoice != 0x10) {
                SoundManager_SetStream(self, streamNo, slot, handle, soundId, 0.0f, 0.0f, 0.0f, loop, 0);
            }
            *owner = slot->handle;
        }
    }
}
}
#pragma cplusplus reset
