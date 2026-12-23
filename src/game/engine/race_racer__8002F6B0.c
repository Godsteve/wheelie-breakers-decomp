/* game/engine/race_racer__8002F6B0.c: Racer_UpdateHeadingMtx. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002F6B0 size 0x65C tested: live test: The old name is wrong: it writes +39C, not bodyMtx +36C. 'Upright' is also wrong. In my race +39C of computer racers often had up = (0.16,0.99,0) or (0.22,0.98,0) while the body was level,  */
#include "wb/engine.h"

/* wb-flags: -ipa file */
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
void Quat_Set(QUAT *self, f32 x, f32 y, f32 z, f32 w);
void dtor_8001EDEC(QUAT *self, s16 inCharge); /* Quat_dtor */

/* the part of Racer used for the bike's matrices */
struct BodyMtxRacer {
    u8 unk0[0x1EC];
    MTX34 restMtx; /* 0x1EC */
    u8 unk21C[0xF0];
    MTX34 groundMtx; /* 0x30C */
    u8 unk33C[0x30];
    MTX34 bodyMtx;  /* 0x36C */
    MTX34 modelMtx; /* 0x39C */
    u8 unk3CC[0x60];
    VEC3 pos; /* 0x42C */
};
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
void Mtx34_ctor(MTX34 *self);
void Mtx34_Scale(MTX34 *self, const VEC3 *scale);
void Mtx34_RotateY(MTX34 *self, f32 radians);
MTX34 *Mtx34_MultAssign(MTX34 *self, const MTX34 *other);

static inline f32 Atan2Rad(f32 y, f32 x) {
    return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x);
}

/* builds the matrix at +0x39C: the slope of the course under the middle of the bike (shadow matrix +0x1EC), turned to the
   heading of the body and placed at the racer's position. What is computed after that is not used. */
void Racer_UpdateHeadingMtx(BodyMtxRacer *self) {
    MTX34 mtx;
    MTX34 turnMtx;
    f32 heading = Atan2Rad(self->bodyMtx.m[0][2], self->bodyMtx.m[2][2]);
    self->modelMtx = self->restMtx;
    Mtx34_Scale(&self->modelMtx, &VEC3(4.0f, 4.0f, 4.0f));
    Mtx34_SetTransColumn(&self->modelMtx, &VEC3(0.0f, 0.0f, 0.0f));
    VEC3 modelForward = Mtx34_GetAxisZ(&self->modelMtx);
    f32 modelHeading = Atan2Rad(self->modelMtx.m[0][2], self->modelMtx.m[2][2]);
    VEC3 modelUp = Mtx34_GetAxisY(&self->modelMtx);
    VEC3 groundRight = Mtx34_GetAxisX(&self->groundMtx);
    f32 slope = Vec3_Dot(groundRight, modelUp);
    VEC3 up = groundRight * slope + modelUp;
    VEC3 groundUp = Mtx34_GetAxisY(&self->groundMtx);
    VEC3 tiltAxis = Vec3_Normalize(Vec3_Cross(groundUp, up));
    Mtx34_RotateY(&self->modelMtx, heading - modelHeading);
    Mtx34_SetTransColumn(&self->modelMtx, &self->pos);

    Mtx34_ctor(&mtx);
    VEC3 axis = Vec3_Normalize(Vec3_Cross(groundUp, up));
    axis = -groundRight;
    f32 cosAngle = Vec3_Dot(up, groundUp);
    if (cosAngle >= 0.99999f) {
        mtx = self->groundMtx;
    } else {
        f32 cosHalf = FSqrt(0.5f * (1.0f + cosAngle));
        f32 sinHalf = FSqrt(0.5f * (1.0f - cosAngle));
        QUAT turn;
        Quat_ctor(&turn);
        turn.x = axis.x * sinHalf;
        turn.y = axis.y * sinHalf;
        turn.z = axis.z * sinHalf;
        turn.w = cosHalf;
        mtx = self->groundMtx;
        Mtx34_SetTransColumn(&mtx, &VEC3(0.0f, 0.0f, 0.0f));
        Mtx34_FromQuat(&turnMtx, &turn);
        Mtx34_MultAssign(&mtx, &turnMtx);
        Mtx34_dtor(&turnMtx, -1);
        Mtx34_SetTransColumn(&mtx, &self->pos);
        dtor_8001EDEC(&turn, -1);
    }
    VEC3 groundForward = Mtx34_GetAxisZ(&self->groundMtx);
    VEC3 forward = Mtx34_GetAxisZ(&mtx);
    groundForward.y = 0.0f;
    groundForward = Vec3_Normalize(groundForward);
    forward.y = 0.0f;
    forward = Vec3_Normalize(forward);
    VEC3 groundUp2 = Mtx34_GetAxisY(&self->groundMtx);
    VEC3 up2 = Mtx34_GetAxisY(&mtx);
    f32 modelAngle = Atan2Rad(self->modelMtx.m[0][2], self->modelMtx.m[2][2]);
    f32 groundAngle = Atan2Rad(mtx.m[0][2], mtx.m[2][2]);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
