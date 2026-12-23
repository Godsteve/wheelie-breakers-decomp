/* game/race1/race_race_ranking__8004DFC0.c: RaceRanking_UpdateSurvival. Belongs to game/race1/race_race_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 8004DFC0 size 0x5D0 tested: elimination race: last racer retires | live: off: no elimination */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RankRacer {
    u8 unk0[0x42C];
    RaceVec3 pos;      /* 0x42C */
    RaceVec3 velocity; /* 0x438 */
    u8 unk444[0x15C];
    u32 tutorialFlags; /* 0x5A0 */
} RankRacer;
typedef struct RankRace {
    u8 unk0[0xDC];
    s32 racerCount; /* 0xDC */
} RankRace;
typedef struct TutorialGoalView {
    u8 unk0[0xC2];
    s16 goalKind; /* 0xC2 */
    s16 goalGrid; /* 0xC4 */
    s16 timeLimit; /* 0xC6 */
} TutorialGoalView;
typedef struct RankingData {
    RaceSetup *setup; /* 0x0 */
    Stage *stage; /* 0x4 */
    RankRace *race; /* 0x8 RaceManager */
    TutorialGoalView *tutorialStep; /* 0xC */
    s32 frame; /* 0x10 */
    s32 lap[8]; /* 0x14 */
    s32 maxLap[8]; /* 0x34 */
    f32 coursePos[8]; /* 0x54 */
    f32 progress[8]; /* 0x74 */
    f32 bestProgress[8]; /* 0x94 */
    f32 prevProgress[8]; /* 0xB4 */
    s32 time[8]; /* 0xD4 */
    u32 flags[8]; /* 0xF4 1 new lap, 0x100 retired, 0x200 finished */
    RaceVec3 direction[8]; /* 0x114 */
    s32 racerAtPlace[8]; /* 0x174 */
    s32 place[8]; /* 0x194 */
    s32 retiredRacer[8]; /* 0x1B4 */
    s32 retiredCount; /* 0x1D4 */
    s32 finishedCount; /* 0x1D8 */
    s32 damageLap; /* 0x1DC */
    s32 damagePlace; /* 0x1E0 */
    f32 startPos; /* 0x1E4 */
    f32 goalPos; /* 0x1E8 */
    s32 wait; /* 0x1EC */
    s32 lapTime[4]; /* 0x1F0 */
    s32 lapBonus[8]; /* 0x200 */
    u8 unk220;
} RankingData;

RankRacer *RaceManager_GetRacer(RankRace *race, s32 racerNo);
f32 Stage_GetCourseSegmentCount(Stage *stage);
f32 Stage_FindCoursePosition(Stage *stage, const RaceVec3 *pos, RaceVec3 *direction, f32 lastPos);
u32 Racer_GetFlags(RankRacer *racer);
s16 Racer_GetLifePoints(RankRacer *racer);
void Racer_SetRank(RankRacer *racer, s32 rank);
f32 Vec3_Length(RaceVec3 v);
extern const s16 lbl_8024E620[8]; /* damage for each place */
void RaceRanking_UpdatePositions(RankingData *self);
void RaceManager_OnRacerFinish(RankRace *race, s32 racerNo, s32 retired);
void Racer_DamageWithMessage(RankRacer *racer, s16 damage);
void Racer_SetFinalLap(RankRacer *racer);
void Racer_DrawCard(RankRacer *racer, s32 normalDraw, s32 instant, s32 useBonus);

static inline s32 GetRacerCount(RankRace *race) {
    return race->racerCount;
}

/* Rules of the survival race. When the leader starts a new lap, all others lose life points, and more the
 * further back they are. A racer without life points is out. */
void RaceRanking_UpdateSurvival(RankingData *self) {
    s32 count;
    s32 i;
    s32 j;

    RaceRanking_UpdatePositions(self);
    count = GetRacerCount(self->race);
    for (i = 0; i < count; i++) {
        /* Has the leader begun the next lap? If he has no life points at that moment, the next place counts instead. */
        if ((self->flags[i] & 1) && self->place[i] <= self->damagePlace && self->lap[i] > 1 && self->damageLap + 2 == self->lap[i]) {
            RankRacer *racer = RaceManager_GetRacer(self->race, i);

            if (!(Racer_GetFlags(racer) & 2)) {
                if (Racer_GetLifePoints(racer) > 0) {
                    {
                        s32 j;

                        for (j = 1; j < count; j++) {
                            RankRacer *target = RaceManager_GetRacer(self->race, self->racerAtPlace[j]);

                            /* Damage for places 2 to 8: 1000, 1500, 2000, 2500, 3000, 3500, 4000. */
                            Racer_DamageWithMessage(target, lbl_8024E620[j]);
                        }
                    }
                    self->damagePlace = 0;
                    self->damageLap++;
                } else {
                    self->damagePlace++;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        s32 racerNo = self->racerAtPlace[i];

        /* Racers who have done all laps and are still alive have finished. */
        if (self->lap[racerNo] > self->setup->lapCount && self->time[racerNo] == 0 && !(self->flags[racerNo] & 0x100) && !(self->flags[racerNo] & 0x400) && !(self->flags[racerNo] & 0x200) &&
            Racer_GetLifePoints(RaceManager_GetRacer(self->race, racerNo)) > 0) {
            self->time[racerNo] = self->frame;
            self->racerAtPlace[self->finishedCount] = racerNo;
            self->place[racerNo] = self->finishedCount;
            self->finishedCount++;
            RaceManager_OnRacerFinish(self->race, racerNo, 0);
            self->flags[racerNo] |= 0x200;
            self->flags[racerNo] &= ~1;
        }
    }
    {
        s32 i;

        for (i = 0; i < count; i++) {
            /* Every new lap gives a card. */
            if (self->flags[i] & 1) {
                RankRacer *racer = RaceManager_GetRacer(self->race, i);

                if (self->setup->lapCount == self->lap[i]) {
                    Racer_SetFinalLap(racer);
                }
                self->flags[i] &= ~1;
                if (self->lap[i] <= self->setup->lapCount) {
                    s32 instant = 0;

                    if (self->lap[i] == 1) {
                        instant = 1;
                    }
                    Racer_DrawCard(racer, 1, instant, 1);
                }
            }
        }
    }
    {
        s32 i;

        /* Racers who are out (racer flag 0x400) get the last free place, starting from the back. */
        for (i = count - self->retiredCount - 1; i >= 0; i--) {
            s32 racerNo = self->racerAtPlace[i];

            if (!(self->flags[racerNo] & 0x100) && (Racer_GetFlags(RaceManager_GetRacer(self->race, racerNo)) & 0x400)) {
                s32 last;
            s32 j;

                self->time[racerNo] = self->frame;
                self->flags[racerNo] |= 0x100;
                self->retiredRacer[self->retiredCount++] = racerNo;
                last = count - self->retiredCount;
                /* All racers behind him move up one place. */
                for (j = self->place[racerNo]; j < last; j++) {
                    self->racerAtPlace[j] = self->racerAtPlace[j + 1];
                }
                self->racerAtPlace[last] = racerNo;
                for (j = 0; j < count; j++) {
                    self->place[self->racerAtPlace[j]] = j;
                }
                {
                    s32 j;

                    for (j = 0; j < count; j++) {
                        Racer_SetRank(RaceManager_GetRacer(self->race, j), self->place[j]);
                    }
                }
                RaceManager_OnRacerFinish(self->race, racerNo, 1);
            }
        }
    }
}
