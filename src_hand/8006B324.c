typedef struct RaceVec2 { f32 x, z; } RaceVec2;

/* Returns the smallest x and z of the bike's bounds, counting both the last frame and this one. */
RaceVec2 BikeCollider_GetSweptMin(BikeCollider *self) {
    RaceVec2 result;

    result.x = self->prevMin.x < self->boundsMin.x ? self->prevMin.x : self->boundsMin.x;
    result.z = self->prevMin.z < self->boundsMin.z ? self->prevMin.z : self->boundsMin.z;
    return result;
}
