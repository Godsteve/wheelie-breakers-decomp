/* lib/libs/sound_sdy__801E37B0.c: Sdy_SetCategoryVolume. Belongs to lib/libs/sound_sdy.c, kept apart because its declarations differ from its neighbours'. */
/* 801E37B0 size 0x64 likely: posts command 0x13 */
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

/* Changes the volume of a whole category of sounds (order 0x13) within the given number of frames: 0 = sound
 * effects, 1 = music, 2 = voices. Other numbers are refused. */
void Sdy_SetCategoryVolume(u8 category, s32 frames, f32 volume) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    cmd.type = 0x13;
    cmd.playerNo = category;
    cmd.arg = frames;
    cmd.volume = volume;
    Sdy_PostCommand(&cmd);
}
