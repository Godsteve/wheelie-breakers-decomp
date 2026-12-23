/* Returns a new running number each time. */
s32 RaceManager_NextSerial(RaceManager *self) {
    return self->serial++;
}
