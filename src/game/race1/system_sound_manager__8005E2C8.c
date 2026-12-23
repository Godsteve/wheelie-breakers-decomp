/* game/race1/system_sound_manager__8005E2C8.c: SoundManager_SetListenerCount. Belongs to game/race1/system_sound_manager.c, kept apart because its declarations differ from its neighbours'. */
/* 8005E2C8 size 0x258 tested: stores listener count and mode | live: argument and stored count 2 in a two player race */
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
typedef struct SoundManagerEx {
    u8 unk0[0x781];
    u8 systemReady; /* 0x781 */
    u8 unk782[0x16];
    s32 loopSoundCount; /* 0x798 */
    LoopSoundEntry loopSounds[32]; /* 0x79C */
    u8 unkB1C[0x164];
    s32 voicesPerListener; /* 0xC80 */
    u8 unkC84[0x70];
    s32 listenerCount; /* 0xCF4 */
    u8 unkCF8[0x8];
    f32 listenerDistance; /* 0xD00 */
    SoundListener listeners[4]; /* 0xD04 */
} SoundManagerEx;
inline VEC3 &Zero(VEC3 &v) {
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    return v;
}
extern "C" {
s32 Sdy_IsReady(void);
void Sdy_SetListenerNum(s32 count);

static inline s32 SoundManager_IsSystemReady(SoundManagerEx *self) {
    if (self->systemReady == 0) {
        if (Sdy_IsReady() == 0) {
            return 0;
        }
        self->systemReady = 1;
    }
    return 1;
}

/* count: number of players on the screen. Resets the listeners and the sounds that follow a place */
void SoundManager_SetListenerCount(SoundManagerEx *self, s32 count) {
    if (SoundManager_IsSystemReady(self)) {
        s32 voices[4] = {2, 2, 3, 4};

        self->listenerCount = count;
        for (s32 i = 0; i < 4; i++) {
            self->listeners[i].pos.x = self->listeners[i].pos.y = self->listeners[i].pos.z = 0.0f;
            self->listeners[i].direction = Zero(self->listeners[i].up);
            self->listeners[i].direction.z = 1.0f;
            self->listeners[i].up.y = 1.0f;
            self->listeners[i].unk24 = 50.0f;
        }
        Sdy_SetListenerNum(count);
        self->loopSoundCount = 0;
        for (s32 i = 0; i < 32; i++) {
            self->loopSounds[i].handle = 0;
            self->loopSounds[i].pos.x = self->loopSounds[i].pos.y = self->loopSounds[i].pos.z = 0.0f;
        }
        self->voicesPerListener = *(voices + count - 1);
    }
}
}
#pragma cplusplus reset
