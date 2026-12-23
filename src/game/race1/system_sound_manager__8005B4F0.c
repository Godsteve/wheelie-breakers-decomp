/* game/race1/system_sound_manager__8005B4F0.c: SoundManager_Init. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005B4F0 size 0x478 proven: opens sd_data/sd_us and clears all slots */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"
typedef struct SdyConfig {
    u8 unk0[0x8];
    const char *dataPath; /* 0x8 */
    void *(*alloc)(u32 size); /* 0xC */
    void *(*allocAligned)(u32 size, s32 align); /* 0x10 */
    void (*free)(void *memory); /* 0x14 */
} SdyConfig; /* size at least 0x18 */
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
    u8 started; /* 0x8 */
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
inline VEC3 &Zero(VEC3 &v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    return v;
}
extern "C" {
extern const char sSoundDataPath[];
void Sdy_SetDefaultConfig(SdyConfig *config);
void Sdy_Init(SdyConfig *config);
void *SoundManager_Alloc(u32 size);
void *SoundManager_AllocAligned(u32 size, s32 align);
void SoundManager_Free(void *memory);
void SoundManager_ClearSoundAreas(SoundManagerEx *self);

/* starts the sound library and empties all lists */
void SoundManager_Init(SoundManagerEx *self) {
    SdyConfig config;

    Sdy_SetDefaultConfig(&config);
    config.dataPath = sSoundDataPath;
    config.alloc = SoundManager_Alloc;
    config.allocAligned = SoundManager_AllocAligned;
    config.free = SoundManager_Free;
    Sdy_Init(&config);

    self->group = 0xFF;
    self->systemReady = 0;
    self->groupReady = 0;
    for (s32 i = 0; i < 96; i++) {
        self->slots[i].handle = NULL;
        self->slots[i].used = 0;
        self->slots[i].paused = 0;
        self->slots[i].volume = 1.0f;
        self->slots[i].pitch = 1.0f;
        self->slots[i].category = 0;
        self->slots[i].mode13 = 0;
        self->slots[i].isVoice = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        self->categoryVolume[i] = 1.0f;
    }
    self->paused = 0;
    self->unk795 = 1;
    self->unkCFC = 75.0f;
    self->unkCF8 = self->unkCFC;
    self->listenerDistance = self->unkCF8 / 4.0f;
    self->loopSoundCount = 0;
    for (s32 i = 0; i < 32; i++) {
        self->loopSounds[i].handle = 0;
        self->loopSounds[i].pos.x = self->loopSounds[i].pos.y = self->loopSounds[i].pos.z = 0.0f;
    }
    SoundManager_ClearSoundAreas(self);
    for (s32 i = 0; i < 4; i++) {
        self->streams[i].handle = NULL;
        self->streams[i].soundId = 0xFFFF;
        self->streams[i].started = 0;
        self->streams[i].pos.x = self->streams[i].pos.y = self->streams[i].pos.z = 0.0f;
        self->streams[i].priority = 0;
        self->streams[i].isVoice = 0;
    }
    self->voicesPerListener = 2;
    for (s32 i = 0; i < 4; i++) {
        self->engineListeners[i].flag = 0;
        self->engineListeners[i].active = 1;
    }
    for (s32 i = 0; i < 8; i++) {
        self->engineSounds[i].used = 0;
        self->engineSounds[i].handle = 0;
        self->engineSounds[i].soundId = 0xFFFF;
        self->engineSounds[i].nextSoundId = 0xFFFF;
    }
    self->listenerCount = 1;
    for (s32 i = 0; i < 4; i++) {
        self->listeners[i].pos.x = self->listeners[i].pos.y = self->listeners[i].pos.z = 0.0f;
        self->listeners[i].direction = Zero(self->listeners[i].up);
        self->listeners[i].direction.z = 1.0f;
        self->listeners[i].up.y = 1.0f;
        self->listeners[i].unk24 = 50.0f;
    }
}
}
#pragma cplusplus reset
