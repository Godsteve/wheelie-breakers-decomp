void *File_GetData(void *file);

/* Returns a monster model. entry is the number of the monster in the resource list, detail is 0 or 1. */
void *RaceResource_GetMonsterModel(RaceResource *self, s32 entry, s32 detail) {
    return File_GetData(self->monsterModel[detail][entry]);
}
