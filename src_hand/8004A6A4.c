void *File_GetData(void *file);

/* Returns the priority table of a card profile for computer racers, or NULL if this profile was not loaded. */
void *RaceResource_GetAICardPriority(RaceResource *self, s32 profile) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (profile == self->aiCardProfile[i]) {
            return File_GetData(self->aiCardPriority[i]);
        }
    }
    return NULL;
}
