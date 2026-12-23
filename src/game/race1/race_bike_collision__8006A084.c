/* game/race1/race_bike_collision__8006A084.c: BikeCollider_RecheckStageHits. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006A084 size 0x460 likely: second stage test for points pushed by other bikes | live: ran only where expected */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
#include "wb/vec_r3d.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
struct BikeRay {
    VEC3 line[2]; /* 0x00, start and end */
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
struct HitGroup;
void HitGroup_CheckRays(HitGroup *self, s32 rayCount, BikeRay *rays);
s32 BikeCollider_ApplyHits(ColliderVec *self, s32 useEnd, void *partner);

static inline bool NeedsTest(const ColliderVec *self, u32 point, u32 bit) {
    bool result = (self->hitMask & bit) != 0;
    result &= self->points[point].partner == NULL;
    return result;
}

/* repeats the stage test for the points that touched the stage and were pushed by another bike afterwards */
s32 BikeCollider_RecheckStageHits(ColliderVec *self, HitGroup *hitGroup) {
    s32 count = 0;
    BikeRay rays[10];
    s32 pointIndex[10];
    s32 hitCount;
    s32 i;
    u32 bit = 1;

    for (u32 point = 0; point < self->pointCount; point++) {
        bool recheck = NeedsTest(self, point, bit);
        self->rays[point].isHit = 0;
        if (recheck != 0) {
            rays[count] = self->rays[point];
            pointIndex[count] = point;
            count++;
        }
        bit <<= 1;
    }
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        rays[i].line[0] *= self->scale;
        rays[i].line[1] *= self->scale;
    }
    HitGroup_CheckRays(hitGroup, count, rays);
    for (i = 0; i < count; i++) {
        rays[i].line[0] /= self->scale;
        rays[i].line[1] /= self->scale;
        if (rays[i].isHit) {
            rays[i].hitPos /= self->scale;
        }
    }
    hitCount = 0;
    for (i = 0; i < count; i++) {
        if (rays[i].isHit) {
            self->rays[pointIndex[i]] = rays[i];
            hitCount++;
        }
    }
    if (hitCount > 0) {
        hitCount = BikeCollider_ApplyHits(self, 0, NULL);
    }
    return hitCount;
}
}
#pragma cplusplus reset
