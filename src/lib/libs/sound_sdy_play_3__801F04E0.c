/* lib/libs/sound_sdy_play_3__801F04E0.c: Sdy_RequestTable_atexit. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801F04E0 size 0x1C likely: destroys the 0x100 request slots */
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

extern SdyReq Sdy_RequestTable[0x100];
void __destroy_arr(void *array, void *destructor, u32 size, u32 count);
SdyReq *dtor_801E5C80(SdyReq *self, s16 flags);

/* Destroys the 256 entries of the request table when the program ends. */
void Sdy_RequestTable_atexit(void) {
    __destroy_arr(Sdy_RequestTable, dtor_801E5C80, sizeof(SdyReq), 0x100);
}
