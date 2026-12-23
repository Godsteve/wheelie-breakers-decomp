/* lib/libs/sound_sdy_main__801E4FCC.c: Sdy_InitCommand. Belongs to lib/libs/sound_sdy_main.c, kept apart because its declarations differ from its neighbours'. */
/* 801E4FCC size 0x64 likely: clears 0x144 byte command */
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

/* Fills an order with its empty values: type 0, no handle, no sound, and auxLevel 2, which stands for "not
 * said". */
void Sdy_InitCommand(SdyCmd *cmd) {
    if (cmd != NULL) {
        cmd->type = 0;
        cmd->handle = 0;
        cmd->playerNo = 0;
        cmd->arg = 0;
        cmd->soundId = 0;
        cmd->volume = 0.0f;
        cmd->name[0] = 0;
        cmd->position.x = cmd->position.y = cmd->position.z = 0.0f;
        cmd->target.x = cmd->target.y = cmd->target.z = 0.0f;
        cmd->up.x = cmd->up.y = cmd->up.z = 0.0f;
        /* extraArg is only used by order 0x1E, for the flags of the sounds */
        cmd->extraArg = 0;
        cmd->auxLevel = 2;
    }
}
