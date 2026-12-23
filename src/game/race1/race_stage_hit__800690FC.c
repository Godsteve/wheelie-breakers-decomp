/* game/race1/race_stage_hit__800690FC.c: BikeCollider_ClipSegment. Belongs to game/race1/race_stage_hit.c, kept apart because its declarations differ from its neighbours'. */
/* 800690FC size 0x280 likely: clips a segment to the unit box with outcodes, returns t and normal | live: ran only where expected */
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
/* ray in the space of the box, whose sides are at -1 and 1 */
struct BoxSegment {
    VEC3 start; /* 0x00 */
    VEC3 end; /* 0x0C */
    u32 startOut; /* 0x18, sides that the point is outside of: 1, 2, 4 above; 0x10, 0x20, 0x40 below */
    u32 endOut; /* 0x1C */
};

/* finds the side of the box through which the segment comes in; side gets -1 or 1, axis 0 to 2 */
s32 BikeCollider_ClipSegment(BoxSegment *segment, BikeRay *ray, VEC3 *hitPos, f32 *side, s32 *axis) {
    u32 out = segment->startOut & ~segment->endOut;
    f32 dx = segment->end.x - segment->start.x;
    f32 dy = segment->end.y - segment->start.y;
    f32 dz = segment->end.z - segment->start.z;
    f32 dist, a, b;

    do {
        if (out & 1) {
            dist = 1.0f - segment->start.x;
            *side = 1.0f;
        } else if (out & 0x10) {
            dist = -1.0f - segment->start.x;
            *side = -1.0f;
        } else {
            break;
        }
        a = segment->start.y + dy * dist / dx;
        b = segment->start.z + dz * dist / dx;
        if (a < -1.0f || 1.0f < a || b < -1.0f || 1.0f < b) {
            break;
        }
        ray->isHit = 1;
        ray->hitRate = dist / dx;
        *axis = 0;
    } while (0);
    while (!ray->isHit) {
        if (out & 4) {
            dist = 1.0f - segment->start.z;
            *side = 1.0f;
        } else if (out & 0x40) {
            dist = -1.0f - segment->start.z;
            *side = -1.0f;
        } else {
            break;
        }
        a = segment->start.x + dx * dist / dz;
        b = segment->start.y + dy * dist / dz;
        if (a < -1.0f || 1.0f < a || b < -1.0f || 1.0f < b) {
            break;
        }
        ray->isHit = 1;
        ray->hitRate = dist / dz;
        *axis = 2;
        break;
    }
    while (!ray->isHit) {
        if (out & 2) {
            dist = 1.0f - segment->start.y;
            *side = 1.0f;
        } else if (out & 0x20) {
            dist = -1.0f - segment->start.y;
            *side = -1.0f;
        } else {
            break;
        }
        a = segment->start.x + dx * dist / dy;
        b = segment->start.z + dz * dist / dy;
        if (a < -1.0f || 1.0f < a || b < -1.0f || 1.0f < b) {
            break;
        }
        ray->isHit = 1;
        ray->hitRate = dist / dy;
        *axis = 1;
        break;
    }
    if (ray->isHit) {
        *hitPos = segment->start + VEC3(dx, dy, dz) * ray->hitRate;
    }
    return ray->isHit;
}
}
#pragma cplusplus reset
