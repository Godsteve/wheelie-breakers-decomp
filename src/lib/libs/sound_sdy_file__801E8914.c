/* lib/libs/sound_sdy_file__801E8914.c: Sdy_PostCmd1C. Belongs to lib/libs/sound_sdy_file.c, kept apart because its declarations differ from its neighbours'. */
/* 801E8914 size 0x4C guess: posts command 0x1C */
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
void Sdy_PostStopPlayer(u8 playerNo);

/* Stops all sounds of a player and then orders the file thread to empty the heap with the same number (order
 * 0x1C). */
void Sdy_PostCmd1C(u8 playerNo) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    Sdy_PostStopPlayer(playerNo);
    cmd.type = 0x1C;
    cmd.playerNo = playerNo;
    Sdy_PostCommand(&cmd);
}
