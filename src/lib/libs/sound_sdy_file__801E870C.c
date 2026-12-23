/* lib/libs/sound_sdy_file__801E870C.c: Sdy_CheckGroupLoading. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E870C size 0x208 guess: sdy archive/file thread, call structure */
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

typedef struct SoundHeap { /* size 0x2C */
    u8 unk0[0x2C];
} SoundHeap;

#define SDY_HEAP_GROUPS 0x7F
/* memory for loaded sound groups, used like a stack */
typedef struct SdyHeap { /* size 0x234 */
    /* 0x000 */ void *memory;
    /* 0x004 */ s32 level;          /* heap state saved before the last load */
    /* 0x008 */ SoundHeap heap;
    /* 0x034 */ s32 groups[SDY_HEAP_GROUPS];   /* loaded groups, -1 = free */
    /* 0x230 */ u32 groupCount;
} SdyHeap;

extern SdyLoadReq lbl_803613B8[0x80]; /* waiting group loads */
extern SdyHeap lbl_80340D6C[1]; /* memory for the loaded groups */
SdyCmd *Sdy_GetCommandRing(void);

/* every group but 0 has no memory to go to: 0xFF */
static inline u8 HeapNoOfGroup(s32 group) {
    switch (group) {
    case 0:
        return 0;
    default:
        return 0xFF;
    }
}
/* 1 = loaded, 0 = not loaded, -1 = no such heap */
static inline s32 IsGroupInHeap(u32 group, u8 heapNo) {
    s32 i;
    if (heapNo > 1) {
        return -1;
    }
    for (i = 0; i < SDY_HEAP_GROUPS; i++) {
        if ((s32)group == lbl_80340D6C[heapNo].groups[i]) {
            return 1;
        }
    }
    return 0;
}

/* Returns the state of a sound group: 0 = not loaded, 3 = loaded, else the state of the waiting order. */
s32 Sdy_CheckGroupLoading(u32 group) {
    SdyCmd *ring = Sdy_GetCommandRing();
    s32 i;
    for (i = 0; i < 0x100; i++) {
        /* the order is still in the ring */
        if (ring[i].type == 1 && group == ring[i].arg) {
            return 1;
        }
    }
    for (i = 0; i < 0x80; i++) {
        /* the file thread knows the order already */
        if (lbl_803613B8[i].type == 1 && group == lbl_803613B8[i].group) {
            return lbl_803613B8[i].state;
        }
    }
    return IsGroupInHeap(group, HeapNoOfGroup(group)) == 1 ? 3 : 0;
}
