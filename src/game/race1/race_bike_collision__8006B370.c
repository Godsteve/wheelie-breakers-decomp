/* game/race1/race_bike_collision__8006B370.c: BikeCollider_GetSweptMax. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006B370 size 0x4C likely: max of last and new bounds, x and z | live: ran only where expected */
#include "wb/race1.h"

typedef struct RaceVec2 { f32 x, z; } RaceVec2;

/* Returns the largest x and z of the bike's bounds, counting both the last frame and this one. */
RaceVec2 BikeCollider_GetSweptMax(BikeCollider *self) {
    RaceVec2 result;

    result.x = self->prevMax.x > self->boundsMax.x ? self->prevMax.x : self->boundsMax.x;
    result.z = self->prevMax.z > self->boundsMax.z ? self->prevMax.z : self->boundsMax.z;
    return result;
}
