/* lib/libs/sound_sdy_play_3__801EC3EC.c: Sdy_StoreListenerPosition. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801EC3EC size 0x2C guess: sdy play module, call structure */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
#include "wb/nw4r_vec3.h"
extern "C" {
typedef _VEC3 SdyVec3; /* a vector without constructor, for tables */
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

/* nw4r::ut::LinkListNode */
typedef struct LinkListNode {
    /* 0x0 */ struct LinkListNode *next;
    /* 0x4 */ struct LinkListNode *prev;
} LinkListNode;

typedef struct Sound3DListener { /* size 0x64 */
    /* 0x00 */ Mtx34 mtx;
    /* 0x30 */ SdyVec3 position;
    /* 0x3C */ SdyVec3 velocity;
    /* 0x48 */ f32 interiorSize;
    /* 0x4C */ f32 maxVolumeDistance;
    /* 0x50 */ f32 unitDistance;
    /* 0x54 */ s32 userParam;
    /* 0x58 */ u8 unk58[4];
    /* 0x5C */ LinkListNode link;
} Sound3DListener;

/* one of up to four listeners */
typedef struct SdyListener { /* size 0xBC */
    /* 0x00 */ f32 angle;
    /* 0x04 */ SdyVec3 position;
    /* 0x10 */ SdyVec3 up;
    /* 0x1C */ Mtx34 mtx;
    /* 0x4C */ Sound3DListener listener;
    /* 0xB0 */ SdyVec3 velocity;
} SdyListener;

extern SdyListener lbl_8036E930[4];

/* Stores the place of a listener in its record. */
void Sdy_StoreListenerPosition(SdyVec3 *position, s32 listener) {
    SdyVec3 *out = &lbl_8036E930[listener].position;
    f32 x = position->x;
    f32 y = position->y;
    f32 z;

    out->x = x;
    z = position->z;
    out->y = y;
    out->z = z;
}
}
#pragma cplusplus reset
