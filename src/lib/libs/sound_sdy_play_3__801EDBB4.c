/* lib/libs/sound_sdy_play_3__801EDBB4.c: Sdy_Exec1E. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EDBB4 size 0xF0 likely: case 0x1E of execute table */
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

extern SdyReq Sdy_RequestTable[0x100];
extern OSMutex Sdy_Mutex;
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
void nw4r_snd_BasicSound_Stop(struct NwBasicSound *self, s32 fadeFrames);

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline void SoundHandle_Stop(SoundHandle *self, s32 fadeFrames) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_Stop(self->sound, fadeFrames);
    }
}
static inline void StopRequest(SdyReq *req, s32 fadeFrames) {
    Sdy_Lock_();
    SoundHandle_Stop(&req->sound, fadeFrames);
    Sdy_Unlock_();
}

/* Sound thread: stops sounds by their flags, with a fade-out of arg frames. Only the value 7 is known: it stops
 * every active sound that has flag 1. Always returns 0. */
s32 Sdy_Exec1E(SdyReq *self) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if ((req->type == 2 || req->type == 0xF || req->type == 0x10 || req->type == 3) && req->handle != 0 &&
            (req->state == 4 || req->state == 2 || req->state == 3)) {
            switch (self->flags) {
            case 7:
                if (req->flags & 1) {
                    StopRequest(req, self->arg);
                }
                break;
            }
        }
    }
    return 0;
}
