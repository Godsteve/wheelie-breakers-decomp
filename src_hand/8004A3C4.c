void *File_GetData(void *file);

/* Returns the bike model of a racer. detail is 0 or 1. */
void *RaceResource_GetBikeModel(RaceResource *self, s32 entry, s32 detail) {
    return File_GetData(self->bikeModel[detail][entry]);
}
