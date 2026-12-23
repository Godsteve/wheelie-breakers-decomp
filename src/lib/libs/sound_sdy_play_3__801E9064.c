/* lib/libs/sound_sdy_play_3__801E9064.c: Sdy_CalcListenerMatrix. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801E9064 size 0xB0 likely: C_MTXLookAt */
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
Mtx34 *C_MTXLookAt(Mtx34 *mtx, const VEC3 *eye, const VEC3 *up, const VEC3 *target);

/* Builds the matrix of one listener from its place, the direction it looks to (target) and its up direction.
 * With a direction of length 0 the old matrix stays. */
void Sdy_CalcListenerMatrix(VEC3 position, VEC3 up, VEC3 target, s32 listener) {
    VEC3 at = target + position;
    VEC3 direction(at.x - position.x, at.y - position.y, at.z - position.z);
    if (direction.x != 0.0f || direction.y != 0.0f || direction.z != 0.0f) {
        C_MTXLookAt(&lbl_8036E930[listener].mtx, &position, &up, &at);
    }
}
}
#pragma cplusplus reset
