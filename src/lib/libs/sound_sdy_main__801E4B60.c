/* lib/libs/sound_sdy_main__801E4B60.c: Sdy_GetCommandRing. Belongs to lib/libs/sound_sdy_main.c, kept apart because its declarations differ from its neighbours'. */
/* 801E4B60 size 0xC likely: returns command ring state */
#include "wb/libs.h"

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

extern SdyCmd Sdy_CommandRing[0x100];

/* Returns the ring of 256 orders that connects the game with the sound thread. */
SdyCmd *Sdy_GetCommandRing(void) {
    return Sdy_CommandRing;
}
