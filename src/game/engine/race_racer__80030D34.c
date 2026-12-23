/* game/engine/race_racer__80030D34.c: Racer_UpdateLean. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 80030D34 size 0x398 proven: lean angle from steer and speed */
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

void Mtx34_Translate(MTX34 *self, const VEC3 *offset);
void Mtx34_Scale(MTX34 *self, const VEC3 *scale);
void Mtx34_RotateZ(MTX34 *self, f32 radians);
f64 pow(f64 x, f64 y);

struct LeanBikeParam {
    u8 unk0[0x8];
    f32 maxLean;        /* 0x08, degrees */
    VEC3 chassisOffset; /* 0x0C */
};
/* the part of Racer used for the lean of the bike */
struct LeanRacer {
    u8 unk0[0x2E4];
    f32 chassisScale; /* 0x2E4 */
    f32 leanAngle;    /* 0x2E8, radians */
    f32 maxSteer;     /* 0x2EC */
    u8 unk2F0[0x1C];
    MTX34 groundMtx; /* 0x30C */
    u8 unk33C[0x90];
    MTX34 chassisMtx;    /* 0x3CC */
    MTX34 chassisMtxRaw; /* 0x3FC, without chassisScale */
    u8 unk42C[0xC];
    VEC3 velocity; /* 0x438 */
    u8 unk444[0xC];
    VEC3 groundNormal; /* 0x450 */
    u8 unk45C[0x2C];
    u8 unk488;
    u8 unk48C[0x4];
    f32 steerAngle; /* 0x490 */
    u8 unk494[0x38];
    LeanBikeParam *bikeParam; /* 0x4CC */
    u8 unk4D0[0x38];
    u32 flags; /* 0x508 */
};

/* builds the chassis matrix: ground matrix, leaned into the curve */
void Racer_UpdateLean(LeanRacer *self) {
    self->chassisMtx = self->groundMtx;
    VEC3 offset = self->bikeParam->chassisOffset * -1.0f + self->groundNormal * 0.05f;
    Mtx34_Translate(&self->chassisMtx, &offset);
    f32 steer = self->steerAngle;
    if (self->flags & 0x20000) {
        steer = -steer;
    }
    f32 lean;
    if (self->unk488) {
        lean = 0.4f * (steer / self->maxSteer);
    } else {
        f32 speed = Vec3_Length(self->velocity);
        if (speed < 10.1f) {
            lean = 0.15f * (steer / self->maxSteer);
        } else if (speed < 20.1f) {
            f32 ratio = steer / self->maxSteer;
            f32 slowLean = 0.15f * ratio;
            f32 sign = 1.0f;
            if (ratio < 0.0f) {
                sign = -1.0f;
                ratio *= sign;
            }
            f32 fastLean = sign * (1.3333334f + -4.0f / (f32)pow(1.0f + ratio, 2.0) / 3.0f);
            f32 rate = (speed - 10.1f) / 10.0f;
            lean = fastLean * rate + slowLean * (1.0f - rate);
        } else {
            f32 ratio = steer / self->maxSteer;
            f32 sign = 1.0f;
            if (ratio < 0.0f) {
                sign = -1.0f;
                ratio *= sign;
            }
            lean = sign * (1.3333334f + -4.0f / (f32)pow(1.0f + ratio, 2.0) / 3.0f);
        }
    }
    f32 maxLean = self->bikeParam->maxLean;
    maxLean = 3.1415927f * maxLean / 180.0f;
    f32 target = lean * maxLean;
    f32 delta = target - self->leanAngle;
    f32 maxDelta = maxLean / 16.0f;
    if (delta > maxDelta) {
        delta = maxDelta;
    } else if (delta < -maxDelta) {
        delta = -maxDelta;
    }
    self->leanAngle += delta;
    Mtx34_RotateZ(&self->chassisMtx, -self->leanAngle);
    VEC3 scale(0.1f, 0.1f, 0.1f);
    scale *= self->chassisScale;
    self->chassisMtxRaw = self->chassisMtx;
    Mtx34_Scale(&self->chassisMtx, &scale);
    Mtx34_Scale(&self->chassisMtxRaw, &VEC3(0.1f, 0.1f, 0.1f));
}
}
#pragma cplusplus reset
