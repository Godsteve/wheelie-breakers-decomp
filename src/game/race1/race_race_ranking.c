/* game/race1/race_race_ranking.c  0x8004D914-0x8004DFC0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void *RaceManager_GetRacer(void *race, s32 racerNo);
void RaceManager_OnRacerFinish(void *race, s32 racerNo, s32 retired);
void RaceRanking_AddRetired(RaceRanking *self, s32 arg1, s32 arg2);
RaceVec3 RaceRanking_GetCourseDirection(RaceRanking *self, s32 racerNo);
f32 RaceRanking_GetCoursePosition(RaceRanking *self, s32 arg1);
s32 RaceRanking_GetFinishTime(RaceRanking *self, s32 arg1);
s32 RaceRanking_GetLapBonus(RaceRanking *self, s32 arg1);
s32 RaceRanking_GetPlace(RaceRanking *self, s32 arg1);
s32 RaceRanking_GetRacerAtPlace(RaceRanking *self, s32 arg1);
f32 RaceRanking_GetTotalDistance(RaceRanking *self, s32 racerNo);
void RaceRanking_Init(RaceRanking *self, s32 arg1, s32 arg2, s32 arg3);
void RaceRanking_SetDecidedFlag400(RaceRanking *self, s32 arg1);
void RaceRanking_SetTutorialStep(RaceRanking *self, s32 arg1);
void RaceRanking_Update(RaceRanking *self);
void RaceRanking_UpdateNormal(RaceRanking *self);
void RaceRanking_UpdatePositions(RaceRanking *self);
void RaceRanking_UpdateSurvival(RaceRanking *self);
void RaceRanking_UpdateTimeAttack(RaceRanking *self);
void RaceRanking_UpdateTutorialGoal(RaceRanking *self);
RaceRanking *RaceRanking_ctor(RaceRanking *self);
s32 RaceRanking_dtor(RaceRanking *self, s32 arg1);
void Racer_DrawCard(void *racer, s32 count, s32 a, s32 b);
void Racer_SetFinalLap(void *arg0);
f32 Stage_GetCourseDistance(Stage *stage, f32 coursePos);
f32 Stage_GetCourseLength(Stage *stage);
f32 Stage_GetGoalDistance(Stage *stage);
void __dl__FPv(s32 arg0);

/* 8004D914 size 0x18 likely: constructor of the 0x224 byte object at RaceManager +0x2C | live: ran only where expected */
RaceRanking *RaceRanking_ctor(RaceRanking *self) {
    self->setup = NULL;
    self->stage = NULL;
    self->race = NULL;
    self->tutorialStep = NULL;
    return self;
}

/* 8004D92C size 0x40 likely: destructor | live: ran only where expected */
s32 RaceRanking_dtor(RaceRanking *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}

/* 8004D96C size 0x10 likely: stores setup, stage, race | live: ran only where expected */
void RaceRanking_Init(RaceRanking *self, s32 arg1, s32 arg2, s32 arg3) {
    self->setup = (RaceSetup *) arg1;
    self->stage = (Stage *) arg2;
    self->race = (void *) arg3;
}

/* 8004D97C size 0x8 tested: stores tutorial step pointer +0xC | live: off: +0xC keeps the pointer of the old step; on: next step */
void RaceRanking_SetTutorialStep(RaceRanking *self, s32 arg1) {
    self->tutorialStep = (void *) arg1;
}

/* 8004D984 size 0x268 tested: clears laps, times, order | live: off at restart: laps stay */
typedef struct RankingData {
    RaceSetup *setup; /* 0x0 */
    Stage *stage; /* 0x4 */
    void *race; /* 0x8 RaceManager */
    void *tutorialStep; /* 0xC */
    s32 frame; /* 0x10 */
    s32 lap[8]; /* 0x14 */
    s32 maxLap[8]; /* 0x34 */
    f32 coursePos[8]; /* 0x54 */
    f32 progress[8]; /* 0x74 */
    f32 unk94[8];
    f32 prevProgress[8]; /* 0xB4 */
    s32 time[8]; /* 0xD4 */
    u32 flags[8]; /* 0xF4 1 new lap, 0x100 retired, 0x200 finished */
    RaceVec3 direction[8]; /* 0x114 */
    s32 racerAtPlace[8]; /* 0x174 */
    s32 place[8]; /* 0x194 */
    s32 retiredRacer[8]; /* 0x1B4 */
    s32 retiredCount; /* 0x1D4 */
    s32 finishedCount; /* 0x1D8 */
    s32 unk1DC[2];
    f32 startPos; /* 0x1E4 */
    f32 goalPos; /* 0x1E8 */
    s32 wait; /* 0x1EC */
    s32 lapTime[4]; /* 0x1F0 */
    s32 lapBonus[8]; /* 0x200 */
    u8 unk220;
} RankingData;
typedef struct TutorialStepView {
    u8 unk0[0x24];
    s16 startGrid;  /* 0x24 */
    u8 unk26[0x9C];
    s16 goalKind;   /* 0xC2 */
    s16 goalGrid;   /* 0xC4 */
} TutorialStepView;
void Stage_GetGridPosition(Stage *stage, s32 gridNo, RaceVec3 *pos, f32 *angle);
f32 Stage_FindCoursePosition(Stage *stage, const RaceVec3 *pos, RaceVec3 *direction, f32 lastPos);

