/* lib/libs/sound_sdy_play_3__801EBC50.c: Sdy_PostCmd1E. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EBC50 size 0x4C guess: posts command 0x1E */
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

void Sdy_InitCommand(SdyCmd *cmd);
u32 Sdy_PostCommand(SdyCmd *cmd);

/* Orders the sound driver to stop sounds by their flags (order 0x1E), with a fade-out of 1 frame. Only flags =
 * 7 has an effect: it stops all sounds that have flag 1. */
void Sdy_PostCmd1E(s32 flags) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    cmd.type = 0x1E;
    cmd.arg = 1;
    cmd.extraArg = flags;
    Sdy_PostCommand(&cmd);
}
