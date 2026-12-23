/* lib/libs/sound_sdy_play_3__801EAAD0.c: Sdy_CheckPlaying. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EAAD0 size 0x1E8 likely: sdy play module, call structure */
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
SdyCmd *Sdy_GetCommandRing(void);

/* Returns the state of a sound: 0 = unknown or finished, 1 = waiting, 2 = being prepared, 3 = ready to start, 4
 * = playing, 5 = failed. */
s32 Sdy_CheckPlaying(u32 handle) {
    SdyCmd *ring = Sdy_GetCommandRing();
    s32 i;
    for (i = 0; i < 0x100; i++) {
        /* the order is still in the ring */
        if ((ring[i].type == 2 || ring[i].type == 3 || ring[i].type == 0xF || ring[i].type == 0x10) && handle == ring[i].handle) {
            return 1;
        }
    }
    for (i = 0; i < 0x100; i++) {
        /* else the request table knows the state */
        if (handle == Sdy_RequestTable[i].handle && handle != 0) {
            switch (Sdy_RequestTable[i].state) {
            case 4:
                return 4;
            case 0:
                return 0;
            case 5:
                return 5;
            case 1:
                return 1;
            case 2:
                return 2;
            case 3:
                return 3;
            }
        }
    }
    return 0;
}
