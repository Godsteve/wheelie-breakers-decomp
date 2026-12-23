/* game/race1/race_rigid_body__80066AC4.c: RigidBody_Reset. Belongs to game/race1/race_rigid_body.c, kept apart because its declarations differ from its neighbours'. */
/* 80066AC4 size 0x238 tested: position and rotation, clears motion | live: restart, off (9 others off too): the bike does not go back to the start line; on: start position */
#include "wb/race1.h"

typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
typedef struct Quatf {
    f32 x, y, z, w;
} Quatf;
typedef struct RigidBodyEx {
    f32 mass; /* 0x0 */
    RaceVec3 inertia; /* 0x4 */
    f32 dt; /* 0x10 */
    f32 invDt; /* 0x14 */
    RaceVec3 pos; /* 0x18 */
    RaceVec3 vel; /* 0x24 */
    RaceVec3 force; /* 0x30 */
    Quatf rot; /* 0x3C a quaternion, or angles while fixed is set */
    Quatf angVel; /* 0x4C */
    RaceVec3 torque; /* 0x5C */
    Mtx34f mtx; /* 0x68 */
    RaceVec3 prevForce; /* 0x98 */
    u8 fixed; /* 0xA4 */
} RigidBodyEx;

void Mtx34_GetTrans(RaceVec3 *out, const Mtx34f *self);
void Mtx34_dtor(Mtx34f *self, s32 mode);
void Mtx34_ToEuler(Mtx34f *self, f32 *y, f32 *x, f32 *z);
void Quat_Set(Quatf *self, f32 x, f32 y, f32 z, f32 w);
void Quat_FromMtx(Quatf *self, Mtx34f *mtx);
void dtor_8001EDEC(Quatf *self, s32 mode);

/* puts the body at a matrix with a start speed and clears all forces */
void RigidBody_Reset(RigidBodyEx *self, Mtx34f *mtx, const RaceVec3 *vel) {
    RaceVec3 trans;
    RaceVec3 zero1;
    RaceVec3 zero2;
    Quatf spin;
    Quatf rot;
    RaceVec3 zero3;

    Mtx34_GetTrans(&trans, mtx);
    self->pos.x = trans.x;
    self->pos.y = trans.y;
    self->pos.z = trans.z;
    self->vel.x = vel->x;
    self->vel.y = vel->y;
    self->vel.z = vel->z;
    zero1.x = 0.0f; zero1.y = 0.0f; zero1.z = 0.0f;
    self->force.x = zero1.x;
    self->force.y = zero1.y;
    self->force.z = zero1.z;
    zero2.x = 0.0f; zero2.y = 0.0f; zero2.z = 0.0f;
    self->prevForce.x = zero2.x;
    self->prevForce.y = zero2.y;
    self->prevForce.z = zero2.z;
    self->mtx = *mtx;
    Quat_Set(&spin, 0.0f, 0.0f, 0.0f, 0.0f);
    self->angVel.x = spin.x;
    self->angVel.y = spin.y;
    self->angVel.z = spin.z;
    self->angVel.w = spin.w;
    dtor_8001EDEC(&spin, -1);
    if (!self->fixed) {
        Mtx34f copy = self->mtx;

        Quat_FromMtx(&rot, &copy);
        self->rot.x = rot.x;
        self->rot.y = rot.y;
        self->rot.z = rot.z;
        self->rot.w = rot.w;
        dtor_8001EDEC(&rot, -1);
        Mtx34_dtor(&copy, -1);
    } else {
        Mtx34_ToEuler(&self->mtx, &self->rot.y, &self->rot.x, &self->rot.z);
        self->rot.w = 0.0f;
    }
    zero3.x = 0.0f; zero3.y = 0.0f; zero3.z = 0.0f;
    self->torque.x = zero3.x;
    self->torque.y = zero3.y;
    self->torque.z = zero3.z;
}
