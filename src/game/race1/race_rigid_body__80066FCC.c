/* game/race1/race_rigid_body__80066FCC.c: RigidBody_Integrate. Belongs to game/race1/race_rigid_body.c, kept apart because its declarations differ from its neighbours'. */
/* 80066FCC size 0x4A4 tested: integrates speed, position and matrix, limits speed to +0xA8 | live: off: position frozen */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3d.h"
extern "C" {
struct Mtx34f { f32 m[3][4]; };
struct Quatf { f32 x, y, z, w; };
/* on the stack */
struct Quat : Quatf {} __attribute__((aligned(8)));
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
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
void Mtx34_MultVecSR(const Mtx34f *mtx, const VEC3 *dir, VEC3 *out);
VEC3 Mtx34_WorldToLocalDir(const Mtx34f *mtx, const VEC3 *dir);
void Mtx34_SetTransColumn(Mtx34f *mtx, const VEC3 *trans);
void Mtx34_FromQuat(Mtx34f *out, const Quatf *quat);
void Mtx34_dtor(Mtx34f *mtx, s32 mode);
void Quat_ctor(Quatf *self);
void Quat_Mult(Quatf *out, const Quatf *a, const Quatf *b);
void Quat_Copy(Quatf *self, const Quatf *other);
void Quat_Add(Quatf *out, const Quatf *a, const Quatf *b);
void Quat_Scale(Quatf *self, f32 scale);
void Quat_Normalize(Quatf *self);
void dtor_8001EDEC(Quatf *self, s32 mode); /* Quat_dtor */
void PSQUATScale(const Quatf *in, Quatf *out, f32 scale);
void RigidBody_IntegrateRotation(RigidBodyVec *self, const VEC3 *accel, const VEC3 *torque);
extern f32 lbl_803B1F20; /* set here, not read by this function */

static inline f32 Clamp(f32 value, f32 low, f32 high) {
    if (value < low) {
        return low;
    }
    if (high < value) {
        return high;
    }
    return value;
}

static inline void QuatSet(Quatf *self, const Quatf *other) {
    self->x = other->x;
    self->y = other->y;
    self->z = other->z;
    self->w = other->w;
}

/* rot += spin * rot * 0.5 * dt */
static inline void RotateBySpin(Quatf *rot, const Quatf *spin, const f32 &dt) {
    Quat sum;
    Quat step;
    Quat product;
    Quat half;
    Quat scaled;
    Quat_Mult(&product, spin, rot);
    PSQUATScale(&product, &half, 0.5f);
    PSQUATScale(&half, &scaled, dt);
    Quat_Copy(&step, &scaled);
    Quat_Add(&sum, rot, &step);
    QuatSet(rot, &sum);
    dtor_8001EDEC(&sum, -1);
    dtor_8001EDEC(&step, -1);
    dtor_8001EDEC(&product, -1);
}

static inline f32 GetSpeed(const RigidBodyVec *self) {
    return Vec3_Length(self->vel);
}

static inline f32 Inverse(f32 x) {
    return 1.0f / x;
}

/* Moves the body one time step (dt): force changes velocity and position, torque changes the rotation. A body
 * marked as fixed only goes through RigidBody_IntegrateRotation. */
void RigidBody_Integrate(RigidBodyVec *self) {
    VEC3 accel;
    f32 invMass = Inverse(self->mass);
    /* Acceleration = force / mass. */
    VEC3Scale(&accel, &self->force, invMass);

    if (!self->fixed) {
        self->vel += accel * self->dt;
        f32 speed = Vec3_Length(self->vel);
        f32 maxSpeed = self->maxSpeed;
        /* Limit the speed. */
        if (speed > maxSpeed) {
            self->vel = Vec3_Normalize(self->vel) * maxSpeed;
        }
        /* New position. */
        self->pos += self->vel * self->dt;

        /* Rotation is calculated in the body's own axes (Euler's equations with the inertia of each axis). */
        VEC3 torque = Mtx34_WorldToLocalDir(&self->mtx, &self->torque);
        Quat spin;
        Quat_ctor(&spin);
        spin.x = self->angVel.x + self->dt * (torque.x - self->angVel.y * self->angVel.z * (self->inertia.z - self->inertia.y)) / self->inertia.x;
        spin.y = self->angVel.y + self->dt * (torque.y - self->angVel.z * self->angVel.x * (self->inertia.x - self->inertia.z)) / self->inertia.y;
        spin.z = self->angVel.z + self->dt * (torque.z - self->angVel.x * self->angVel.y * (self->inertia.y - self->inertia.x)) / self->inertia.z;
        /* No inertia on z: no turning around z. */
        if (0.0f == self->inertia.z) {
            spin.z = 0.0f;
        }
        spin.w = 0.0f;
        /* At most 4 * pi radians per second (two turns) on each axis. */
        spin.x = Clamp(spin.x, -12.566371f, 12.566371f);
        spin.y = Clamp(spin.y, -12.566371f, 12.566371f);
        spin.z = Clamp(spin.z, -12.566371f, 12.566371f);
        QuatSet(&self->angVel, &spin);
        /* Back to world axes, then turn the rotation quaternion. */
        Mtx34_MultVecSR(&self->mtx, (VEC3 *)&self->angVel, (VEC3 *)&spin);

        RotateBySpin(&self->rot, &spin, self->dt);
        Quat_Normalize(&self->rot);
        {
            Mtx34f mtx;
            /* Rebuild the matrix from rotation and position. */
            Mtx34_FromQuat(&mtx, &self->rot);
            self->mtx = mtx;
            Mtx34_dtor(&mtx, -1);
        }
        Mtx34_SetTransColumn(&self->mtx, &self->pos);
        dtor_8001EDEC(&spin, -1);
    } else {
        VEC3 worldAccel;
        Mtx34_MultVecSR(&self->mtx, &accel, &worldAccel);
        RigidBody_IntegrateRotation(self, &worldAccel, &self->torque);
    }
    /* Shared constant set on first use; not used further here. */
    if (0.0f == lbl_803B1F20) {
        lbl_803B1F20 = 66.666664f;
    }
    /* Nearly standing still: let movement and rotation fade away by 1% per step. */
    if (GetSpeed(self) < 1.0f) {
        self->vel *= 0.99f;
        Quat_Scale(&self->angVel, 0.99f);
    }
}
}
#pragma cplusplus reset
