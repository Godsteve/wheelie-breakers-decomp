/* game/race1/race_race_manager_2_part3.c  0x80041218-0x80041544. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 RaceManager_GetFinishPlace(s32 arg0, s32 arg1);
s16 RaceManager_GetMaxMonsterAttack(RaceManager *self);
u8 RaceManager_GetSetupFlag29(void **arg0);
u8 RaceManager_IsSummonCameraEnabled(void **arg0);
void RaceManager_OnPlayerDown(void);
void RaceManager_UpdateBestLapTime(RaceManager *self, u32 time, s32 lap);
void RaceManager_UpdateLapTimeHud(RaceManager *self, u32 *lapTimes, u32 totalTime);
void RaceTimeHud_SetFastestLap(void *self, f32 time);
void RaceTimeHud_SetLapColor(void *self, s32 lap, u8 r, u8 g, u8 b, u8 a);
void RaceTimeHud_SetLapTime(void *self, s32 lap, f32 time);
void RaceTimeHud_SetTotalTime(void *self, f32 time);
s16 Racer_GetMonsterAttack(void *racer);
void SoundManager_Play(void *self, u32 soundId, void *a, s32 b, s32 c, f32 volume, f32 pitch);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8;

/* 80041218 size 0x4 tested: live test: By code: the only call is in Racer_StartDown, inside if (self->isHuman). The function is empty, so the name describes when it is called. It fits OnRacerFinish and OnTutorialGoal. | was Race */
void RaceManager_OnPlayerDown(void) {

}

/* 8004121C size 0x84 guess: maximum of 8002A3B0 over all racers | live: ran only where expected */
/* Returns the attack of the strongest monster in the race, or 0 when there is none. */
s16 RaceManager_GetMaxMonsterAttack(RaceManager *self) {
    s16 maxAttack = 0;
    s16 attack;
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        attack = Racer_GetMonsterAttack(self->racers[i]);
        if (attack > maxAttack) {
            maxAttack = attack;
        }
    }
    return maxAttack;
}

/* 800412A0 size 0x10 tested: live test: By code: +11C is written to cupResult by the result menu and is already typed as finishPlace[8] in 80043C08. The only caller passes the value to GameData_SetResultRank. I did not repeat the */
s32 RaceManager_GetFinishPlace(s32 arg0, s32 arg1) {
    return M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x11C);
}

/* 800412B0 size 0xA8 likely: sends lap times from the ranking object to the HUD | live: ran only where expected */
/* Shows the three lap times and the total time on the display. */
void RaceManager_UpdateLapTimeHud(RaceManager *self, u32 *lapTimes, u32 totalTime) {
    void *timeHud = self->hud->part7C;
    s32 i;

    for (i = 0; i < 3; i++) {
        RaceTimeHud_SetLapTime(timeHud, i, lapTimes[i]);
    }
    RaceTimeHud_SetTotalTime(timeHud, totalTime);
}

/* 80041358 size 0x10C tested: compares lap time with +0x140 and plays sound 0x4F4 on a new record | live: time attack: best 246, 180, stays 180 after a slower lap; one call a lap */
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

/* 80041464 size 0xC8 tested: compares total time with +0x144 and the saved record | live: time attack: called once at the end, +0x144 = 666 = sum of the laps */
typedef struct StageRecords {
    /* 0x000 */ u8 unk0[0x8A8];
    /* 0x8A8 */ u32 bestTotalTime[1];
} StageRecords;
extern void *gGameData;
StageRecords *GameData_GetActiveSlot(void *gameData);
void RaceTimeHud_SetFastestTotal(void *self, f32 time);

/* Checks the total time against the best one so far. If it also beats the record of this course in the save
 * slot, it is stored there and shown in red. */
void RaceManager_UpdateBestTotalTime(RaceManager *self, u32 time) {
    void *timeHud;
    StageRecords *records;

    if (self->bestTotalTime == 0 || (u32)self->bestTotalTime > time) {
        self->bestTotalTime = time;
        timeHud = self->hud->part7C;
        RaceTimeHud_SetFastestTotal(timeHud, time);
        /* 0 in the save slot means that there is no record yet. */
        records = GameData_GetActiveSlot(gGameData);
        if (records->bestTotalTime[self->setup->stageNo] == 0 || (u32)self->bestTotalTime < records->bestTotalTime[self->setup->stageNo]) {
            records->bestTotalTime[self->setup->stageNo] = self->bestTotalTime;
            RaceTimeHud_SetTotalColor(timeHud, 0xFF, 0, 0, 0xFF);
            /* Remembered for the screens after the race. */
            self->newRecord = 1;
        }
    }
}

/* 8004152C size 0xC tested: returns setup byte +0x29 | live: setup+0x29 set 0: TryDestinyDraw stops after this call, SearchDeck 0; set 1: SearchDeck 1 */
u8 RaceManager_GetSetupFlag29(void **arg0) {
    return M2C_FIELD(*arg0, u8 *, 0x29);
}

/* 80041538 size 0xC tested: returns setup byte +0x2A, checked before every summon camera start | live: off: summon without summon camera */
u8 RaceManager_IsSummonCameraEnabled(void **arg0) {
    return M2C_FIELD(*arg0, u8 *, 0x2A);
}
