/* Returns the texture resource of a monster. detail is 0 or 1. */
void *RaceResource_GetMonsterTexture(RaceResource *self, s32 entry, s32 detail) {
    return self->monsterTexture[detail][entry];
}
