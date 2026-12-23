/* game/race1/race_bike_collision__80069E7C.c: BikeCollider_ApplyHits. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 80069E7C size 0x208 likely: moves hit points to the surface, sets the hit mask | live: ran only where expected */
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
f32 Vec3_Dot(VEC3 a, VEC3 b);

/* takes the ray results over: the end of a ray that hit moves in front of the surface.
   useEnd: the end is moved along the normal, otherwise the hit position is used. returns the number of hits */
s32 BikeCollider_ApplyHits(ColliderVec *self, s32 useEnd, void *partner) {
    s32 hits = 0;
    BikeRay *ray = self->rays;
    u32 bit = 1;

    for (u32 i = 0; i < self->pointCount; i++) {
        if (!ray->isHit || ray->mask == 0xFFFFFFFF) {
            bit <<= 1;
            ray++;
            continue;
        }
        VEC3 pos;
        if (useEnd) {
            f32 planeDist = -Vec3_Dot(ray->hitNormal, ray->hitPos);
            f32 dist = planeDist + (ray->hitNormal.x * ray->end.x + ray->hitNormal.y * ray->end.y + ray->hitNormal.z * ray->end.z);
            pos = ray->end + ray->hitNormal * (0.02f - dist);
        } else {
            pos = ray->hitPos + ray->hitNormal * 0.02f;
        }
        ray->end = pos;
        self->hitMask |= bit;
        if (self->points[i].partner == NULL) {
            self->points[i].partner = partner;
        }
        bit <<= 1;
        ray++;
        hits++;
    }
    if (self->hitMask) {
        self->hitTimer = 10;
    }
    return hits;
}
}
#pragma cplusplus reset
