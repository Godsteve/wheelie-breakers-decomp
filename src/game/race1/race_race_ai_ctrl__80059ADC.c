/* game/race1/race_race_ai_ctrl__80059ADC.c: CRaceAICtrl_CalcThrottle. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 80059ADC size 0x3E4 proven: throttle from turn rate, distance tiers and speed limit */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct Racer Racer;
/* how strongly a computer player holds itself back, for one part of the race */
typedef struct AIDifficultyPhase {
    f32 unk0[2]; /* 0x0 */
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
    void *race; /* 0x4 RaceManager */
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
    u8 unk49; /* 0x49 */
    u8 unk4A; /* 0x4A */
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


u32 Racer_GetFlags(Racer *racer);
f32 Racer_GetMaxSpeed(Racer *racer);
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);

/* direction on the ground plane in radians */
static inline f32 GetAngle(f32 x, f32 z) {
    return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(x, z);
}

/* the strongest wish to steer: evade, corner, lane */
static inline f32 GetSteerWish(CRaceAICtrlEx *self) {
    if (0.0f != self->steerPart[2]) {
        return self->steerPart[2];
    }
    if (0.0f != self->steerPart[1]) {
        return self->steerPart[1];
    }
    return self->steerPart[0];
}

static inline f32 DegToRad(f32 degrees) {
    return 3.1415927f * degrees / 180.0f;
}

static inline f32 Abs(f32 x) {
    return __fabsf(x);
}

static inline f32 WrapAngle(f32 angle) {
    while (angle >= 3.1415927f) {
        angle -= 6.2831855f;
    }
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

static inline s32 IsWaiting(CRaceAICtrlEx *self) {
    return self->unk160 >= 3.0f;
}

/* speed that the difficulty allows */
static inline f32 GetSpeedLimit(CRaceAICtrlEx *self, Racer *racer) {
    s32 tier;
    s32 phase = self->phase;
    f32 maxSpeed;
    f32 speedRest;
    f32 speedRate;
    AIDifficultyPhase *data;
    s32 level;
    f32 limit;

    tier = self->tier;
    maxSpeed = Racer_GetMaxSpeed(racer);
    speedRest = maxSpeed - self->maxSpeed;
    speedRate = maxSpeed / self->maxSpeed;
    data = &self->difficultySet->phases[phase];
    level = self->difficultySet->unk4 + data->tierValue[tier][0] - self->difficultySet->unk0;
    switch (tier) {
        case 1:
            limit = data->speedLimit[1];
            limit += 0.65f * level;
            limit += speedRest;
            break;
        case 2:
            limit = data->speedLimit[2];
            limit += 0.65f * level;
            limit += speedRest;
            break;
        case 3:
            limit = data->speedLimit[3];
            limit += 0.5f * level;
            limit *= speedRate;
            break;
        default:
            limit = data->speedLimit[0];
            limit += 0.65f * level;
            limit *= speedRate;
            break;
    }
    return limit;
}

/* throttle off before a bend that is too sharp for the turn rate, or brake (brake) when that is not enough */
void CRaceAICtrl_CalcThrottle(CRaceAICtrlEx *self, Racer *racer) {
    if (!self->brake && !IsWaiting(self)) {
        f32 direction = GetAngle(self->lineDir.x, self->lineDir.z);

        if (self->speed >= 15.0f && self->unk110 > 0.01f) {
            f32 steer = __fabsf(GetSteerWish(self));
            f32 angle;

            if (steer < 0.95f) {
                self->throttle = 1.0f;
            } else if (steer < 1.25f) {
                self->throttle = 1.0f - (steer - 0.95f) / 0.3f;
            } else if (steer < 1.4f) {
                self->throttle = 0.0f;
            } else {
                self->throttle = 0.0f;
                self->brake = 1;
            }
            if (!self->unk49) {
                self->throttle *= 0.9f;
            }
            angle = Abs(WrapAngle(direction - GetAngle(self->nextLineDir.x, self->nextLineDir.z)));
            if (!(angle <= DegToRad(44.0f * self->turnRatePerFrame))) {
                if (angle <= DegToRad(75.0f * self->turnRatePerFrame)) {
                    self->throttle *= 1.0f - (angle - DegToRad(44.0f * self->turnRatePerFrame)) / (DegToRad(31.0f * self->turnRatePerFrame));
                } else if (angle <= DegToRad(86.5f * self->turnRatePerFrame)) {
                    self->throttle = 0.0f;
                } else {
                    self->throttle = 0.0f;
                    self->brake = 1;
                }
            }
            if (self->autoDrive) {
                if (self->turnRate < 50.0f) {
                    self->throttle = 0.0f;
                }
            } else if (self->unk138 <= 0.0f && !(Racer_GetFlags(racer) & 0x10000) && self->difficultySet != NULL) {
                if (GetSpeedLimit(self, racer) < self->speed) {
                    self->throttle = 0.0f;
                }
            }
        } else {
            self->throttle = 1.0f;
        }
    }
}
