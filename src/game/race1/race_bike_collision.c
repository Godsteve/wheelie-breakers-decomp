/* game/race1/race_bike_collision.c  0x8006937C-0x80069460. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 8006937C size 0xE4 likely: constructor of the box and point collider | live: ran only where expected */
typedef struct BikeColliderMotion {
    /* 0x00 */ u8 valid;
    /* 0x04 */ RaceVec3 value;
} BikeColliderMotion; /* size 0x10 */
typedef struct BikeColliderEx {
    /* 0x000 */ u8 unk0[0xA0];
    /* 0x0A0 */ s32 ownerId;
    /* 0x0A4 */ RigidBody *body;
    /* 0x0A8 */ f32 rate;
    /* 0x0AC */ u32 activePointCount;
    /* 0x0B0 */ BikeCollPoint points[10];
    /* 0x3D0 */ u32 hitMask;
    /* 0x3D4 */ f32 hitPower;
    /* 0x3D8 */ s32 hitTimer;
    /* 0x3DC */ void *contact[4];
    /* 0x3EC */ s32 contactOwner[4];
    /* 0x3FC */ s32 contactTimer[4];
    /* 0x40C */ u8 unk40C[0x14];
    /* 0x420 */ f32 prevInvMtx[3][4];
    /* 0x450 */ f32 invMtx[3][4];
    /* 0x480 */ f32 mtx[3][4];
    /* 0x4B0 */ u8 unk4B0[0x44];
    /* 0x4F4 */ HitRay *rays;
    /* 0x4F8 */ f32 scale;
    /* 0x4FC */ f32 defaultMass;
    /* 0x500 */ u8 unk500[0xC];
    /* 0x50C */ BikeColliderMotion force[2];
    /* 0x52C */ f32 unk52C;
} BikeColliderEx; /* size 0x530 */

/* Constructor of the collision part of a bike. Starts without a body, owner or contacts; the default mass is
 * 100. */
void *BikeCollider_ctor(BikeColliderEx *self) {
    s32 i;
    RaceVec3 a;
    RaceVec3 b;

    Mtx34_ctor(self->prevInvMtx);
    Mtx34_ctor(self->invMtx);
    Mtx34_ctor(self->mtx);
    self->ownerId = -1;
    self->body = NULL;
    self->activePointCount = 0;
    self->hitMask = 0;
    self->hitPower = 0.0f;
    self->rays = NULL;
    /* Room for 4 contacts with other bikes. */
    for (i = 0; i < 4; i++) {
        self->contact[i] = NULL;
        self->contactOwner[i] = -1;
        self->contactTimer[i] = 0;
    }
    /* No force is stored yet in the two force entries. */
    self->force[0].valid = 0;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    self->force[0].value.x = a.x;
    self->force[0].value.y = a.y;
    self->force[0].value.z = a.z;
    self->force[1].valid = 0;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    self->force[1].value.x = b.x;
    self->force[1].value.y = b.y;
    self->force[1].value.z = b.z;
    self->unk52C = 1.0f;
    self->scale = 1.0f;
    self->defaultMass = 100.0f;
    return self;
}
