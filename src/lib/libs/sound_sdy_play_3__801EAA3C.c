/* lib/libs/sound_sdy_play_3__801EAA3C.c: Sdy_ApplyAuxLevels. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EAA3C size 0x94 likely: sdy play module, call structure */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

typedef struct SoundHandle {
    struct NwBasicSound *sound;
} SoundHandle;

/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the plain fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;            /* 1 new, 2 started, 3 and 4 playing, 5 failed */
    /* 0x10 */ volatile s32 arg;
    /* 0x14 */ volatile f32 volume;
    /* 0x18 */ volatile u8 category;
    /* 0x1C */ SoundHandle sound;
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

extern OSMutex Sdy_Mutex;
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
f32 Sdy_GetAuxLevel(s32 bus);
void nw4r_snd_BasicSound_SetFxSend(struct NwBasicSound *self, s32 bus, f32 send);

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline void SoundHandle_SetFxSend(SoundHandle *self, s32 bus, f32 send) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_SetFxSend(self->sound, bus, send);
    }
}

/* Sets how much of a sound goes to each of the three effect channels, from the stored send levels. */
void Sdy_ApplyAuxLevels(SdyReq *req) {
    Sdy_Lock_();
    SoundHandle_SetFxSend(&req->sound, 0, Sdy_GetAuxLevel(0));
    SoundHandle_SetFxSend(&req->sound, 1, Sdy_GetAuxLevel(1));
    SoundHandle_SetFxSend(&req->sound, 2, Sdy_GetAuxLevel(2));
    Sdy_Unlock_();
}
