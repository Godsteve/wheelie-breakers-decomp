/* lib/libs/sound_sdy_effect_3__801E73EC.c: Sdy_SetAuxLevel. Belongs to lib/libs/sound_sdy_effect_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801E73EC size 0x20 likely: writes 803404F8 */
#include "wb/libs.h"

typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

typedef struct SoundHandle {
    struct NwBasicSound *sound;
} SoundHandle;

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
    /* 0x1C */ SoundHandle sound;
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

extern f32 Sdy_AuxLevels[3];

/* Stores the send level (volume) for the effect channel arg. It is used by sounds that start later. Always
 * returns 0. */
s32 Sdy_SetAuxLevel(SdyReq *req) {
    Sdy_AuxLevels[req->arg] = req->volume;
    return 0;
}
