/* lib/libs/sound_sdy_play_3__801EB258.c: Sdy_AcceptSetCategoryVolume. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EB258 size 0x180 likely: case 0x13 of accept table */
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
    /* 0x1C */ struct NwBasicSound *sound; /* nw4r SoundHandle */
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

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

/* Sound thread: turns the order "volume of a category" into an entry of the request table. The category travels
 * as playerNo. Returns 0, or -1 when there is no order or no free entry. */
s32 Sdy_AcceptSetCategoryVolume(SdyCmd *cmd) {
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
    req->type = cmd->type;
    req->category = cmd->playerNo;
    req->volume = cmd->volume;
    req->arg = cmd->arg;
    return 0;
}
