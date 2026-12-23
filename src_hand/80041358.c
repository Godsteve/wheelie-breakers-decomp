extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* 1.0f, default volume */
void RaceTimeHud_SetFastestLap(void *self, f32 time);
void RaceTimeHud_SetLapColor(void *self, s32 lap, u8 r, u8 g, u8 b, u8 a);
void SoundManager_Play(void *self, u32 soundId, void *a, s32 b, s32 c, f32 volume, f32 pitch);

/* Checks a lap time against the fastest lap and stores a new best one. The best lap is shown in red, the others
 * in white. A best time of 0 means there is none yet. */
void RaceManager_UpdateBestLapTime(RaceManager *self, u32 time, s32 lap) {
    void *timeHud = self->hud->part7C;
    s32 i;

    if (self->bestLapTime == 0 || (u32)self->bestLapTime > time) {
        self->bestLapTime = time;
        RaceTimeHud_SetFastestLap(timeHud, time);
        /* Timer in frames: the lap sound is played again when it reaches 10 and 0. */
        *(s32 *)&self->unk11C[0x20] = 21;
        for (i = 0; i < 3; i++) {
            if (i == lap) {
                RaceTimeHud_SetLapColor(timeHud, i, 0xFF, 0, 0, 0xFF);
            } else {
                RaceTimeHud_SetLapColor(timeHud, i, 0xFF, 0xFF, 0xFF, 0xFF);
            }
        }
    }
    /* Lap sound, but not during a replay. */
    if (self->replayMode == 0) {
        SoundManager_Play(gSoundManager, 0x4F4, 0, 0, 0, lbl_803B2FA8, 1.0f);
    }
}
