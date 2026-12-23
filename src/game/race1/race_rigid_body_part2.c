/* game/race1/race_rigid_body_part2.c  0x80066CFC-0x80066D54. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void RigidBody_ClearForces(RigidBody *self);

/* 80066CFC size 0x58 tested: clears force and torque | live: off: forces pile up from frame to frame */
/* Clears force and torque for the next step. The old force is kept in prevForce. */
void RigidBody_ClearForces(RigidBody *self) {
    RaceVec3 zeroForce;
    RaceVec3 zeroTorque;

    self->prevForce.x = self->force.x;
    self->prevForce.y = self->force.y;
    self->prevForce.z = self->force.z;
    zeroForce.x = 0.0f;
    zeroForce.y = 0.0f;
    zeroForce.z = 0.0f;
    self->force.x = zeroForce.x;
    self->force.y = zeroForce.y;
    self->force.z = zeroForce.z;
    zeroTorque.x = 0.0f;
    zeroTorque.y = 0.0f;
    zeroTorque.z = 0.0f;
    self->torque.x = zeroTorque.x;
    self->torque.y = zeroTorque.y;
    self->torque.z = zeroTorque.z;
}
