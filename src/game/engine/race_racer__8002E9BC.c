/* game/engine/race_racer__8002E9BC.c: Racer_UpdateSpin. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002E9BC size 0x600 tested: spin state 580 | live: yaw spins for 40 frames; with the update off the spin stands */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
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

/* RigidBody */
struct SpinBody {
    f32 mass;
    VEC3 inertia; /* 0x04 */
    u8 unk10[0x3C];
    QUAT angVel; /* 0x4C */
};
/* the part of Racer used while the bike spins after a hit */
struct SpinRacer {
    u8 unk0[0x24];
    struct SpinManager {
        u8 unk0[0x2C];
        void *ranking; /* 0x2C */
    } *raceManager; /* 0x24 */
    u8 unk28[0x4];
    s32 index; /* 0x2C */
    u8 unk30[0x33C];
    MTX34 bodyMtx; /* 0x36C */
    u8 unk39C[0x134];
    SpinBody *body; /* 0x4D0 */
    u8 unk4D4[0xAC];
    u8 spinning;   /* 0x580 */
    s32 spinTimer; /* 0x584 */
};
VEC3 RaceRanking_GetCourseDirection(void *self, s32 racerNo);
void RigidBody_AddTorque(SpinBody *self, const VEC3 *torque);

/* the constructor and destructor are the game's own functions 8001EDD8 and 8001EDEC */
struct CQuat : QUAT {
    CQuat(f32 fx, f32 fy, f32 fz, f32 fw) { Quat_Set(this, fx, fy, fz, fw); }
    ~CQuat() { dtor_8001EDEC(this, -1); }
};

/* spins the bike while the timer runs, then turns it back into the course direction */
void Racer_UpdateSpin(SpinRacer *self) {
    if (self->spinning) {
        self->spinTimer--;
        f32 inertia = self->body->inertia.y;
        f32 rate = 1.0f;
        if (self->body->mass > 500.0f) {
            rate = 2.0f;
        }
        if (self->spinTimer > 0) {
            VEC3 forward = Mtx34_GetAxisZ(&self->bodyMtx);
            VEC3 side = Mtx34_GetAxisX(&self->bodyMtx);
            f32 power = 1000.0f;
            VEC3 torque = Vec3_Cross(forward, side) * power * inertia;
            RigidBody_AddTorque(self->body, &torque);
        } else {
            VEC3 course = RaceRanking_GetCourseDirection(self->raceManager->ranking, self->index);
            course.y = 0.0f;
            course = Vec3_Normalize(course);
            VEC3 forward = Mtx34_GetAxisZ(&self->bodyMtx);
            forward.y = 0.0f;
            forward = Vec3_Normalize(forward);
            VEC3 side = Mtx34_GetAxisX(&self->bodyMtx);
            side.y = 0.0f;
            side = Vec3_Normalize(side);
            f32 forwardDot = Vec3_Dot(forward, course);
            f32 sideDot = Vec3_Dot(side, course);
            if ((forwardDot > 0.9f && self->body->angVel.y < 1.0f) || self->spinTimer < -60) {
                self->body->angVel = CQuat(0.0f, 0.0f, 0.0f, 0.0f);
                self->spinning = 0;
            } else {
                VEC3 axisZ = Mtx34_GetAxisZ(&self->bodyMtx);
                VEC3 axisX = Mtx34_GetAxisX(&self->bodyMtx);
                if (forwardDot > 0.0f && sideDot > 0.0f) {
                    if (forwardDot < 0.5f && rate > 1.0f) {
                        f32 power = 100.0f;
                        VEC3 torque = Vec3_Cross(axisZ, axisX) * power * inertia;
                        RigidBody_AddTorque(self->body, &torque);
                    } else if (self->body->angVel.y > 1.0f) {
                        if (forwardDot < 0.5f) {
                            rate = 0.4f;
                        }
                        f32 power = 30.0f;
                        VEC3 torque = Vec3_Cross(axisZ, axisX) * power * (1.0f / rate) * inertia * -1.0f;
                        RigidBody_AddTorque(self->body, &torque);
                    } else {
                        f32 power = 30.0f;
                        VEC3 torque = Vec3_Cross(axisZ, axisX) * power * rate * inertia;
                        RigidBody_AddTorque(self->body, &torque);
                    }
                } else {
                    VEC3 axisZ = Mtx34_GetAxisZ(&self->bodyMtx);
                    VEC3 axisX = Mtx34_GetAxisX(&self->bodyMtx);
                    f32 power = 100.0f;
                    VEC3 torque = Vec3_Cross(axisZ, axisX) * power * inertia;
                    RigidBody_AddTorque(self->body, &torque);
                }
            }
        }
    }
}
}
#pragma cplusplus reset
