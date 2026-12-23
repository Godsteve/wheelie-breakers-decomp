/* lib/libs/sound_sdy_play_3__801ED198.c: Sdy_ExecStopCategory. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801ED198 size 0x128 likely: case 0xC of execute table */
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

/* Sound thread: stops all playing sounds of a category, with a fade-out. Category 0 means the sound effects,
 * categories 4 and 5 together. */
void Sdy_ExecStopCategory(SdyReq *self) {
    s32 i;
    s32 isEffects = 0;
    if (self->category == 0) {
        isEffects = 1;
    }
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if ((req->type == 2 || req->type == 3 || req->type == 0xF || req->type == 0x10) && req->handle != 0 && req->state == 4) {
            if (isEffects == 1) {
                if (req->category == 4 || req->category == 5) {
                    StopRequest(req, self->arg);
                }
            } else if (self->category == req->category) {
                StopRequest(req, self->arg);
            }
        }
    }
}
