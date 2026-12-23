/* lib/libs/sound_sdy_play_3__801E9114.c: Sdy_SetListenerMatrix. Belongs to lib/libs/sound_sdy_play_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801E9114 size 0x60 likely: calls Sound3DListener_SetMatrix */
#include "wb/libs.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

typedef struct OSMutex {
    u8 unk0[0x18];
} OSMutex;

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct Sound3DListener { /* size 0x5C */
    /* 0x00 */ Mtx34 mtx;
    /* 0x30 */ SdyVec3 position;
    /* 0x3C */ SdyVec3 velocity;
    /* 0x48 */ f32 interiorSize;
    /* 0x4C */ f32 maxVolumeDistance;
    /* 0x50 */ f32 unitDistance;
    /* 0x54 */ u8 link[8];
} Sound3DListener;

/* one of up to four listeners */
typedef struct SdyListener { /* size 0xBC */
    /* 0x00 */ f32 angle;
    /* 0x04 */ SdyVec3 position;
    /* 0x10 */ SdyVec3 up;
    /* 0x1C */ Mtx34 mtx;
    /* 0x4C */ Sound3DListener listener;
    /* 0xA8 */ u8 unkA8[8];
    /* 0xB0 */ SdyVec3 velocity;
} SdyListener;

extern OSMutex Sdy_Mutex;
void OSLockMutex(OSMutex *mutex);
void OSUnlockMutex(OSMutex *mutex);
extern SdyListener lbl_8036E930[4];
void SetMatrix__Q34nw4r3snd15Sound3DListenerFRCQ34nw4r4math5MTX34(Sound3DListener *self, Mtx34 *mtx);

/* Sdy_Lock and Sdy_Unlock of this file, built in */
static inline void Sdy_Lock_(void) {
    OSLockMutex(&Sdy_Mutex);
}
static inline void Sdy_Unlock_(void) {
    OSUnlockMutex(&Sdy_Mutex);
}

/* Gives the matrix of one listener, made by Sdy_CalcListenerMatrix, to the sound library. */
void Sdy_SetListenerMatrix(s32 listener) {
    Sdy_Lock_();
    SetMatrix__Q34nw4r3snd15Sound3DListenerFRCQ34nw4r4math5MTX34(&lbl_8036E930[listener].listener, &lbl_8036E930[listener].mtx);
    Sdy_Unlock_();
}
