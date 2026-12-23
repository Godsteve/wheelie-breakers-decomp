/* game/race1/race_bike_collision__80069C10.c: BikeCollider_MakeRays. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 80069C10 size 0x26C tested: ray per point from last to new position | live: off: rays frozen */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
};
VEC3 Mtx34_MultVec(const RaceMtx *mtx, const VEC3 *pos);

f32 Vec3_Length(VEC3 v);

/* builds one ray per collision point, from its last place to the new one; returns the number of rays */
s32 BikeCollider_MakeRays(ColliderVec *self, u32 mask) {
    BikeRay *ray = self->rays;

    if (!self->pointsValid) {
        for (u32 i = 0; i < self->pointCount; i++) {
            self->points[i].worldPos = Mtx34_MultVec(&self->mtx, &(self->points[i].localPos + self->points[i].offset));
            self->points[i].slide = VEC3(0.0f, 0.0f, 0.0f);
            self->points[i].impulse = VEC3(0.0f, 0.0f, 0.0f);
            self->points[i].contactFrames = 0;
        }
        self->pointsValid = 1;
    }
    for (u32 i = 0; i < self->pointCount; i++) {
        ColliderPoint *const point = &self->points[i];

        ray->start = point->worldPos;
        ray->end = Mtx34_MultVec(&self->mtx, &(point->localPos + point->offset));
        if (0.0001f <= Vec3_Length(ray->end - ray->start)) {
            ray->mask = mask;
        } else {
            ray->end = point->worldPos;
            ray->mask = 0xFFFFFFFF;
        }
        ray->ownerId = self->ownerId;
        ray->isHit = 0;
        ray->start *= self->scale;
        ray->end *= self->scale;
        ray++;
    }
    return self->pointCount;
}
}
#pragma cplusplus reset
