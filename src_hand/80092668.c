void RaceManager_DrawEffects(void *race);

/* Draws the effects of the race in a second pass, once the race is running (state 1). */
s32 CRaceGameTask_OnDraw2(void *self) {
    switch (M2C_FIELD(self, s32 *, 0x1C)) {
    case 0:
        break;
    case 1:
        RaceManager_DrawEffects(M2C_FIELD(self, void **, 0x14));
        break;
    }
    return 0;
}