/* Puts the ranking back to the start of a race: no laps, no times, and the places in the order of the racer
 * numbers. */
void RaceRanking_Reset(RankingData *self) {
    s32 i;

    self->frame = 0;
    for (i = 0; i < 8; i++) {
        self->lap[i] = 0;
        self->maxLap[i] = 0;
        /* -1 = not known yet. */
        self->coursePos[i] = -1.0f;
        self->progress[i] = -1.0f;
        self->unk94[i] = -1.0f;
        self->prevProgress[i] = -1.0f;
        self->time[i] = 0;
        self->racerAtPlace[i] = i;
        self->retiredRacer[i] = -1;
        self->flags[i] = 0;
        self->lapBonus[i] = 0;
    }
    self->retiredCount = 0;
    self->finishedCount = 0;
    self->unk1DC[0] = 0;
    self->unk1DC[1] = 0;
    for (i = 0; i < 8; i++) {
        /* place is the reverse table: racer number to place. */
        self->place[self->racerAtPlace[i]] = i;
    }
    /* In a tutorial, start and goal are places on the course grid. */
    if (self->tutorialStep != NULL) {
        RaceVec3 pos;
        f32 angle;
        TutorialStepView *step = self->tutorialStep;

        Stage_GetGridPosition(self->stage, step->startGrid, &pos, &angle);
        self->startPos = Stage_FindCoursePosition(self->stage, &pos, NULL, -1.0f);
        self->goalPos = self->startPos;
        step = self->tutorialStep;
        /* Only these kinds have a goal place of their own; otherwise the goal is the start. */
        if (step->goalKind == 0 || step->goalKind == 1 || step->goalKind == 4) {
            Stage_GetGridPosition(self->stage, step->goalGrid, &pos, &angle);
            self->goalPos = Stage_FindCoursePosition(self->stage, &pos, NULL, -1.0f);
        }
    }
    self->wait = 0;
    for (i = 0; i < 4; i++) {
        self->lapTime[i] = 0;
    }
    self->unk220 = 0;
}

/* 8004DBEC size 0xD0 tested: selects the update function by game mode | live: off: race clock +0x10 stands still */
/* Updates laps, places and finish once per frame with the rules of the game mode: 0 race, 1 survival, 2
 * tutorial, 3 time attack, 4 test ride. */
void RaceRanking_Update(RaceRanking *self) {
    void *racer;

    switch (self->setup->mode) {
    case 0:
        RaceRanking_UpdateNormal(self);
        break;
    case 1:
        RaceRanking_UpdateSurvival(self);
        break;
    case 2:
        RaceRanking_UpdateTutorialGoal(self);
        break;
    case 3:
        RaceRanking_UpdateTimeAttack(self);
        break;
    case 4:
        RaceRanking_UpdatePositions(self);
        /* Mode 4: only laps count. Flag 1 = a new lap has begun, which gives a card. */
        if (self->flags[0] & 1) {
            self->flags[0] &= ~1;
            racer = RaceManager_GetRacer(self->race, 0);
            if (self->lap[0] <= self->setup->lapCount) {
                Racer_DrawCard(racer, 1, 0, 1);
            }
        }
        break;
    }
    self->frame++;
}

/* 8004DCBC size 0x10 tested: reads order table +0x174 | live: forced 0: racer 0 on all 8 lines of the result */
s32 RaceRanking_GetRacerAtPlace(RaceRanking *self, s32 arg1) {
    return self->racerAtPlace[arg1];
}

/* 8004DCCC size 0x10 tested: reads time table +0xD4 | live: off: result shows ---- */
s32 RaceRanking_GetFinishTime(RaceRanking *self, s32 arg1) {
    return self->time[arg1];
}

/* 8004DCDC size 0x10 tested: reads place table +0x194 | live: forced 5: finish places +0x11C all become 5 */
s32 RaceRanking_GetPlace(RaceRanking *self, s32 arg1) {
    return self->place[arg1];
}

/* 8004DCEC size 0x1C likely: appends racer to +0x1B4, count +0x1D4 | live: not reached */
void RaceRanking_AddRetired(RaceRanking *self, s32 arg1, s32 arg2) {
    self->retiredRacer[arg1] = arg2;
    self->retiredCount += 1;
}

