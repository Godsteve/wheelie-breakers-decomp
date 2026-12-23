void RaceTimeHud_SetLapTime(void *self, s32 lap, f32 time);
void RaceTimeHud_SetTotalTime(void *self, f32 time);

/* Shows the three lap times and the total time on the display. */
void RaceManager_UpdateLapTimeHud(RaceManager *self, u32 *lapTimes, u32 totalTime) {
    void *timeHud = self->hud->part7C;
    s32 i;

    for (i = 0; i < 3; i++) {
        RaceTimeHud_SetLapTime(timeHud, i, lapTimes[i]);
    }
    RaceTimeHud_SetTotalTime(timeHud, totalTime);
}
