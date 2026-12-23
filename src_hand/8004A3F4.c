void *File_GetData(void *file);

/* Returns the rider model of a racer. detail is 0 or 1. */
void *RaceResource_GetRiderModel(RaceResource *self, s32 entry, s32 detail) {
    return File_GetData(self->riderModel[detail][entry]);
}
