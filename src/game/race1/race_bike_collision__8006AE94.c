/* game/race1/race_bike_collision__8006AE94.c: BikeCollider_CalcBounds. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006AE94 size 0x3F8 tested: world min and max of the box, keeps the last one | live: off: bounds frozen */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
#define WB_VEC3_REVERSED
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
struct BikeRay {
    VEC3 start; /* 0x00 */
    VEC3 end; /* 0x0C */
    u32 mask; /* 0x18 */
    s32 ownerId; /* 0x1C */
    VEC3 hitPos; /* 0x20 */
    VEC3 hitNormal; /* 0x2C */
    f32 hitRate; /* 0x38, 1.0 = no hit */
    u32 hitAttr; /* 0x3C */
    u8 isHit; /* 0x40 */
    void *lastVertex; /* 0x44, tried first in the next frame */
}; /* size 0x48 */
struct ColliderPoint {
    VEC3 worldPos; /* 0x00 */
    VEC3 response; /* 0x0C */
    VEC3 slide; /* 0x18 */
    void *partner; /* 0x24 */
    VEC3 localPos; /* 0x28 */
    VEC3 offset; /* 0x34, added to localPos */
    VEC3 impulse; /* 0x40 */
    s32 contactFrames; /* 0x4C */
}; /* size 0x50 */
struct RigidBodyVec;
struct ColliderVec {
    VEC3 offset; /* 0x000 */
    VEC3 size; /* 0x00C */
    u32 pointCount; /* 0x018 */
    f32 defPowCoeff; /* 0x01C */
    f32 dumpCoeff; /* 0x020 */
    f32 fricCoeff; /* 0x024 */
    VEC3 localPoint[10]; /* 0x028 */
    s32 ownerId; /* 0x0A0 */
    RigidBodyVec *body; /* 0x0A4 */
    f32 rate; /* 0x0A8 */
    u32 activePointCount; /* 0x0AC */
    ColliderPoint points[10]; /* 0x0B0 */
    u32 hitMask; /* 0x3D0 */
    f32 hitPower; /* 0x3D4 */
    s32 hitTimer; /* 0x3D8 */
    void *contact[4]; /* 0x3DC */
    s32 contactOwner[4]; /* 0x3EC */
    s32 contactTimer[4]; /* 0x3FC */
    f32 impactPower; /* 0x40C */
    f32 prevImpactPower; /* 0x410 */
    VEC3 push; /* 0x414 */
    RaceMtx prevInvMtx; /* 0x420 */
    RaceMtx invMtx; /* 0x450 */
    RaceMtx mtx; /* 0x480 */
    s32 unk4B0; /* 0x4B0 */
    u8 unk4B4; /* 0x4B4 */
    f32 unk4B8; /* 0x4B8 */
    VEC3 prevMin; /* 0x4BC */
    VEC3 prevMax; /* 0x4C8 */
    VEC3 boundsMin; /* 0x4D4 */
    VEC3 boundsMax; /* 0x4E0 */
    u8 boundsValid; /* 0x4EC */
    u8 pointsValid; /* 0x4ED */
    s32 rayCount; /* 0x4F0 */
    BikeRay *rays; /* 0x4F4 */
    f32 scale; /* 0x4F8 */
    f32 defaultMass; /* 0x4FC, used without a body */
    VEC3 noBodyPush; /* 0x500 */
    u8 unk50C[0x10];
    u8 useTurnRate; /* 0x51C */
    VEC3 turnRate; /* 0x520, weakens the turning part of a hit per axis */
};
VEC3 Mtx34_GetAxisX(const RaceMtx *mtx);
VEC3 Mtx34_GetAxisY(const RaceMtx *mtx);
VEC3 Mtx34_GetAxisZ(const RaceMtx *mtx);
VEC3 Mtx34_GetTrans(const RaceMtx *mtx);

/* box corners that lie farthest down and up along one world axis; x, y and z are that part of the box axes */
#define PICK_CORNERS(part)                                                                                            \
    if (axisX.part > 0.0f) {                                                                                          \
        low.x = boxMin.x;                                                                                             \
        high.x = boxMax.x;                                                                                            \
    } else {                                                                                                          \
        low.x = boxMax.x;                                                                                             \
        high.x = boxMin.x;                                                                                            \
    }                                                                                                                 \
    if (axisY.part > 0.0f) {                                                                                          \
        low.y = boxMin.y;                                                                                             \
        high.y = boxMax.y;                                                                                            \
    } else {                                                                                                          \
        low.y = boxMax.y;                                                                                             \
        high.y = boxMin.y;                                                                                            \
    }                                                                                                                 \
    if (axisZ.part > 0.0f) {                                                                                          \
        low.z = boxMin.z;                                                                                             \
        high.z = boxMax.z;                                                                                            \
    } else {                                                                                                          \
        low.z = boxMax.z;                                                                                             \
        high.z = boxMin.z;                                                                                            \
    }                                                                                                                 \
    self->boundsMin.part = trans.part + (axisX.part * low.x + axisY.part * low.y + axisZ.part * low.z);               \
    self->boundsMax.part = trans.part + (axisX.part * high.x + axisY.part * high.y + axisZ.part * high.z)

/* world bounds of the turned box; the last ones are kept, and the first time they are the same */
void BikeCollider_CalcBounds(ColliderVec *self) {
    if (self->boundsValid) {
        self->prevMin = self->boundsMin;
        self->prevMax = self->boundsMax;
    }
    VEC3 boxMin = self->offset - self->size;
    VEC3 boxMax = self->offset + self->size;
    VEC3 axisX = Mtx34_GetAxisX(&self->mtx);
    VEC3 axisY = Mtx34_GetAxisY(&self->mtx);
    VEC3 axisZ = Mtx34_GetAxisZ(&self->mtx);
    VEC3 trans = Mtx34_GetTrans(&self->mtx);
    VEC3 low;
    VEC3 high;

    PICK_CORNERS(x);
    PICK_CORNERS(y);
    PICK_CORNERS(z);
    if (!self->boundsValid) {
        self->prevMin = self->boundsMin;
        self->prevMax = self->boundsMax;
        self->boundsValid = 1;
    }
}
}
#pragma cplusplus reset
