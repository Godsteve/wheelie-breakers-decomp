/* game/race1/race_race_ranking__8004EA84.c: RaceRanking_UpdatePositions. Belongs to game/race1/race_race_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 8004EA84 size 0x640 tested: course position, lap count and wrong way of every racer | live: off: +0x54 of all racers frozen; on: moves */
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
extern const s16 lbl_8024E630[3][7]; /* [race length][lap] */
extern const f32 lbl_803B2E44;
extern const f32 lbl_803B2E48;
extern const f32 lbl_803B2E28;
void Vec3_Normalize(RaceVec3 *out, const RaceVec3 *v);
f32 Vec3_Dot(RaceVec3 a, RaceVec3 b);
void Racer_SetLap(RankRacer *racer, s32 lap);
void *Racer_GetDuel(RankRacer *racer);
void Racer_SetWrongWay(RankRacer *racer, s32 wrongWay);
void RacerDuel_SetDestinyDrawThreshold(void *duel, s16 value);

static inline s32 GetRacerCount(RankRace *race) {
    return race->racerCount;
}

static inline f32 GetSpeed(RankRacer *racer) {
    return Vec3_Length(racer->velocity);
}

#pragma cplusplus on
extern "C" {
/* a vector class whose copies are member functions: they keep the second copy of the velocity */
class CVec3 {
public:
    f32 x, y, z;
    CVec3() {}
    CVec3 &operator=(const CVec3 &v) { *(RaceVec3 *)this = *(const RaceVec3 *)&v; return *this; }
    CVec3(const CVec3 &v) { *(RaceVec3 *)this = *(const RaceVec3 *)&v; }
    CVec3(const RaceVec3 &v) { *(RaceVec3 *)this = v; }
};
static inline s32 Stage_IsReversed(Stage *stage) {
    return stage->reversed;
}

/* Finds the place of all racers on the course, counts their laps, watches for the wrong way and sorts them into
 * race order. */
void RaceRanking_UpdatePositions(RankingData *self) {
    f32 goal = self->stage->goalCoursePos;
    f32 length = Stage_GetCourseSegmentCount(self->stage);
    s32 reversed = Stage_IsReversed(self->stage);
    s32 count = GetRacerCount(self->race);
    s32 i;
    s32 j;
    f32 limit;

    for (i = 0; i < count; i++) {
        RankRacer *racer = RaceManager_GetRacer(self->race, i);
        RaceVec3 pos = racer->pos;
        RaceVec3 direction;
        RaceVec3 moveDir;
        CVec3 velocityArg;
        CVec3 velocity;
        RaceVec3 courseDir;
        RaceVec3 courseArg;
        f32 dot;
        f32 coursePos = Stage_FindCoursePosition(self->stage, &pos, &direction, self->coursePos[i]);
        f32 lastProgress;
        f32 speed;

        /* On a reversed course the position counts the other way. */
        if (reversed) {
            coursePos = length - coursePos;
        }
        self->direction[i].x = direction.x;
        self->direction[i].y = direction.y;
        self->direction[i].z = direction.z;
        self->prevProgress[i] = self->progress[i];
        /* progress is the way since the goal line, from 0 to the length of the course. */
        self->progress[i] = coursePos - goal;
        if (self->progress[i] < 0.0f) {
            self->progress[i] += length;
        }
        lastProgress = self->coursePos[i] - goal;
        if (lastProgress < 0.0f) {
            lastProgress += length;
        }
        if (self->prevProgress[i] > 0.0f) {
            f32 moved = self->progress[i] - self->prevProgress[i];

            /* A jump by more than half a course means that the goal line was crossed: forward jump = driven back over it, so one lap less. */
            if (moved > 0.0f) {
                if (moved > length / 2.0f && self->lap[i] > 0) {
                    self->lap[i]--;
                }
            } else if (moved < 0.0f && moved < -(length / 2.0f)) {
                s32 row;
                s32 lap;
                void *duel;

                /* Crossed in the right direction. */
                self->lap[i]++;
                self->bestProgress[i] = self->progress[i];
                /* A lap reached for the first time. The first three places get a bonus of 50, 25 or 10 for it. */
                if (self->maxLap[i] < self->lap[i]) {
                    self->maxLap[i] = self->lap[i];
                    self->flags[i] |= 1;
                    if (self->lap[i] >= 2) {
                        if (self->place[i] == 0) {
                            self->lapBonus[i] += 50;
                        } else if (self->place[i] == 1) {
                            self->lapBonus[i] += 25;
                        } else if (self->place[i] == 2) {
                            self->lapBonus[i] += 10;
                        }
                    }
                }
                Racer_SetLap(racer, self->lap[i] - 1);
                duel = Racer_GetDuel(racer);
                /* The later the lap, the fewer points are needed for a Destiny Draw. The table has a row for 3 laps, one for 5 laps and one for all other numbers. */
                row = self->setup->lapCount == 3 ? 0 : self->setup->lapCount == 5 ? 1 : 2;
                lap = self->lap[i] - 1;
                if (lap < 0) {
                    lap = 0;
                } else if (lap >= 7) {
                    lap = 6;
                }
                RacerDuel_SetDestinyDrawThreshold(duel, lbl_8024E630[row][lap]);
            }
        }
        speed = GetSpeed(racer);
        velocity = *(CVec3 *)&racer->velocity;
        velocityArg = velocity;
        Vec3_Normalize(&moveDir, (RaceVec3 *)&velocityArg);
        courseArg = direction;
        Vec3_Normalize(&courseDir, &courseArg);
        direction.x = courseDir.x;
        direction.y = courseDir.y;
        direction.z = courseDir.z;
        dot = Vec3_Dot(moveDir, direction);
        /* Wrong way: faster than 2 and moving against the direction of the course. */
        Racer_SetWrongWay(racer, speed > lbl_803B2E44 && dot < 0.0f);
        self->coursePos[i] = coursePos;
    }
    {
        u8 used[8];
        s32 i;

        for (i = 0; i < 8; i++) {
            used[i] = 0;
        }
        /* Sort: finished racers keep the first places and retired ones the last. Always take the best racer left. */
        limit = lbl_803B2E48;
        for (i = self->finishedCount; i < count - self->retiredCount; i++) {
            f32 best = lbl_803B2E28;
            s32 bestNo = 0;

            for (j = count - 1; j >= 0; j--) {
                if (!(self->flags[j] & 0x100) && !(self->flags[j] & 0x200)) {
                    /* Laps count far more than the way on the lap. */
                    f32 score = self->progress[j] + self->lap[j] * 100;

                    if (score <= limit && score > best && !used[j]) {
                        best = score;
                        bestNo = j;
                    }
                }
            }
            self->racerAtPlace[i] = bestNo;
            limit = self->progress[bestNo] + self->lap[bestNo] * 100;
            Racer_SetRank(RaceManager_GetRacer(self->race, bestNo), i);
            used[bestNo] = 1;
        }
    }
    {
        s32 i;

        for (i = 0; i < count; i++) {
            self->place[self->racerAtPlace[i]] = i;
        }
    }
}
}
#pragma cplusplus reset
