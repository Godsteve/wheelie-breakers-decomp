/* game/race1/race_race_ai_ctrl__80055A54.c: CRaceAICtrl_UpdateTimersAndDifficulty. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 80055A54 size 0x42C tested: race phase and difficulty tier by place | live: lap set to 2: tier 2 to 0 and levels +4; off: both unchanged */
#include "wb/race1.h"

#pragma use_lmw_stmw on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct Racer {
    u8 unk0[0x2C];
    s32 racerNo; /* 0x2C */
    u8 human; /* 0x30 */
} Racer; /* only the start */
/* how strongly a computer player holds itself back, for one part of the race */
typedef struct AIDifficultyPhase {
    f32 behindRange; /* 0x0 */
    f32 aheadRange; /* 0x4 */
    f32 speedLimit[4]; /* 0x8 by tier */
    s16 tierValue[4][3]; /* 0x18 */
} AIDifficultyPhase; /* size 0x30 */
typedef struct AIDifficultySet {
    s16 unk0; /* 0x0 */
    s16 unk2; /* 0x2 */
    s16 unk4; /* 0x4 */
    s16 unk6[3]; /* 0x6 */
    AIDifficultyPhase phases[1]; /* 0xC */
} AIDifficultySet; /* size not known */
/* CRaceAICtrl with the fields found so far */
typedef struct CRaceAICtrlEx {
    void **vtable; /* 0x0 */
    RaceManager *race; /* 0x4 */
    void *racer; /* 0x8 Racer */
    Stage *stage; /* 0xC */
    StagePathCurve *path; /* 0x10 */
    StagePathCurve *outlineLeft; /* 0x14 */
    StagePathCurve *outlineRight; /* 0x18 */
    s32 lane; /* 0x1C */
    u8 autoDrive; /* 0x20 */
    u8 temporary; /* 0x21 */
    u8 unk22[0x2];
    f32 lanePos; /* 0x24 */
    f32 unk28; /* 0x28 */
    f32 ownRadius; /* 0x2C, radius of the own bike */
    f32 unk30; /* 0x30 */
    f32 steer; /* 0x34 */
    f32 steerPart[3]; /* 0x38 */
    f32 throttle; /* 0x44 */
    u8 brake; /* 0x48 */
    u8 wheelContact[2]; /* 0x49 */
    u8 unk4B;
    RaceVec3 pos; /* 0x4C */
    RaceVec3 prevPos; /* 0x58 */
    RaceVec3 groundPos; /* 0x64 */
    f32 unk70[9]; /* 0x70 */
    RaceVec3 moveDir; /* 0x94 */
    RaceVec3 unkA0; /* 0xA0 */
    RaceVec3 facing; /* 0xAC */
    u8 unkB8[0xC];
    RaceVec3 lineDir; /* 0xC4 */
    u8 unkD0[0x18];
    RaceVec3 nextLineDir; /* 0xE8 */
    s32 segment; /* 0xF4 -1 unknown */
    f32 unkF8[3]; /* 0xF8 */
    f32 maxSpeed; /* 0x104 of the machine without help */
    f32 speed; /* 0x108 */
    f32 prevSpeed; /* 0x10C */
    f32 unk110; /* 0x110 */
    f32 unk114; /* 0x114 */
    f32 radius; /* 0x118 */
    f32 turnRate; /* 0x11C */
    f32 turnRatePerFrame; /* 0x120 */
    u8 unk124[0x14];
    f32 unk138; /* 0x138 */
    f32 unk13C; /* 0x13C */
    f32 unk140; /* 0x140 */
    f32 unk144; /* 0x144 */
    u8 unk148; /* 0x148 */
    u8 hadFieldMonster; /* 0x149 */
    u8 unk14A[0x2];
    f32 unk14C[3]; /* 0x14C */
    f32 unk158; /* 0x158 */
    f32 unk15C; /* 0x15C */
    f32 unk160; /* 0x160 */
    void *racerByRank[8]; /* 0x164 Racer */
    s32 rank; /* 0x184 */
    f32 framesSinceCard; /* 0x188 */
    u8 cardUsed; /* 0x18C */
    u8 unk18D[0xB];
    void *aiCard; /* 0x198 AICardData */
    s32 racerNo; /* 0x19C */
    AIDifficultySet *difficultySet; /* 0x1A0 */
    s32 phase; /* 0x1A4 */
    s32 tier; /* 0x1A8 */
    f32 cardCooldown; /* 0x1AC */
} CRaceAICtrlEx; /* size not known, at least 0x1B0 */