/* 8004DD08 size 0x18 tested: live test: Code: it is set for the last racer left when all others have retired, and for racers still driving when the time is up. Retired racers get 0x100 and finished ones 0x200. So the flag means t */
void RaceRanking_SetDecidedFlag400(RaceRanking *self, s32 arg1) {
    self->flags[arg1] |= 0x400;
}

/* 8004DD20 size 0xEC likely: lap count and course position turned into metres | live: ran only where expected */
/* Returns how far a racer has driven in the race, measured in course units from the goal line. It is used to
 * compare racers and to find out who is close to the goal. */
f32 RaceRanking_GetTotalDistance(RaceRanking *self, s32 racerNo) {
    f32 distance;
    f32 courseLength;

    if (racerNo < 0 || racerNo >= 8) {
        return 0.0f;
    }
    distance = 0.0f;
    courseLength = Stage_GetCourseLength(self->stage);
    /* Full laps plus the way on this lap. */
    distance += courseLength * self->lap[racerNo];
    distance += Stage_GetCourseDistance(self->stage, self->coursePos[racerNo]);
    /* The course counts from its own start, not from the goal line, so the distance to the goal line is taken off. */
    if (self->stage->goalCoursePos <= self->coursePos[racerNo]) {
        distance -= Stage_GetGoalDistance(self->stage);
    } else {
        distance += courseLength - Stage_GetGoalDistance(self->stage);
    }
    return distance;
}

/* 8004DE0C size 0x10 tested: reads +0x200 | live: forced 40: line Lap Time Standings Bonus shows 40BP, total 50BP */
s32 RaceRanking_GetLapBonus(RaceRanking *self, s32 arg1) {
    return self->lapBonus[arg1];
}

/* 8004DE1C size 0x10 tested: reads +0x54 | live: +0x54 steps by 1 each segment: 227.5 and 52.1 m driven for segments of 228.0 and 50.5 m; lap counts at 1.517, goal is at 1.52 */
f32 RaceRanking_GetCoursePosition(RaceRanking *self, s32 arg1) {
    return self->coursePos[arg1];
}

/* 8004DE2C size 0x24 likely: copies direction vector +0x114 | live: ran only where expected */
/* Returns the direction of the course at the place of this racer. */
RaceVec3 RaceRanking_GetCourseDirection(RaceRanking *self, s32 racerNo) {
    return self->direction[racerNo];
}

/* 8004DE50 size 0x170 tested: normal race: order and finish | live: off: nobody finishes */
#define Racer_DrawCard ((void (*)(void *racer, s32 count, s32 first, s32 show))Racer_DrawCard)
#define RaceManager_GetRacer ((s32 (*)(RaceManager *self, s32 arg1))RaceManager_GetRacer)
/* Rules of the normal race: who has done all laps has finished, and every new lap gives a card. */
void RaceRanking_UpdateNormal(RaceRanking *self) {
    s32 racerCount;
    s32 i;

    RaceRanking_UpdatePositions(self);
    racerCount = ((RaceManager *)self->race)->racerCount;
    for (i = 0; i < racerCount; i++) {
        s32 racerNo = self->racerAtPlace[i];

        /* Look at the racers in race order, so that two who finish in the same frame get the right places. Flags: 0x100 retired, 0x200 finished, 0x400 decided. */
        if (self->lap[racerNo] > self->setup->lapCount && self->time[racerNo] == 0 && !(self->flags[racerNo] & 0x400) && !(self->flags[racerNo] & 0x100) && !(self->flags[racerNo] & 0x200)) {
            /* Fix his time and place. */
            self->time[racerNo] = self->frame;
            self->racerAtPlace[self->finishedCount] = racerNo;
            self->place[racerNo] = self->finishedCount;
            self->finishedCount++;
            RaceManager_OnRacerFinish(self->race, racerNo, 0);
            self->flags[racerNo] |= 0x200;
            self->flags[racerNo] &= ~1;
        }
    }
    for (i = 0; i < racerCount; i++) {
        /* Flag 1 = a new lap has begun. */
        if (self->flags[i] & 1) {
            void *racer = RaceManager_GetRacer(self->race, i);

            if (self->setup->lapCount == self->lap[i]) {
                Racer_SetFinalLap(racer);
            }
            self->flags[i] &= ~1;
            if (self->lap[i] <= self->setup->lapCount) {
                s32 first = 0;

                /* The card for the first lap is drawn without the voice line. */
                if (self->lap[i] == 1) {
                    first = 1;
                }
                Racer_DrawCard(racer, 1, first, 1);
            }
        }
    }
}
#undef Racer_DrawCard
#undef RaceManager_GetRacer
