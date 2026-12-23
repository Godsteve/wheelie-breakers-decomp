/* lib/libs/sound_sdy_file__801E84BC.c: Sdy_AcceptLoadGroup. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E84BC size 0x134 likely: case 1 of accept table */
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
    /* 0x00C */ volatile u32 arg;            /* fade frames, group, mode ... depends on type */
    /* 0x010 */ volatile u32 soundId;
    /* 0x014 */ volatile f32 volume;
    /* 0x018 */ volatile char name[0x100];
    /* 0x118 */ SdyVec3 position;
    /* 0x124 */ SdyVec3 target;
    /* 0x130 */ SdyVec3 up;
    /* 0x13C */ volatile s32 extraArg;
    /* 0x140 */ volatile u8 auxLevel;
} SdyCmd;

/* order for the thread that loads sound groups */
typedef struct SdyLoadReq { /* size 0x108 */
    /* 0x000 */ volatile u32 type;
    /* 0x004 */ volatile u8 state;
    /* 0x005 */ volatile u8 heapNo;
    /* 0x006 */ volatile u8 group;
    /* 0x007 */ volatile char name[0x101];
} SdyLoadReq;

extern SdyLoadReq lbl_803613B8[0x80]; /* waiting group loads */

/* the driver's own small functions, built into their callers in this file */
static inline s32 IsInvalidPointer(void *p) {
    return p == NULL ? -1 : 0;
}
static inline s32 FindFreeLoadRequest(void) {
    s32 i;
    for (i = 0; i < 0x80; i++) {
        if (lbl_803613B8[i].type == 0) {
            return i;
        }
    }
    return -1;
}
/* every group but 0 has no memory to go to: 0xFF */
static inline u8 HeapNoOfGroup(s32 group) {
    switch (group) {
    case 0:
        return 0;
    default:
        return 0xFF;
    }
}

/* Sound thread: passes the order "load a sound group" on to the file thread. Returns 0, or -1 when there is no
 * order or no free load request. */
s32 Sdy_AcceptLoadGroup(SdyCmd *cmd) {
    SdyLoadReq *req;
    s32 i;
    if (IsInvalidPointer(cmd) == -1) {
        return -1;
    }
    i = FindFreeLoadRequest();
    if (i == -1) {
        return -1;
    }
    req = &lbl_803613B8[i];
    req->type = 1;
    req->state = 1;
    req->heapNo = HeapNoOfGroup((u8)cmd->arg);
    req->group = cmd->arg;
    return 0;
}
