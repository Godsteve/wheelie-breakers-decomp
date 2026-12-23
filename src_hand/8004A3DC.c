/* Returns the texture resource for the bike of a racer. detail is 0 or 1. */
void *RaceResource_GetBikeTexture(RaceResource *self, s32 entry, s32 detail) {
    return self->bikeTexture[detail][entry];
}
