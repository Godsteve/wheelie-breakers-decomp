/* game/race1/race_race_ai_ctrl__80055298.c: CRaceAICtrl_UpdateDrive. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 80055298 size 0x394 tested: combines steering parts, throttle and brake | live: off: throttle and input of the computer racers 0 */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct Racer Racer;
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
    u8 unk48; /* 0x48 */
    u8 unk49; /* 0x49 */
    u8 unk4A; /* 0x4A */
    u8 unk4B;
    RaceVec3 pos; /* 0x4C */
    RaceVec3 prevPos; /* 0x58 */
    f32 unk64[3][4]; /* 0x64 */
    RaceVec3 moveDir; /* 0x94 */
    RaceVec3 unkA0; /* 0xA0 */
    RaceVec3 facing; /* 0xAC */
    u8 unkB8[0x3C];
    s32 segment; /* 0xF4 -1 unknown */
    f32 unkF8[4]; /* 0xF8 */
    f32 speed; /* 0x108 */
    f32 prevSpeed; /* 0x10C */
    f32 unk110; /* 0x110 */
    f32 unk114; /* 0x114 */
    f32 radius; /* 0x118 */
    f32 turnRate; /* 0x11C */
    u8 unk120[0x18];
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
    void *difficultySet; /* 0x1A0 */
    s32 phase; /* 0x1A4 */
    s32 tier; /* 0x1A8 */
    f32 cardCooldown; /* 0x1AC */
} CRaceAICtrlEx; /* size not known, at least 0x1B0 */

/* what a driver, human or AI, wants the bike to do */
typedef struct RacerInput {
    f32 throttle; /* 0x0 */
    f32 reverse; /* 0x4 */
    f32 steer; /* 0x8 */
    u8 brake; /* 0xC */
} RacerInput; /* size 0x10 */

void CRaceAICtrl_UpdateState(CRaceAICtrlEx *self, Racer *racer);
void CRaceAICtrl_UpdateTimersAndDifficulty(CRaceAICtrlEx *self, Racer *racer, s32 active);
void CRaceAICtrl_CalcCourseSteer(CRaceAICtrlEx *self, Racer *racer, void *info);
void CRaceAICtrl_CheckCourseEdge(CRaceAICtrlEx *self, Racer *racer);
void CRaceAICtrl_SteerToDrawPoint(CRaceAICtrlEx *self, Racer *racer, void *info);
void CRaceAICtrl_AvoidRacers(CRaceAICtrlEx *self, Racer *racer, void *info);
void CRaceAICtrl_CalcThrottle(CRaceAICtrlEx *self, Racer *racer);
void CRaceAICtrl_CheckStuck(CRaceAICtrlEx *self);
s32 Racer_IsControllable(Racer *self);
void Racer_SetInput(Racer *self, RacerInput *input);
u32 Racer_GetFlags(Racer *self);
void Racer_ToggleBackward(Racer *self, s8 a);
f32 Vec3_Dot(RaceVec3 *a, RaceVec3 *b);

static inline f32 Clamp(f32 value) {
    return value < -1.0f ? -1.0f : 1.0f < value ? 1.0f : value;
}

static inline s32 IsBrakingOver(CRaceAICtrlEx *self) {
    return self->unk160 >= 3.0f;
}

/* the last part that is not zero wins */
static inline f32 GetSteer(CRaceAICtrlEx *self) {
    return 0.0f != self->steerPart[2] ? self->steerPart[2] : 0.0f != self->steerPart[1] ? self->steerPart[1] : self->steerPart[0];
}

static inline s32 IsBackward(CRaceAICtrlEx *self) {
    s32 result = 1;

    if (!self->unk48) {
        RaceVec3 facing = self->facing;
        RaceVec3 moveDir = self->moveDir;

        if (!(Vec3_Dot(&moveDir, &facing) < 0.0f)) {
            result = 0;
        }
    }
    return result;
}

static inline void SetSteer(CRaceAICtrlEx *self) {
    self->steer = Clamp(GetSteer(self));
    if (IsBackward(self)) {
        self->steer *= -1.0f;
    }
}

/* one frame of an AI bike */
void CRaceAICtrl_UpdateDrive(CRaceAICtrlEx *self, Racer *racer, void *info, s32 active) {
    RacerInput input;

    input.brake = 0;
    input.reverse = 0.0f;
    input.steer = 0.0f;
    input.throttle = 0.0f;
    CRaceAICtrl_UpdateState(self, racer);
    if (Racer_IsControllable(racer)) {
        CRaceAICtrl_UpdateTimersAndDifficulty(self, racer, active);
        if (self->unk15C <= 0.0f) {
            if (active) {
                CRaceAICtrl_CalcCourseSteer(self, racer, info);
                CRaceAICtrl_CheckCourseEdge(self, racer);
                CRaceAICtrl_SteerToDrawPoint(self, racer, info);
                CRaceAICtrl_AvoidRacers(self, racer, info);
                SetSteer(self);
                CRaceAICtrl_CalcThrottle(self, racer);
            }
            CRaceAICtrl_CheckStuck(self);
        } else if (active) {
            if (!IsBrakingOver(self)) {
                self->unk48 = 1;
            }
            SetSteer(self);
        }
        if (self->unk48) {
            if (self->unk110 < 1.0f) {
                input.brake = 1;
            } else {
                input.reverse = 1.0f;
            }
        }
        input.steer = self->steer;
        input.throttle = self->throttle;
    } else {
        self->unk14C[0] = 0.0f;
        self->unk14C[1] = 0.0f;
        self->unk14C[2] = 0.0f;
        self->unk158 = 0.0f;
        self->unk15C = 0.0f;
        self->unk160 = 0.0f;
        self->unk28 = 0.0f;
    }
    Racer_SetInput(racer, &input);
    if (Racer_IsControllable(racer) && !self->autoDrive && !self->temporary) {
        if ((self->unk148 && !(Racer_GetFlags(racer) & 0x20000)) || (!self->unk148 && (Racer_GetFlags(racer) & 0x20000))) {
            Racer_ToggleBackward(racer, 1);
        }
    }
}
