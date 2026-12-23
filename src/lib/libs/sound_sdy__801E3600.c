/* lib/libs/sound_sdy__801E3600.c: Sdy_SetPosition. Belongs to lib/libs/sound_sdy.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3600 size 0x74 likely: posts command 0xD with vec3 */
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

/* Moves a sound that plays in the 3D world to a new place (order 0xD). */
void Sdy_SetPosition(u32 handle, f32 x, f32 y, f32 z) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    cmd.type = 0xD;
    cmd.handle = handle;
    cmd.position.x = x;
    cmd.position.y = y;
    cmd.position.z = z;
    Sdy_PostCommand(&cmd);
}
