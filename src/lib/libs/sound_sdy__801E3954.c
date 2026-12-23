/* lib/libs/sound_sdy__801E3954.c: Sdy_SetListenerNum. Belongs to lib/libs/sound_sdy.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3954 size 0x4C likely: posts command 0x1D plus 0x1E */
#include "wb/libs.h"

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

void Sdy_InitCommand(SdyCmd *cmd);
u32 Sdy_PostCommand(SdyCmd *cmd);
void Sdy_PostCmd1E(s32 flags);

/* Sets how many listeners there are (1 to 4, order 0x1D). Before that it orders to stop the sounds whose id has
 * flag 1. */
void Sdy_SetListenerNum(s32 count) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    Sdy_PostCmd1E(7);
    cmd.type = 0x1D;
    cmd.arg = count;
    Sdy_PostCommand(&cmd);
}
