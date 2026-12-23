typedef struct RaceVec2 { f32 x, z; } RaceVec2;

/* Returns the largest x and z of the bike's bounds, counting both the last frame and this one. */
RaceVec2 BikeCollider_GetSweptMax(BikeCollider *self) {
    RaceVec2 result;

    result.x = self->prevMax.x > self->boundsMax.x ? self->prevMax.x : self->boundsMax.x;
    result.z = self->prevMax.z > self->boundsMax.z ? self->prevMax.z : self->boundsMax.z;
    return result;
}
