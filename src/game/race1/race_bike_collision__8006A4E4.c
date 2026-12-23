/* game/race1/race_bike_collision__8006A4E4.c: BikeCollider_CalcResponse. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006A4E4 size 0x9B0 likely: push out, impulse and friction from all hit points | live: ran only where expected */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC_LIBRARY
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
    u8 useHitTurnRate; /* 0x50C */
    VEC3 hitTurnRate; /* 0x510, the same for hits with the stage */
    u8 useTurnRate; /* 0x51C */
    VEC3 turnRate; /* 0x520, weakens the turning part of a hit per axis */
    f32 pairPower; /* 0x52C, scales hits between bikes */
};
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Reject(const VEC3 *v, const VEC3 *axis);
VEC3 Mtx34_MultVec(const RaceMtx *mtx, const VEC3 *pos);
VEC3 Mtx34_GetTrans(const RaceMtx *mtx);
f64 cos(f64 x);
VEC3 BikeCollider_CalcPairImpulse(ColliderVec *self, const VEC3 *pos, const VEC3 *impulse, ColliderVec *other);
void RigidBody_AddForceAtPoint(RigidBodyVec *self, const VEC3 *pos, const VEC3 *force, const VEC3 *scale);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* a point that was pushed towards the outside of the bike does not count; facing is the cosine of the push */
static inline bool IsPushedOut(const ColliderVec *self, const ColliderPoint *point, f32 facing) {
    if (point->partner != NULL) {
        bool result = 0.0f < facing;
        bool thick = !(self->size.x < 0.25f) && !(self->size.z < 0.25f);
        result &= thick;
        return result;
    }
    return (f32)cos(0.7853982f) < facing;
}

static inline void AddImpact(ColliderVec *self, const VEC3 *pos, const VEC3 *impulse) {
    f32 power = Vec3_Length(*impulse);
    self->impactPower += power;
    self->push += *pos * power;
}

static inline void GrowBounds(ColliderVec *self, const VEC3 &pos) {
    if (pos.x < self->boundsMin.x) {
        self->boundsMin.x = pos.x;
    } else if (self->boundsMax.x < pos.x) {
        self->boundsMax.x = pos.x;
    }
    if (pos.y < self->boundsMin.y) {
        self->boundsMin.y = pos.y;
    } else if (self->boundsMax.y < pos.y) {
        self->boundsMax.y = pos.y;
    }
    if (pos.z < self->boundsMin.z) {
        self->boundsMin.z = pos.z;
    } else if (self->boundsMax.z < pos.z) {
        self->boundsMax.z = pos.z;
    }
}

/* pushes the bike out of what its points hit: spring, damper and friction for each point */
void BikeCollider_CalcResponse(ColliderVec *self, s32 checkPairs) {
    BikeRay *ray = self->rays;
    s32 hits = 0;
    u32 bit = 1;

    for (u32 i = 0; i < self->pointCount; i++) {
        if (self->hitMask & bit) {
            hits++;
        }
        bit <<= 1;
    }
    bit = 1;
    for (u32 i = 0; i < self->pointCount; i++) {
        ColliderPoint *point = &self->points[i];

        point->worldPos = ray->end;
        if (!(self->hitMask & bit)) {
            point->slide = VEC3(0.0f, 0.0f, 0.0f);
            point->impulse = VEC3(0.0f, 0.0f, 0.0f);
            point->contactFrames = 0;
            bit <<= 1;
            ray++;
            continue;
        }
        VEC3 target = Mtx34_MultVec(&self->mtx, &(point->localPos + point->offset));
        VEC3 prevSlide = point->slide;
        point->slide = point->worldPos - target;
        VEC3 outward = Vec3_Normalize(target - Mtx34_GetTrans(&self->mtx));
        VEC3 slideDir = Vec3_Normalize(point->slide);
        if (IsPushedOut(self, point, Vec3_Dot(outward, slideDir))) {
            if (self->scale < Vec3_Dot(point->slide, point->slide)) {
                point->worldPos = target;
            }
            point->slide = VEC3(0.0f, 0.0f, 0.0f);
            point->impulse = VEC3(0.0f, 0.0f, 0.0f);
            point->contactFrames = 0;
            bit <<= 1;
            ray++;
            continue;
        }

        VEC3 spring = point->slide * self->defPowCoeff;
        spring /= MAX(4.0f, hits);
        spring.y *= 0.8f;
        VEC3 speed = (point->slide - prevSlide) * self->rate;
        VEC3 damper;
        if (Vec3_Dot(Vec3_Normalize(speed), Vec3_Normalize(point->slide)) <= 0.0f) {
            damper = speed * self->dumpCoeff;
        } else {
            damper = VEC3(0.0f, 0.0f, 0.0f);
        }
        damper /= MAX(4.0f, hits);
        if (point->contactFrames > 4) {
            damper *= 0.2f;
        }

        VEC3 along = Vec3_Reject(&ray->hitNormal, &(ray->end - ray->start));
        f32 length = Vec3_Length(along);
        VEC3 friction;
        if (0.001f < length) {
            VEC3 back = along * -self->fricCoeff / length;
            f32 power = Vec3_Length(spring);
            friction = back * power;
        } else {
            friction = VEC3(0.0f, 0.0f, 0.0f);
        }

        VEC3 total = spring + damper + friction;
        if (point->partner != NULL) {
            total *= self->pairPower;
            point->response = BikeCollider_CalcPairImpulse(self, &point->worldPos, &total, (ColliderVec *)point->partner);
        } else {
            if (Vec3_Length(point->impulse) > 0.1f) {
                VEC3 lastDir = Vec3_Normalize(point->impulse);
                VEC3 dir = Vec3_Normalize(total);
                if (Vec3_Dot(lastDir, dir) < 0.0f) {
                    point->contactFrames++;
                }
            } else {
                point->contactFrames = 0;
            }
            point->response = total;
            if (self->useHitTurnRate) {
                RigidBody_AddForceAtPoint(self->body, &point->worldPos, &point->response, &self->hitTurnRate);
            } else {
                RigidBody_AddForceAtPoint(self->body, &point->worldPos, &point->response, NULL);
            }
            point->impulse = total;
            AddImpact(self, &point->worldPos, &point->response);
        }
        if (checkPairs) {
            GrowBounds(self, point->worldPos);
        }
        bit <<= 1;
        ray++;
    }
    self->boundsValid = checkPairs;
    self->pointsValid = 1;
}
}
#pragma cplusplus reset
