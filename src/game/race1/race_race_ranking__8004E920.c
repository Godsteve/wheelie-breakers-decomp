/* game/race1/race_race_ranking__8004E920.c: RaceRanking_UpdateTimeAttack. Belongs to game/race1/race_race_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 8004E920 size 0x164 likely: time attack: lap times and record | live: ran only where expected */
#include "wb/race1.h"

typedef struct RaceRankingEx {
    /* 0x000 */ RaceSetup *setup;
    /* 0x004 */ Stage *stage;
    /* 0x008 */ void *race;
    /* 0x00C */ void *tutorialStep;
    /* 0x010 */ s32 frame;
    /* 0x014 */ s32 lap[8];
    /* 0x034 */ s32 maxLap[8];
    /* 0x054 */ u8 unk54[0x80];
    /* 0x0D4 */ s32 time[8];
    /* 0x0F4 */ s32 flags[8];
    /* 0x114 */ u8 unk114[0xDC];
    /* 0x1F0 */ s32 lapTime[3];
    /* 0x1FC */ s32 lapStartTime;
    /* 0x200 */ s32 lapBonus[8];
    /* 0x220 */ u8 finished;
} RaceRankingEx;
void RaceRanking_UpdatePositions(RaceRankingEx *self);
void RaceManager_UpdateBestLapTime(void *race, u32 time, s32 lap);
void RaceManager_UpdateBestTotalTime(void *race, u32 time);
void RaceManager_OnRacerFinish(void *race, s32 racerNo, s32 a);
void *RaceManager_GetRacer(void *race, s32 racerNo);
void Racer_DrawCard(void *racer, s32 count, s32 a, s32 b);
void RaceManager_UpdateLapTimeHud(void *race, s32 *lapTimes, s32 time);

/* Rules of the time attack: takes the time of three laps and the total time and looks for new records. */
void RaceRanking_UpdateTimeAttack(RaceRankingEx *self) {
    void *racer;

    RaceRanking_UpdatePositions(self);
    if (self->finished) {
        return;
    }
    /* The clock starts with the first pass over the goal line. */
    if (self->maxLap[0] > 0) {
        if (self->maxLap[0] - 1 < 3) {
            /* Time of the running lap, for the display. */
            self->lapTime[self->maxLap[0] - 1] = self->time[0] - self->lapStartTime;
        }
        /* Flag 1 = a new lap has begun: the last lap time is final. */
        if (self->flags[0] & 1) {
            self->flags[0] &= ~1;
            if (self->lap[0] > 1) {
                self->lapTime[self->lap[0] - 2] = self->time[0] - self->lapStartTime;
                RaceManager_UpdateBestLapTime(self->race, self->lapTime[self->lap[0] - 2], self->lap[0] - 2);
            }
            self->lapStartTime = self->time[0];
            if (self->lap[0] - 1 < 3) {
                self->lapTime[self->lap[0] - 1] = self->time[0] - self->lapStartTime;
            }
            /* Three laps are done: finish. */
            if (self->lap[0] > 3) {
                RaceManager_UpdateBestTotalTime(self->race, self->time[0]);
                RaceManager_OnRacerFinish(self->race, 0, 0);
                self->finished = 1;
            }
            racer = RaceManager_GetRacer(self->race, 0);
            if (self->lap[0] <= self->setup->lapCount) {
                Racer_DrawCard(racer, 1, 0, 1);
            }
        }
        RaceManager_UpdateLapTimeHud(self->race, self->lapTime, self->time[0]);
        self->time[0]++;
    }
}
