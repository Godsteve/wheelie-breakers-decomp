/* game/race1/race_rigid_body__80067470.c: RigidBody_IntegrateRotation. Belongs to game/race1/race_rigid_body.c, kept apart because its declarations differ from its neighbours'. */
/* 80067470 size 0x1F4 proven: angular velocity from torque and inertia, pitch and roll clamped to 30 degrees, rebuilds matrix */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3d.h"
extern "C" {
struct Mtx34f { f32 m[3][4]; };
struct Quatf { f32 x, y, z, w; };
struct RigidBodyVec {
    f32 mass; /* 0x00 */
    VEC3 inertia; /* 0x04 */
    f32 dt; /* 0x10 */
    f32 invDt; /* 0x14 */
    VEC3 pos; /* 0x18 */
    VEC3 vel; /* 0x24 */
    VEC3 force; /* 0x30 */
    Quatf rot; /* 0x3C a quaternion, or angles while fixed is set */
    Quatf angVel; /* 0x4C */
    VEC3 torque; /* 0x5C */
    Mtx34f mtx; /* 0x68 */
    VEC3 prevForce; /* 0x98 */
    u8 fixed; /* 0xA4 */
    f32 maxSpeed; /* 0xA8 */
};
void Mtx34_SetTrans(Mtx34f *mtx, const VEC3 *trans);
void Mtx34_RotateX(Mtx34f *mtx, f32 angle);
void Mtx34_RotateY(Mtx34f *mtx, f32 angle);
void Mtx34_RotateZ(Mtx34f *mtx, f32 angle);

/* keeps an angle within 30 degrees and halves the speed that pushes against the limit */
static inline void LimitAngle(f32 &angle, f32 &speed, f32 limit) {
    if (limit < angle) {
        angle = limit;
        if (0.0f < speed) {
            speed *= 0.5f;
        }
    } else if (angle < -limit) {
        angle = -limit;
        if (speed < 0.0f) {
            speed *= 0.5f;
        }
    }
}

/* one time step of a body whose rotation is kept as three angles */
void RigidBody_IntegrateRotation(RigidBodyVec *self, const VEC3 *accel, const VEC3 *torque) {
    f32 limit = 0.5235988f;

    self->vel += *accel * self->dt;
    self->pos += self->vel * self->dt;
    self->angVel.x += self->dt * torque->x / self->inertia.x;
    self->angVel.y += self->dt * torque->y / self->inertia.y;
    self->angVel.z += self->dt * torque->z / self->inertia.z;
    self->rot.x += self->dt * self->angVel.x;
    self->rot.y += self->dt * self->angVel.y;
    self->rot.z += self->dt * self->angVel.z;
    LimitAngle(self->rot.x, self->angVel.x, limit);
    LimitAngle(self->rot.z, self->angVel.z, limit);
    Mtx34_SetTrans(&self->mtx, &self->pos);
    Mtx34_RotateY(&self->mtx, self->rot.y);
    Mtx34_RotateX(&self->mtx, self->rot.x);
    Mtx34_RotateZ(&self->mtx, self->rot.z);
}
}
#pragma cplusplus reset
