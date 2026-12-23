/* game/race1/race_rigid_body.c  0x800669E8-0x80066AC4. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

M2C_UNK Mtx34_ctor(s32);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
M2C_UNK Quat_ctor(s32);
void RigidBody_SetTimeStep(RigidBody *self, f32 farg0);
void *RigidBody_ctor(void *arg0);
s32 RigidBody_dtor(RigidBody *self, s32 arg1);
void __dl__FPv(s32 arg0);
s32 dtor_8001EDEC(s32 arg0, s32 arg1);

/* 800669E8 size 0x54 likely: sets identity and max speed 100 | live: ran only where expected */
void *RigidBody_ctor(void *arg0) {
    Quat_ctor(arg0 + 0x3C);
    Quat_ctor(arg0 + 0x4C);
    Mtx34_ctor(arg0 + 0x68);
    M2C_FIELD(arg0, s8 *, 0xA4) = 0;
    M2C_FIELD(arg0, f32 *, 0xA8) = 100.0f;
    return arg0;
}

/* 80066A3C size 0x74 likely: destructor | live: ran only where expected */
s32 RigidBody_dtor(RigidBody *self, s32 arg1) {
    if (self != NULL) {
        Mtx34_dtor((s32) self->mtx[0], -1);
        dtor_8001EDEC((s32) &self->angVel, -1);
        dtor_8001EDEC((s32) &self->rot, -1);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 80066AB0 size 0x14 likely: stores dt and its inverse | live: ran only where expected */
void RigidBody_SetTimeStep(RigidBody *self, f32 farg0) {
    self->dt = farg0;
    self->invDt = 1.0f / farg0;
}
