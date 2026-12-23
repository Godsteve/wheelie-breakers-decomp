/* lib/libs/sound_sdy__801E3220.c: Sdy_PlayEx. Belongs to lib/libs/sound_sdy.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3220 size 0x74 likely: posts command 2 with extra args */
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

/* Plays a sound like Sdy_Play. auxLevel tells whether the sound is a loop (1) or not (0); it is only used to
 * compare priorities. Returns a handle for later orders, or -1 when the order was refused. */
u32 Sdy_PlayEx(u32 soundId, s32 fadeFrames, u8 auxLevel) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    /* order 2 = play; position.x holds the pan, 0 is the middle */
    cmd.type = 2;
    cmd.soundId = soundId;
    cmd.arg = fadeFrames;
    cmd.volume = 1.0f;
    cmd.position.x = 0.0f;
    cmd.auxLevel = auxLevel;
    return Sdy_PostCommand(&cmd);
}
