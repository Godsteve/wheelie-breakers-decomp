/* game/race1/race_bike_collision_part3.c  0x80069904-0x80069C10. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void BikeCollider_ClearPointPartners(BikeCollider *self);

/* 80069904 size 0x2E0 tested: box matrix from offset and size, keeps the inverse of the last one | live: off: collision points stay behind the bike */
#pragma use_lmw_stmw off
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
void Mtx34_SetScale(Mtx34f *self, const RaceVec3 *scale);
Mtx34f *Mtx34_MultAssign(Mtx34f *self, const Mtx34f *other);
void Mtx34_Translate(Mtx34f *self, const RaceVec3 *trans);
void Mtx34_Scale(Mtx34f *self, const RaceVec3 *scale);
void Mtx34_MultVec(RaceVec3 *out, const Mtx34f *self, const RaceVec3 *vec);
void Mtx34_Inverse(Mtx34f *self);
void BikeCollider_RemoveContact(BikeCollider *self, s32 index);

/* new place of the box; restart: the last matrix is no longer the way that it came */
void BikeCollider_SetTransform(BikeCollider *self, const Mtx34f *mtx, s32 restart) {
    RaceVec3 result;
    RaceVec3 result2;
    RaceVec3 scale;
    RaceVec3 axisX;
    RaceVec3 axisZ;
    RaceVec3 none;
    RaceVec3 zero;
    RaceVec3 zero2;
    u32 i;
    s32 j;
    f32 size;

    if (restart == 0) {
        *(Mtx34f *)self->prevInvMtx = *(Mtx34f *)self->invMtx;
    }
    *(Mtx34f *)self->mtx = *mtx;
    size = self->scale;
    scale.x = size;
    scale.y = size;
    scale.z = size;
    Mtx34_SetScale((Mtx34f *)self->invMtx, &scale);
    Mtx34_MultAssign((Mtx34f *)self->invMtx, mtx);
    Mtx34_Translate((Mtx34f *)self->invMtx, &self->offset);
    Mtx34_Scale((Mtx34f *)self->invMtx, &self->size);
    axisX.x = 1.0f;
    axisX.y = 0.0f;
    axisX.z = 0.0f;
    Mtx34_MultVec(&result, (Mtx34f *)self->invMtx, &axisX);
    axisZ.x = 0.0f;
    axisZ.y = 0.0f;
    axisZ.z = 1.0f;
    Mtx34_MultVec(&result2, (Mtx34f *)self->invMtx, &axisZ);
    Mtx34_Inverse((Mtx34f *)self->invMtx);
    if (restart != 0) {
        *(Mtx34f *)self->prevInvMtx = *(Mtx34f *)self->invMtx;
    }
    for (i = 0; i < self->pointCount; i++) {
        none.x = 0.0f; none.y = 0.0f; none.z = 0.0f;
        self->points[i].response.x = none.x;
        self->points[i].response.y = none.y;
        self->points[i].response.z = none.z;
        self->points[i].partner = NULL;
    }
    self->hitMask = 0;
    self->prevImpactPower = self->impactPower;
    self->impactPower = 0.0f;
    zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
    self->push.x = zero.x;
    self->push.y = zero.y;
    self->push.z = zero.z;
    self->hitPower = 0.0f;
    for (j = 0; j < 4; j++) {
        if (self->contact[j] != NULL && --self->contactTimer[j] <= 0) {
            BikeCollider_RemoveContact(self, j);
        }
    }
    if (self->hitTimer > 0) {
        self->hitTimer--;
    }
    zero2.x = 0.0f; zero2.y = 0.0f; zero2.z = 0.0f;
    ((RaceVec3 *)self->unk500)->x = zero2.x;
    ((RaceVec3 *)self->unk500)->y = zero2.y;
    ((RaceVec3 *)self->unk500)->z = zero2.z;
}

/* 80069BE4 size 0x2C likely: clears the partner pointer of every point | live: ran only where expected */
/* Forgets for every test point which other bike it touched. */
void BikeCollider_ClearPointPartners(BikeCollider *self) {
    u32 i;

    for (i = 0; i < self->activePointCount; i++) {
        self->points[i].partner = NULL;
    }
}
