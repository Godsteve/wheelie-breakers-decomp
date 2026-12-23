/* lib/libs/sound_sdy_3d__801E4134.c: Sdy_PostCmd7. Belongs to lib/libs/sound_sdy_3d.c, kept apart because its declarations differ from its neighbours'. */
/* 801E4134 size 0x34 guess: posts command 7 */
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

/* Orders the sound driver to shut down its 3D sound part (order 7). */
void Sdy_PostCmd7(void) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    cmd.type = 7;
    Sdy_PostCommand(&cmd);
}
