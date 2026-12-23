/* game/race1/race_rigid_body__80066D54.c: RigidBody_AddForceAtPoint. Belongs to game/race1/race_rigid_body.c, kept apart because its declarations differ from its neighbours'. */
/* 80066D54 size 0x230 tested: live test: By code: adds the force to the body and adds cross(point - position, force) to the torque. Fits RigidBody_AddForce and RigidBody_AddTorque. I did not repeat the live test. | was RigidBody_C */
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
};
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
VEC3 Mtx34_WorldToLocalPos(const Mtx34f *mtx, const VEC3 *pos);
VEC3 Mtx34_WorldToLocalDir(const Mtx34f *mtx, const VEC3 *dir);
VEC3 Mtx34_MultVec(const Mtx34f *mtx, const VEC3 *pos);
void Mtx34_MultVecSR(const Mtx34f *mtx, const VEC3 *dir, VEC3 *out);
void RigidBody_AddForceAtPoint(RigidBodyVec *self, const VEC3 *pos, const VEC3 *force, const VEC3 *scale);

static inline void AddTorque(RigidBodyVec *self, const VEC3 *torque) {
    self->torque += *torque;
}
/* the same with position and force in the space of the body */
static inline void CalcLocalPointResponse(RigidBodyVec *self, const VEC3 *localPos, const VEC3 *localForce) {
    if (!self->fixed) {
        VEC3 pos = Mtx34_MultVec(&self->mtx, localPos);
        VEC3 force;
        Mtx34_MultVecSR(&self->mtx, localForce, &force);
        RigidBody_AddForceAtPoint(self, &pos, &force, NULL);
    } else {
        VEC3Add(&self->force, &self->force, localForce);
        VEC3Add(&self->torque, &self->torque, &Vec3_Cross(*localPos, *localForce));
    }
}

/* adds a force that acts at a point; scale weakens the turning part per body axis */
void RigidBody_AddForceAtPoint(RigidBodyVec *self, const VEC3 *pos, const VEC3 *force, const VEC3 *scale) {
    if (!self->fixed) {
        VEC3 arm = *pos - self->pos;
        VEC3AddOp(&self->force, &self->force, force);
        VEC3 torque = Vec3_Cross(arm, *force);
        if (scale != NULL) {
            VEC3 local = Mtx34_WorldToLocalDir(&self->mtx, &torque);
            local.x *= scale->x;
            local.y *= scale->y;
            local.z *= scale->z;
            Mtx34_MultVecSR(&self->mtx, &local, &torque);
        }
        AddTorque(self, &torque);
    } else {
        VEC3 localPos = Mtx34_WorldToLocalPos(&self->mtx, pos);
        VEC3 localForce = Mtx34_WorldToLocalDir(&self->mtx, force);
        const VEC3 *f = &localForce;
        const VEC3 *p = &localPos;
        CalcLocalPointResponse(self, p, f);
    }
}
}
#pragma cplusplus reset
