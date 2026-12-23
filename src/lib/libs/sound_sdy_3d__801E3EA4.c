/* lib/libs/sound_sdy_3d__801E3EA4.c: Sdy_ExecSetPosition. Belongs to lib/libs/sound_sdy_3d.c, kept apart because its declarations differ from its neighbours'. */
/* 801E3EA4 size 0xEC likely: case 0xD of execute table */
#include "wb/libs.h"

typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the plain fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;            /* 1 new, 2 started, 3 and 4 playing, 5 failed */
    /* 0x10 */ volatile s32 arg;
    /* 0x14 */ volatile f32 volume;
    /* 0x18 */ volatile u8 idClass;
    /* 0x1C */ struct NwBasicSound *sound; /* nw4r SoundHandle */
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

SdyReq *Sdy_GetRequestTable(void);
void Sdy_Lock(void);
void Sdy_Unlock(void);

/* Sound thread: moves a 3D sound to a new place. self is the request with the handle and the new place. Returns
 * 0, or -1 when no such sound is active. */
s32 Sdy_ExecSetPosition(SdyReq *self) {
    SdyReq *table = Sdy_GetRequestTable();
    s32 i;
    for (i = 0; i < 0x100; i++) {
        /* only 3D sounds (types 3 and 0x10) that play (4), are being prepared (2) or are ready (3) */
        if (self->handle == table[i].handle && (table[i].type == 3 || table[i].type == 0x10) &&
            (table[i].state == 4 || table[i].state == 2 || table[i].state == 3)) {
            table[i].position.x = self->position.x;
            table[i].position.y = self->position.y;
            table[i].position.z = self->position.z;
            Sdy_Lock();
            SetPosition__Q34nw4r3snd12Sound3DActorFRCQ34nw4r4math4VEC3(table[i].actor, &table[i].position);
            Sdy_Unlock();
            return 0;
        }
    }
    return -1;
}
