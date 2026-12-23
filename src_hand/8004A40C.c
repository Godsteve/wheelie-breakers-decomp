/* Returns the texture resource for the rider of a racer. detail is 0 or 1. */
void *RaceResource_GetRiderTexture(RaceResource *self, s32 entry, s32 detail) {
    return self->riderTexture[detail][entry];
}
