/* lib/libs/sound_sdy__801E3340.c: Sdy_Play3DEx. Belongs to lib/libs/sound_sdy.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3340 size 0xB4 likely: posts command 3 with extra args */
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

/* Plays a sound at a place in the 3D world. auxLevel tells whether the sound is a loop (1) or not (0); it is
 * only used to compare priorities. Returns a handle for later orders, or -1 when the order was refused. */
u32 Sdy_Play3DEx(u32 soundId, s32 fadeFrames, u8 auxLevel, f32 x, f32 y, f32 z) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    /* order 3 = play at a position */
    cmd.type = 3;
    cmd.soundId = soundId;
    cmd.arg = fadeFrames;
    cmd.volume = 1.0f;
    cmd.position.x = x;
    cmd.position.y = y;
    cmd.position.z = z;
    cmd.auxLevel = auxLevel;
    return Sdy_PostCommand(&cmd);
}
