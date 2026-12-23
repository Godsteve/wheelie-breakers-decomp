/* game/engine/race_racer__8002DEB4.c: Racer_AlignToGround. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002DEB4 size 0x54C tested: rotates the body to the ground normal | live: bike rolled by 60 degrees: returns to the ground with it on, stays at 60 with it off */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3b.h"
extern "C" {
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
VEC3 Mtx34_GetAxisX(const MTX34 *mtx);
VEC3 Mtx34_GetAxisY(const MTX34 *mtx);
VEC3 Mtx34_GetAxisZ(const MTX34 *mtx);
void Mtx34_SetTransColumn(MTX34 *mtx, const VEC3 *trans);
void Mtx34_dtor(MTX34 *mtx, s16 inCharge);
void Mtx34_FromQuat(MTX34 *out, const QUAT *quat);
void Quat_ctor(QUAT *self);
void Quat_Mult(QUAT *out, const QUAT *a, const QUAT *b);
void Quat_Scale(QUAT *self, f32 scale);
void dtor_8001EDEC(QUAT *self, s16 inCharge); /* Quat_dtor */

/* RigidBody */
struct BikeBody {
    f32 mass;
    VEC3 inertia; /* 0x04 */
    f32 dt;
    f32 invDt;
    VEC3 pos;    /* 0x18 */
    VEC3 vel;    /* 0x24 */
    VEC3 force;  /* 0x30 */
    QUAT rot;    /* 0x3C */
    VEC3 angVel; /* 0x4C */
    u8 unk58[0x4];
    VEC3 torque; /* 0x5C */
    MTX34 mtx;   /* 0x68 */
};
/* the part of Racer used for the bike's orientation */
struct BikeRacer {
    u8 unk0[0x450];
    VEC3 groundNormal; /* 0x450 */
    u8 unk45C[0x74];
    BikeBody *body; /* 0x4D0 */
};

/* rot = turn * rot */
static inline void Quat_Turn(QUAT *rot, const QUAT *turn) {
    QUAT result;
    Quat_Mult(&result, turn, rot);
    *rot = result;
    dtor_8001EDEC(&result, -1);
}

/* turns the bike towards the ground normal */
void Racer_AlignToGround(BikeRacer *self) {
    MTX34 mtx = self->body->mtx;
    MTX34 newMtx;
    VEC3 up = Mtx34_GetAxisY(&mtx);
    VEC3 forward = Mtx34_GetAxisZ(&mtx);
    VEC3 right = Vec3_Normalize(Vec3_Cross(forward, self->groundNormal));
    VEC3 newUp = Vec3_Normalize(Vec3_Cross(right, forward));
    VEC3 axis = Vec3_Normalize(Vec3_Cross(up, newUp));
    f32 cosAngle = Vec3_Dot(newUp, up);
    if (cosAngle >= 0.999999f || cosAngle <= 0.0f) {
        Mtx34_dtor(&mtx, -1);
        return;
    }
    if (cosAngle < 0.99996f) {
        cosAngle = 0.99996f;
    }
    f32 cosHalf = FSqrt(0.5f * (1.0f + cosAngle));
    f32 sinHalf = FSqrt(0.5f * (1.0f - cosAngle));
    QUAT turn;
    Quat_ctor(&turn);
    turn.x = axis.x * sinHalf;
    turn.y = axis.y * sinHalf;
    turn.z = axis.z * sinHalf;
    turn.w = cosHalf;
    QUAT rot = self->body->rot;
    Quat_Turn(&rot, &turn);
    Mtx34_FromQuat(&newMtx, &rot);
    mtx = newMtx;
    Mtx34_dtor(&newMtx, -1);
    Mtx34_SetTransColumn(&mtx, &self->body->pos);
    self->body->rot = rot;
    self->body->mtx = mtx;
    dtor_8001EDEC(&rot, -1);
    dtor_8001EDEC(&turn, -1);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
