/* game/menu/race_race_camera_replay__801149A0.c: CRaceCameraReplay_IsInBox. Belongs to game/menu/race_race_camera_replay.c, kept apart because its declarations differ from its neighbours'. */
/* 801149A0 size 0x10C proven: point in rotated box a1 */
#include "wb/menu.h"

/* Mersenne twister, the "mt19937ar-cok" form: a new state is made when all numbers are used up */
typedef struct Random {
    u32 state[624];             /* 0x000 */
    s32 left;                   /* 0x9C0 */
    s32 isInitialized;
    u32 *next;                  /* 0x9C8 */
    s32 callCount;
} Random;

typedef struct ReplayCamera ReplayCamera;

typedef struct ReplayBox {
    Vec3f pos;
    Vec3f min;                  /* 0x0C, in the space of the box */
    Vec3f max;                  /* 0x18 */
    Vec3f rot;                  /* 0x24 */
    Vec3f cameraPos;
    u8 unk3C[0xC];
    s32 mode;                   /* 0x48 */
} ReplayBox;

struct ReplayCamera {
    void *vtable;
    void *course;
    void *racer;                /* 0x08 */
    Vec3f eye;                  /* 0x0C */
    Vec3f target;               /* 0x18 */
    u8 unk24[0xC];
    f32 unk30;                  /* 0x30 */
    u8 unk34[0xC];
    f32 unk40;                  /* 0x40 */
    u8 unk44[2];
    u8 unk46;
    u8 unk47[0x31];
    s32 mode;                   /* 0x78 0 animation, other box cameras */
    s32 cameraType;             /* 0x7C 0 fixed, 1 follow, 2 racer, 3 other camera */
    s32 frame;                  /* 0x80 */
    s32 boxIndex;               /* 0x84 */
    u8 isNewBox;                /* 0x88 */
    u8 hasMonster;
    s32 boxCount;               /* 0x8C */
    ReplayBox *boxes;           /* 0x90 */
    u8 unk94[8];
    void *ownerCamera;          /* 0x9C */
    u8 unkA0;
    u8 unkA1;
    Random random;              /* 0xA4 */
};

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

void Mtx34_ctor(Mtx34 *self);
void dtor_8001DA74(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const Vec3f *trans);
void Mtx34_RotateXYZ(Mtx34 *self, const Vec3f *rot);
void Mtx34_Inverse(Mtx34 *self);
void Mtx34_MultVec(Vec3f *out, const Mtx34 *self, const Vec3f *in);

/* Tests whether a point is inside a camera box. Returns 1 if it is, otherwise 0. The point is first moved into
 * the turned space of the box, so that simple limits are enough. */
s32 CRaceCameraReplay_IsInBox(ReplayCamera *self, s32 box, const Vec3f *pos) {
    Mtx34 mtx;
    Vec3f local;
    s32 isInside;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->boxes[box].pos);
    Mtx34_RotateXYZ(&mtx, &self->boxes[box].rot);
    Mtx34_Inverse(&mtx);
    Mtx34_MultVec(&local, &mtx, pos);
    isInside = 1;
    /* compare with the limits on all three axes */
    if (local.x > self->boxes[box].max.x || local.x < self->boxes[box].min.x) {
        isInside = 0;
    }
    if (local.z > self->boxes[box].max.z || local.z < self->boxes[box].min.z) {
        isInside = 0;
    }
    if (local.y > self->boxes[box].max.y || local.y < self->boxes[box].min.y) {
        isInside = 0;
    }
    dtor_8001DA74(&mtx, -1);
    return isInside;
}
