/* lib/libs/sound_sdy__801E3674.c: Sdy_SetListener. Belongs to lib/libs/sound_sdy.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3674 size 0xD4 likely: posts command 0xE with vectors */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
#include "wb/nw4r_vec3.h"
extern "C" {
typedef _VEC3 SdyVec3; /* a vector without constructor, for tables */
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

void Sdy_InitCommand(SdyCmd *cmd);
u32 Sdy_PostCommand(SdyCmd *cmd);

/* Sets the place and the direction of one listener (order 0xE). Each player on a split screen can have an own
 * listener. target is a direction, not a place; the driver adds it to position. */
void Sdy_SetListener(s32 listener, SdyVec3 position, SdyVec3 target, SdyVec3 up) {
    SdyCmd cmd;
    Sdy_InitCommand(&cmd);
    cmd.type = 0xE;
    cmd.arg = listener;
    cmd.position = VEC3(position);
    cmd.target = VEC3(target);
    cmd.up = VEC3(up);
    Sdy_PostCommand(&cmd);
}
}
#pragma cplusplus reset
