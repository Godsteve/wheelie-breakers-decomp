/* lib/libs/sound_sdy_play_3_part2.c  0x801E9174-0x801E92BC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801E9174 size 0x148 likely: calls Sound3DListener_SetVelocity */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"

struct OSMutex {
    u8 unk0[0x18];
};

struct Sound3DListener { /* size 0x5C */
    /* 0x00 */ _MTX34 mtx;
    /* 0x30 */ _VEC3 position;
    /* 0x3C */ _VEC3 velocity;
    /* 0x48 */ f32 interiorSize;
    /* 0x4C */ f32 maxVolumeDistance;
    /* 0x50 */ f32 unitDistance;
    /* 0x54 */ u8 link[8];
};

/* one of up to four listeners */
struct SdyListener { /* size 0xBC */
    /* 0x00 */ f32 angle;
    /* 0x04 */ VEC3 position;
    /* 0x10 */ _VEC3 up;
    /* 0x1C */ _MTX34 mtx;
    /* 0x4C */ Sound3DListener listener;
    /* 0xA8 */ u8 unkA8[8];
    /* 0xB0 */ _VEC3 velocity;
};

extern "C" {
extern OSMutex Sdy_Mutex;
extern SdyListener lbl_8036E930[4];
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
void nw4r_snd_Sound3DListener_SetVelocity(Sound3DListener *self, const _VEC3 *velocity);

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Lock(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Unlock(void) {
    OSUnlockMutex(&Sdy_Mutex);
}
/* A listener that jumped further than three units since the last picture gets the
   velocity that was set for it. Otherwise the velocity of the sound library is
   kept as the current one.
   Not finished: two loads are in another order, and some float registers differ. */
void Sdy_UpdateListenerVelocity(const VEC3 *position, s32 listener) {
    VEC3 way;
    f32 length;

    /* Distance between the new position and the stored one. */
    way.x = position->x - lbl_8036E930[listener].position.x;
    way.y = position->y - lbl_8036E930[listener].position.y;
    way.z = position->z - lbl_8036E930[listener].position.z;
    length = FSqrt(way.x * way.x + way.y * way.y + way.z * way.z);

    if (length > 3.0f) {
        Lock();
        nw4r_snd_Sound3DListener_SetVelocity(&lbl_8036E930[listener].listener, &lbl_8036E930[listener].velocity);
        Unlock();
    } else {
        Lock();
        lbl_8036E930[listener].velocity.x = lbl_8036E930[listener].listener.velocity.x;
        lbl_8036E930[listener].velocity.y = lbl_8036E930[listener].listener.velocity.y;
        lbl_8036E930[listener].velocity.z = lbl_8036E930[listener].listener.velocity.z;
        Unlock();
    }
}
}
#pragma cplusplus reset
#endif
