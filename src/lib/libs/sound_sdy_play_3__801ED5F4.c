/* lib/libs/sound_sdy_play_3__801ED5F4.c: Sdy_ExecPauseAll. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801ED5F4 size 0xF4 likely: case 0x19 of execute table */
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
extern s32 lbl_803B2838;
void nw4r_snd_BasicSound_Pause(struct NwBasicSound *self, s32 pause, s32 frames);

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
static inline void SoundHandle_Pause(SoundHandle *self, s32 pause, s32 frames) {
    if (self->sound != NULL) {
        nw4r_snd_BasicSound_Pause(self->sound, pause, frames);
    }
}
static inline void PauseRequest(SdyReq *req, s32 pause, s32 frames) {
    Sdy_Lock_();
    SoundHandle_Pause(&req->sound, pause != 0, frames);
    Sdy_Unlock_();
}

/* Sound thread: pauses the sounds of categories 5 (part of the sound effects), 1 (music) and 2 (voices), or
 * lets them go on. Category 4 keeps playing. The state is kept for Sdy_ExecFade. Always returns -1. */
s32 Sdy_ExecPauseAll(SdyReq *self) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        SdyReq *req = &Sdy_RequestTable[i];
        if (req->handle != 0 && (req->category == 5 || req->category == 1 || req->category == 2) &&
            (req->state == 4 || req->type == 2 || req->type == 3 || req->type == 0xF || req->type == 0x10)) {
            PauseRequest(req, self->arg, 1);
        }
    }
    lbl_803B2838 = self->arg;
    return -1;
}