extern void *gGameData;
s32 Random_Get(void);
s32 GameData_GetLapCount(void *gameData);
u8 Racer_GetWheelContact(Racer *self, s32 wheel);
s16 Racer_GetLap(Racer *self);
Racer *RaceManager_GetRacerByRank(RaceManager *self, s32 rank);
f32 RaceRanking_GetTotalDistance(RaceRanking *self, s32 racerNo);
void CRaceAICtrl_ApplyDifficultyTune(CRaceAICtrlEx *self, Racer *racer, s32 phase, s32 tier);

static inline s32 IsInAir(CRaceAICtrlEx *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->wheelContact[i]) {
            return 0;
        }
    }
    return 1;
}

static inline s32 IsAirborne(CRaceAICtrlEx *self) {
    return self->unk160 >= 3.0f;
}

static inline f32 GetProgress(Racer *racer) {
    f32 lapCount = GameData_GetLapCount(gGameData);

    return Racer_GetLap(racer) / lapCount;
}

/* counts the timers down and picks the difficulty by lap and by the distance to the best placed player */
void CRaceAICtrl_UpdateTimersAndDifficulty(CRaceAICtrlEx *self, Racer *racer, s32 active) {
    s32 k;
    s32 i;
    s32 phase;
    s32 tier;
    s32 human;
    s32 count;

    if (self->unk28 > 0.0f) {
        self->unk28 -= 1.0f;
    }
    if (self->unk140 > 0.0f) {
        self->unk140 -= 1.0f;
    }
    if (self->unk14C[1] > 0.0f) {
        self->unk14C[1] -= 1.0f;
    }
    if (self->unk14C[0] > 0.0f) {
        self->unk14C[0] -= 1.0f;
    }
    if (self->unk14C[2] > 0.0f) {
        self->unk14C[2] -= 1.0f;
    }
    if (self->unk138 > 0.0f) {
        self->unk138 -= 1.0f;
    }
    for (i = 0; i < 2; i++) {
        self->wheelContact[i] = Racer_GetWheelContact(racer, i);
    }
    if (IsInAir(self)) {
        if (self->unk160 < 60.0f) {
            self->unk160 += 1.0f;
        }
    } else {
        self->unk160 = 0.0f;
    }
    if (!IsAirborne(self) && self->unk15C > 0.0f) {
        self->unk15C -= 1.0f;
    }
    if (!self->autoDrive && !self->temporary) {
        if (self->unk28 <= 0.0f) {
            self->lanePos = (Random_Get() % 1001) / 1000.0f;
            self->unk28 = 60.0f;
        }
    } else {
        self->lanePos = 0.5f;
    }
    if (active) {
        self->brake = 0;
        self->throttle = 0.0f;
        self->steer = 0.0f;
        self->steerPart[2] = 0.0f;
        self->steerPart[1] = 0.0f;
        self->steerPart[0] = 0.0f;
        if (self->difficultySet != NULL) {
            phase = -1;
            tier = 0;

            if (!self->autoDrive) {
                if (self->unk138 <= 0.0f) {
                    human = -1;
                    count = self->race->racerCount;

                    for (k = 0; k < count; k++) {
                        Racer *other = RaceManager_GetRacerByRank(self->race, k);

                        if (other->human) {
                            human = other->racerNo;
                            break;
                        }
                    }

                    if (human >= 0) {
                        f32 humanDistance = RaceRanking_GetTotalDistance(self->race->ranking, human);
                        f32 lead = humanDistance - RaceRanking_GetTotalDistance(self->race->ranking, racer->racerNo);
                        f32 progress = GetProgress(racer);
                        AIDifficultyPhase *data;
                        f32 range;

                        if (progress < 0.33f) {
                            phase = 0;
                        } else if (progress < 0.66f) {
                            phase = 1;
                        } else {
                            phase = 2;
                        }
                        data = &self->difficultySet->phases[phase];
                        range = __fabsf(data->behindRange);
                        if (range < lead) {
                            tier = 0;
                        } else if (0.0f <= lead && lead <= range) {
                            tier = 1;
                        } else if (-__fabsf(data->aheadRange) <= lead && lead < 0.0f) {
                            tier = 2;
                        } else {
                            tier = 3;
                        }
                    }
                } else {
                    phase = 2;
                    tier = 0;
                }
            } else {
                phase = -1;
            }
            CRaceAICtrl_ApplyDifficultyTune(self, racer, phase, tier);
            self->phase = phase;
            self->tier = tier;
        }
    }
}
