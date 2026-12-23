/* the first of the 50 shots that is not in use, NULL when all are flying */
void *RaceManager_FindFreeShot(RaceManager *self) {
    s32 i;

    for (i = 0; i < 50; i++) {
        if (Shot_IsFree(self->shots + i * 0x140)) {
            return self->shots + i * 0x140;
        }
    }
    return NULL;
}
