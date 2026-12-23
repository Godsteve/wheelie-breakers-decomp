/* game/race1/race_bike_collision__80069460.c: BikeCollider_dtor. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 80069460 size 0x94 likely: destructor, deletes the ray array | live: ran only where expected */
#include "wb/race1.h"

/* Destructor of the collision part of a bike. Frees the rays; with mode above 0 the object itself too. */
void *BikeCollider_dtor(BikeCollider *self, s32 mode) {
    HitRay *rays;

    if (self != NULL) {
        rays = self->rays;
        if (rays != NULL) {
            if (rays != NULL) {
                /* The array begins 0x10 bytes earlier, where the compiler keeps its size. */
                operator_delete_array((u8 *)rays - 0x10);
            }
            self->rays = NULL;
        }
        Mtx34_dtor(self->mtx, -1);
        Mtx34_dtor(self->invMtx, -1);
        Mtx34_dtor(self->prevInvMtx, -1);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
