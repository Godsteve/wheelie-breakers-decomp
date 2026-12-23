/* lib/libs/sound_sdy__801E3A0C.c: Sdy_ResumeAfterHomeMenu. Belongs to lib/libs/sound_sdy.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3A0C size 0x3C guess: posts command 0x22 arg 0 */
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

/* Lets all sounds go on after Sdy_PauseForHomeMenu and brings the reverb back (order 0x22 with 0). Used when the HOME
 * menu has closed. */
void Sdy_ResumeAfterHomeMenu(void) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    cmd.type = 0x22;
    cmd.arg = 0;
    Sdy_PostCommand(&cmd);
}
