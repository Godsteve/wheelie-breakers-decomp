/* lib/libs/sound_sdy_play_3__801E92BC.c: Sdy_AcceptPlay. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801E92BC size 0x314 likely: case 2 of accept table */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

/* one slot of the ring that carries orders from the game threads to the sound thread; volatile because both use it */
typedef struct SdyCmd { /* size 0x144 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u32 handle;
    /* 0x008 */ volatile u8 playerNo;
    /* 0x00C */ volatile s32 arg;            /* fade frames, group, mode ... depends on type */
    /* 0x010 */ volatile u32 soundId;
    /* 0x014 */ volatile f32 volume;
    /* 0x018 */ volatile char name[0x100];
    /* 0x118 */ SdyVec3 position;
    /* 0x124 */ SdyVec3 target;
    /* 0x130 */ SdyVec3 up;
    /* 0x13C */ volatile s32 extraArg;
    /* 0x140 */ volatile u8 auxLevel;
} SdyCmd;

typedef struct SoundHandle {
    struct NwBasicSound *sound;
} SoundHandle;

typedef struct Sound3DActor { /* size 0x80 */
    u8 unk0[0x80];
} Sound3DActor;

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
    /* 0x20 */ Sound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

u32 Sdy_GetIdNumber(u32 soundId);
extern SdyReq Sdy_RequestTable[0x100];

/* the driver's own small functions, built into their callers in this file */
static inline s32 IsInvalidPointer(void *p) {
    return p == NULL ? -1 : 0;
}
static inline s32 FindFreeRequest(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        if (Sdy_RequestTable[i].type == 0 && Sdy_RequestTable[i].handle == 0) {
            return i;
        }
    }
    return -1;
}
/* 0 = none, 2 = plain sound, 3 = positional sound */
static inline u8 IdRangeClass(u32 soundId) {
    if (soundId >= 0x3A7 && soundId <= 0x500) {
        return 3;
    }
    if (soundId <= 0x3A6) {
        return 2;
    }
    return 0;
}
static inline s32 GetPlayerNo(u32 soundId) {
    u32 number = Sdy_GetIdNumber(soundId);
    if (number >= 0x3A7 && number <= 0x500) {
        return 0;
    }
    return 0xFF;
}
static inline s32 GetSoundIdFlags(u32 soundId) {
    u32 flags = 0;
    u32 number = Sdy_GetIdNumber(soundId);
    if (number >= 0x3A7 && number <= 0x4D3) {
        flags |= 1;
    }
    if (number >= 0xEA && number <= 0x3A6) {
        flags |= 1;
    }
    if (number >= 0x3A7 && number <= 0x4CC) {
        flags |= 0x10;
    }
    if (number >= 0xEA && number <= 0x3A6) {
        flags |= 0x10;
    }
    return flags;
}
static inline s32 GetSoundCategory(u32 soundId) {
    u32 number = Sdy_GetIdNumber(soundId);
    if (number >= 0x4F8 && number <= 0x500) {
        return 4;
    }
    if (number >= 0x3C5 && number <= 0x4F7) {
        return 5;
    }
    if (number <= 0x1D) {
        return 1;
    }
    if ((number >= 0x3A7 && number <= 0x3C4) || (number >= 0x1E && number <= 0x3A6)) {
        return 2;
    }
    return 0xFF;
}

/* Sound thread: turns the order "play a sound" into an entry of the request table. Returns 0, or -1 when there
 * is no order or no free entry. */
s32 Sdy_AcceptPlay(SdyCmd *cmd) {
    SdyReq *req;
    s32 i;
    if (IsInvalidPointer(cmd) == -1) {
        return -1;
    }
    i = FindFreeRequest();
    if (i == -1) {
        return -1;
    }
    req = &Sdy_RequestTable[i];
    /* state 1 = new, still has to be started */
    req->state = 1;
    req->type = cmd->type;
    req->handle = cmd->handle;
    req->soundId = cmd->soundId;
    req->arg = cmd->arg;
    req->volume = cmd->volume;
    /* pan of a plain sound */
    req->position.x = cmd->position.x;
    /* ids up to 0x3A6 have no player number */
    if (IdRangeClass(req->soundId) != 2) {
        req->playerNo = GetPlayerNo(req->soundId);
    }
    req->flags = GetSoundIdFlags(req->soundId);
    req->category = GetSoundCategory(req->soundId);
    req->auxLevel = cmd->auxLevel;
    return 0;
}
