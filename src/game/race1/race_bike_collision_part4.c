/* game/race1/race_bike_collision_part4.c  0x8006B324-0x8006B370. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 8006B324 size 0x4C likely: min of last and new bounds, x and z | live: ran only where expected */
typedef struct RaceVec2 { f32 x, z; } RaceVec2;

/* Returns the smallest x and z of the bike's bounds, counting both the last frame and this one. */
RaceVec2 BikeCollider_GetSweptMin(BikeCollider *self) {
    RaceVec2 result;

    result.x = self->prevMin.x < self->boundsMin.x ? self->prevMin.x : self->boundsMin.x;
    result.z = self->prevMin.z < self->boundsMin.z ? self->prevMin.z : self->boundsMin.z;
    return result;
}
