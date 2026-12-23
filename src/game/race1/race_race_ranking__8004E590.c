/* game/race1/race_race_ranking__8004E590.c: RaceRanking_UpdateTutorialGoal. Belongs to game/race1/race_race_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 8004E590 size 0x390 proven: switch over the step goal type (step +0xC2, table 802681C0) */
#include "wb/race1.h"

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
void RaceManager_OnTutorialTimeOver(RankRace *race);
void RaceManager_OnTutorialGoal(RankRace *race);

extern const f32 lbl_803B2E40;

/* Checks whether the goal of a tutorial step has been reached. The kind of goal comes from the step; most of
 * them wait 120 frames before the step ends. */
void RaceRanking_UpdateTutorialGoal(RankingData *self) {
    f32 length;
    s32 count;
    s32 i;

    /* Time limit of the step. */
    if ((u32)self->frame >= self->tutorialStep->timeLimit) {
        RaceManager_OnTutorialTimeOver(self->race);
    }
    length = Stage_GetCourseSegmentCount(self->stage);
    count = self->race->racerCount;
    for (i = 0; i < count; i++) {
        RankRacer *racer = RaceManager_GetRacer(self->race, i);
        RaceVec3 racerPos = racer->pos;
        /* Work out how far both racers have come from the start. The value is kept between minus half and plus one course length. */
        f32 pos = Stage_FindCoursePosition(self->stage, &racerPos, NULL, self->coursePos[i]);

        self->progress[i] = pos - self->startPos;
        if (self->progress[i] < 0.0f) {
            self->progress[i] += length;
            if (self->progress[i] > length / 2.0f) {
                self->progress[i] -= length;
            }
        }
        /* Keep the best value, but not when it jumps by more than half a course. */
        if (self->progress[i] >= self->bestProgress[i]) {
            f32 gain = self->progress[i] - self->bestProgress[i];

            if (gain < length / 2.0f || self->bestProgress[i] < 0.0f) {
                self->bestProgress[i] = self->progress[i];
            }
        }
        self->coursePos[i] = pos;
    }
    /* The places are fixed: the player is first. */
    self->racerAtPlace[0] = 0;
    self->racerAtPlace[1] = 1;
    self->place[0] = 0;
    self->place[1] = 1;
    /* The goal was reached earlier; the wait is running. */
    if (self->wait > 0) {
        self->wait--;
        if (self->wait <= 0) {
            RaceManager_OnTutorialGoal(self->race);
        }
        return;
    }
    switch (self->tutorialStep->goalKind) {
        case 0: { /* reach the goal position */
            f32 distance = self->goalPos - self->startPos;

            if (distance < 0.0f) {
                distance += length;
            }
            if (self->bestProgress[0] > distance) {
                RaceManager_OnTutorialGoal(self->race);
            }
            break;
        }
        case 1: { /* stop behind the goal position */
            f32 distance = self->goalPos - self->startPos;

            if (distance < 0.0f) {
                distance += length;
            }
            if (self->bestProgress[0] > distance && Vec3_Length(RaceManager_GetRacer(self->race, 0)->velocity) < lbl_803B2E40) {
                RaceManager_OnTutorialGoal(self->race);
            }
            break;
        }
        /* 2 to 8: wait for an event that sets a bit in the player's tutorialFlags. Kinds 5 and 6 use the same bit. */
        case 2:
            if (RaceManager_GetRacer(self->race, 0)->tutorialFlags & 1) {
                self->wait = 120;
            }
            break;
        case 3:
            if (RaceManager_GetRacer(self->race, 0)->tutorialFlags & 2) {
                self->wait = 120;
            }
            break;
        case 4: { /* pass the goal position in the 0x20000 state */
            f32 distance = self->goalPos - self->startPos;

            if (distance < 0.0f) {
                distance += length;
            }
            if (self->bestProgress[0] > distance && (Racer_GetFlags(RaceManager_GetRacer(self->race, 0)) & 0x20000)) {
                RaceManager_OnTutorialGoal(self->race);
            }
            break;
        }
        case 5:
            if (RaceManager_GetRacer(self->race, 0)->tutorialFlags & 4) {
                self->wait = 120;
            }
            break;
        case 6:
            if (RaceManager_GetRacer(self->race, 0)->tutorialFlags & 4) {
                self->wait = 120;
            }
            break;
        case 7:
            if (RaceManager_GetRacer(self->race, 0)->tutorialFlags & 0x10) {
                self->wait = 120;
            }
            break;
        case 8:
            if (RaceManager_GetRacer(self->race, 0)->tutorialFlags & 0x20) {
                self->wait = 120;
            }
            break;
    }
}
