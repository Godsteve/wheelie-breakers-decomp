/* game/race1/race_bike_collision__8006B914.c: BikeCollider_CalcPairImpulse. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006B914 size 0x2F0 tested: impulse between two bikes from their masses | live: off: bikes pass through each other */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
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
f32 RigidBody_GetMass(RigidBodyVec *self);
void RigidBody_AddForceAtPoint(RigidBodyVec *self, const VEC3 *pos, const VEC3 *force, const VEC3 *scale);
f32 Vec3_Length(VEC3 v);

static inline void AddForce(ColliderVec *self, const VEC3 *pos, const VEC3 *force, const VEC3 *turnRate) {
    if (self->body != NULL) {
        RigidBody_AddForceAtPoint(self->body, pos, force, turnRate);
    } else {
        self->noBodyPush += *pos;
    }
}
static inline VEC3 Scaled(const VEC3 *v, f32 scale) {
    VEC3 out;

    VEC3Scale(&out, v, scale);
    return out;
}
static inline void AddImpact(ColliderVec *self, const VEC3 *pos, const VEC3 *impulse) {
    f32 power = Vec3_Length(*impulse);
    self->impactPower += power;
    self->push += *pos * power;
}

/* shares an impulse between two bikes by their masses; returns the part of the first one */
VEC3 BikeCollider_CalcPairImpulse(ColliderVec *self, const VEC3 *pos, const VEC3 *impulse, ColliderVec *other) {
    f32 mass = RigidBody_GetMass(self->body);
    f32 otherMass = other->body != NULL ? RigidBody_GetMass(other->body) : other->defaultMass;
    f32 rate = otherMass / (mass + otherMass);

    if (self->useTurnRate) {
        RigidBody_AddForceAtPoint(self->body, pos, &(*impulse * rate), &self->turnRate);
    } else {
        RigidBody_AddForceAtPoint(self->body, pos, &(*impulse * rate), NULL);
    }
    if (self->useTurnRate) {
        AddForce(other, pos, &(*impulse * -rate), &self->turnRate);
    } else {
        AddForce(other, pos, &(*impulse * -rate), NULL);
    }
    AddImpact(self, pos, &(*impulse * rate));
    AddImpact(other, pos, &(*impulse * rate));
    f32 power = rate * Vec3_Length(*impulse);
    self->hitPower += power;
    other->hitPower += power;
    return *impulse * rate;
}
}
#pragma cplusplus reset
