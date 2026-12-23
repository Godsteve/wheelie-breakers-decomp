/* game/race1/race_rigid_body_part3.c  0x80067664-0x800676A4. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

f32 RigidBody_GetMass(f32 *arg0);
RaceVec3 RigidBody_GetPosition(const RigidBody *self);
RaceVec3 RigidBody_GetVelocity(const RigidBody *self);

/* 80067664 size 0x8 likely: returns first float; used as mass in the contact formula m2/(m1+m2) | live: ran only where expected */
f32 RigidBody_GetMass(f32 *arg0) {
    return *arg0;
}

/* 8006766C size 0x1C proven: copies +0x18 */
/* Returns a copy of the position. */
RaceVec3 RigidBody_GetPosition(const RigidBody *self) {
    return self->pos;
}

/* 80067688 size 0x1C proven: copies +0x24 */
/* Returns a copy of the velocity. */
RaceVec3 RigidBody_GetVelocity(const RigidBody *self) {
    return self->vel;
}
