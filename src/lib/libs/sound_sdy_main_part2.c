/* lib/libs/sound_sdy_main_part2.c  0x801E4A24-0x801E4B60. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 Sdy_CheckReady(void);
u8 Sdy_GetFileState(void);
u8 Sdy_GetState(void);
void fn_801E4B5C(void);
extern volatile u8 lbl_803B2808;

/* 801E4A24 size 0xB0 guess: called by Sdy_Reset */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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

u32 Sdy_PostCommand(SdyCmd *cmd);
extern volatile u8 lbl_803B2808; /* 1 = driver started */
void Sdy_PostCmd1C(u8 playerNo);
void Sdy_PostCmd7(void);
void Sdy_PostCmd9(void);
void Sdy_PostCmd1B(void);
void Sdy_PostClearEffect(void);
void fn_801E8BC8(void);

/* Sdy_InitCommand of this file, built in */
static inline void InitCommand(SdyCmd *cmd) {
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
        cmd->extraArg = 0;
        cmd->auxLevel = 2;
    }
}

/* Shuts the sound driver down by posting orders in turn: empty the bank heap, end 3D sound, clear the reverb,
 * free the sound archive, clear the reset flag and end the file thread. After this the driver counts as not
 * ready. */
void Sdy_ResetMain(void) {
    SdyCmd cmd;
    Sdy_PostCmd1C(0);
    Sdy_PostCmd7();
    Sdy_PostClearEffect();
    Sdy_PostCmd1B();
    InitCommand(&cmd);
    cmd.type = 8;
    Sdy_PostCommand(&cmd);
    Sdy_PostCmd9();
    fn_801E8BC8();
    lbl_803B2808 = 0;
}
#pragma pop

/* 801E4AD4 size 0x38 likely: sdy driver main thread, call structure */
/* Returns 1 when the sound driver can take orders: the file thread has finished its start and the main part is
 * ready. */
s32 Sdy_CheckReady(void) {
    return Sdy_GetFileState() != 0 ? lbl_803B2808 : 0;
}

/* 801E4B0C size 0x50 guess: reset state query */
#define lbl_803B2808 (*(u8 *)&lbl_803B2808)
u8 Sdy_GetState(void) {
    u8 temp_r3;

    if (Sdy_GetFileState() == 1) {
        return lbl_803B2808;
    }
    temp_r3 = Sdy_GetFileState();
    return ((s32) ~((temp_r3 - 2) | (2 - temp_r3)) >> 0x1F) & 2;
}
#undef lbl_803B2808

/* 801E4B5C size 0x4 none:  */
void fn_801E4B5C(void) {

}
