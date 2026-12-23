/* lib/libs/sound_sdy.c  0x801E3124-0x801E3170. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 Sdy_CheckReady(void);
M2C_UNK Sdy_CreateMainThread();
void Sdy_Init(void);
s32 Sdy_IsReady(void);
void Sdy_SetDefaultConfig(void);
M2C_UNK Sdy_SetupDefaultConfig();

/* 801E3124 size 0x4 guess: tail call to config setup 801E4830 */
void Sdy_SetDefaultConfig(void) {
    Sdy_SetupDefaultConfig();
}

/* 801E3128 size 0x4 likely: tail call to thread creation 801E4850 */
void Sdy_Init(void) {
    Sdy_CreateMainThread();
}

/* 801E312C size 0x40 likely: posts command 0xA then resets main thread state */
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
void Sdy_ResetMain(void);

/* Orders the sound driver to stop all sounds (order 0xA) and then shuts the driver down with Sdy_ResetMain. */
void Sdy_Reset(void) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    cmd.type = 0xA;
    cmd.arg = 0;
    Sdy_PostCommand(&cmd);
    Sdy_ResetMain();
}

/* 801E316C size 0x4 likely: tail call 801E4AD4 */
s32 Sdy_IsReady(void) {
    return Sdy_CheckReady();
}
