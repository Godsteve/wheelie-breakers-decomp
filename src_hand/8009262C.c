void RaceManager_Draw(void *race);

/* Draws the race once it is running (state 1). */
s32 CRaceGameTask_OnDraw(void *self) {
    switch (M2C_FIELD(self, s32 *, 0x1C)) {
    case 0:
        break;
    case 1:
        RaceManager_Draw(M2C_FIELD(self, void **, 0x14));
        break;
    }
    return 0;
}
