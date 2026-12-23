extern const s32 lbl_80253DB0[]; /* music per course */

/* Prepares a versus race: game mode 2 and the starting order. */
void GameData_SetupVersus(GameData *self) {
    s32 i;

    self->gameMode = 2;
    for (i = 0; i < self->racerCount; i++) {
        /* The start order is turned around: racer 0 starts last. */
        self->startRank[i] = self->racerCount - i - 1;
    }
    /* No music chosen: take the normal music of the course. */
    if (self->bgm < 0) {
        self->bgm = lbl_80253DB0[self->course];
    }
}
