/* lib/libs/sound_sdy_3d__801E3E10.c: Sdy_AcceptSetPosition. Belongs to lib/libs/sound_sdy_3d.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3E10 size 0x94 likely: case 0xD of accept table */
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

/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the plain fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;            /* 1 new, 2 started, 3 and 4 playing, 5 failed */
    /* 0x10 */ volatile s32 arg;
    /* 0x14 */ volatile f32 volume;
    /* 0x18 */ volatile u8 category;
    /* 0x1C */ struct NwBasicSound *sound; /* nw4r SoundHandle */
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

SdyReq *Sdy_GetRequestTable(void);
s32 Sdy_IsInvalidPointer(void *p);
s32 Sdy_FindFreeRequest(void);

/* Sound thread: turns the order "move a 3D sound" into an entry of the request table. Returns 0, or -1 when
 * there is no order or no free entry. */
s32 Sdy_AcceptSetPosition(SdyCmd *cmd) {
    SdyReq *table;
    s32 i;
    if (Sdy_IsInvalidPointer(cmd) == -1) {
        return -1;
    }
    i = Sdy_FindFreeRequest();
    if (i == -1) {
        return -1;
    }
    table = Sdy_GetRequestTable();
    table[i].type = cmd->type;
    table[i].position.x = cmd->position.x;
    table[i].position.y = cmd->position.y;
    table[i].position.z = cmd->position.z;
    table[i].handle = cmd->handle;
    return 0;
}
