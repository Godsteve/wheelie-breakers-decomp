/* lib/libs/sound_sdy_main__801E5970.c: __sinit_sdy_main_cpp. Belongs to lib/libs/sound_sdy_main.c, kept apart because its declarations differ from its neighbours'. */
/* 801E5970 size 0x20 proven: listed in the .ctors table at 80243414; static initialiser */
#include "wb/libs.h"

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

extern SdyCmd Sdy_CommandRing[0x100];
void *fn_801E4B5C(void *cmd); /* SdyCmd constructor */

/* Start-up code of the file: runs the constructor of all 256 orders of the ring. */
void __sinit_sdy_main_cpp(void) {
    __construct_array(Sdy_CommandRing, fn_801E4B5C, NULL, sizeof(SdyCmd), 0x100);
}
