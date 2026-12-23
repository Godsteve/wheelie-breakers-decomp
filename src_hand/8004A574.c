s32 File_GetSize(void *file);

/* Returns the size of a monster model file in bytes. */
s32 RaceResource_GetMonsterModelSize(RaceResource *self, s32 card, s32 detail) {
    return File_GetSize(self->monsterModel[detail][card]);
}
