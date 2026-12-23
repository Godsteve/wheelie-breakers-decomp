/* game/race1/race_race_ai_ctrl__80056EF4.c: CRaceAICtrl_SteerToDrawPoint. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 80056EF4 size 0x618 tested: steers to draw points | live: off: draw point part of the steering 22 to 0 percent */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
extern "C" {
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_RotateY(Mtx34 *self, f32 angle);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Mtx34_Inverse(Mtx34 *self);
VEC3 Mtx34_GetTrans(const Mtx34 *self);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *vec);
f32 Vec3_Length(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
}
/* a line that is tested against the course; same layout as HitRay */
typedef struct CourseRay {
    VEC3 start; /* 0x0 */
    VEC3 end; /* 0xC */
    u32 mask; /* 0x18 */
    s32 ownerId; /* 0x1C */
    VEC3 hitPos; /* 0x20 */
    VEC3 hitNormal; /* 0x2C */
    f32 hitRate; /* 0x38 */
    u32 hitAttr; /* 0x3C */
    u8 hit; /* 0x40 */
    void *lastVertex; /* 0x44 */
} CourseRay; /* size 0x48 */
/* visibility box of an area */
typedef struct StageArea {
    s32 nodeId; /* 0x0 */
    VEC3 center; /* 0x4 */
    VEC3 min; /* 0x10 */
    VEC3 max; /* 0x1C */
    VEC3 rot; /* 0x28 */
} StageArea; /* size 0x34 */
/* Stage with the fields found so far */
typedef struct StageEx {
    void *res; /* 0x0 RaceResource */
    void **areaModels; /* 0x4 */
    void **cullers; /* 0x8 */
    void **areaAnims; /* 0xC */
    s32 modelCount; /* 0x10 */
    s32 areaCount; /* 0x14 */
    u8 hasBase; /* 0x18 */
    void *skyModel; /* 0x1C */
    void *posModel; /* 0x20 */
    void *drawPointModel[30]; /* 0x24 */
    void *drawPointAnim[30]; /* 0x9C */
    void *drawPointGlow[30]; /* 0x114 */
    void *drawPointGlowAnim[30]; /* 0x18C */
    void *actionPointRes; /* 0x204 */
    void *actionPointModel[30]; /* 0x208 */
    void *actionPointAnim[30]; /* 0x280 */
    void *actionPointGlow[30]; /* 0x2F8 */
    void *actionPointGlowAnim[30]; /* 0x370 */
    void *unk3E8[3]; /* 0x3E8 */
    void *goalModel; /* 0x3F4 */
    Mtx34 goalMtx; /* 0x3F8 */
    void *unk428; /* 0x428 */
    StageHit *hit; /* 0x42C */
    HitGroup *hitGroup; /* 0x430 */
    StagePath *path; /* 0x434 */
    StagePath *aiPath; /* 0x438 */
    StagePath *outlineLeft; /* 0x43C */
    StagePath *outlineRight; /* 0x440 */
    VEC3 goalPostLeft; /* 0x444 */
    VEC3 goalPostRight; /* 0x450 */
    f32 goalCoursePos; /* 0x45C */
    u8 reversed; /* 0x460 */
    s32 drawPointCount; /* 0x464 */
    VEC3 drawPointPos[30]; /* 0x468 */
    Mtx34 drawPointMtx[30]; /* 0x5D0 */
    s16 drawPointFlags[30]; /* 0xB70 1 = taken */
    s16 drawPointTimer[30]; /* 0xBAC frames until it comes back */
    s32 actionPointCount; /* 0xBE8 */
    VEC3 actionPointPos[20]; /* 0xBEC */
    Mtx34 actionPointMtx[20]; /* 0xCDC */
    s16 actionPointFlags[20]; /* 0x109C 1 = taken */
    s16 actionPointTimer[20]; /* 0x10C4 */
    s16 visibleListA[30][30]; /* 0x10EC */
    s16 visibleListB[30][30]; /* 0x17F4 */
    StageArea areas[30]; /* 0x1EFC */
    u8 areaVisible[30]; /* 0x2514 */
    u8 hasLightColor; /* 0x2532 */
    u8 ambientColor[3]; /* 0x2533 */
    u8 unk2536[0x3C2]; /* 0x2536 */
    s32 stageNo; /* 0x28F8 */
    u32 flags; /* 0x28FC */
    f32 courseLength; /* 0x2900 */
    f32 *segmentLength; /* 0x2904 */
    f32 goalDistance; /* 0x2908 */
    u8 bikeColor[3][3]; /* 0x290C */
    void *lensFlare; /* 0x2918 */
    s32 viewCount; /* 0x291C */
    u8 hasLensFlare; /* 0x2920 */
    u8 unk2921[0x3];
} StageEx; /* size 0x2924 */
extern "C" {
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
void Warning__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267AA4[]; /* "arithmetic.h" */
extern const char lbl_80267A80[]; /* "FSqrt: Input is out of the domain." */
}
/* math_arithmetic.h: FSqrt with the domain check of the library build the game used */
inline f32 FSqrt(f32 x) {
    if (!(x >= 0.0f)) {
        Warning__Q24nw4r2dbFPCciPCce(lbl_80267AA4, 0x273, lbl_80267A80);
    }
    return x <= 0.0f ? 0.0f : x * FrSqrt__Q24nw4r4mathFf(x);
}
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
    VEC3 pos; /* 0x4C */
    VEC3 prevPos; /* 0x58 */
    VEC3 groundPos; /* 0x64 */
    f32 unk70[9]; /* 0x70 */
    VEC3 moveDir; /* 0x94 */
    VEC3 unkA0; /* 0xA0 */
    VEC3 facing; /* 0xAC */
    u8 unkB8[0xC];
    VEC3 lineDir; /* 0xC4 */
    u8 unkD0[0x18];
    VEC3 nextLineDir; /* 0xE8 */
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
    u8 unk124[0x10];
    f32 unk134; /* 0x134 */
    f32 unk138; /* 0x138 */
    f32 unk13C; /* 0x13C */
    f32 unk140; /* 0x140 */
    f32 unk144; /* 0x144 */
    u8 unk148; /* 0x148 */
    u8 hadFieldMonster; /* 0x149 */
    u8 unk14A[0x2];
    f32 unk14C[3]; /* 0x14C */
    f32 stuckTime; /* 0x158 */
    f32 reverseTime; /* 0x15C */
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
/* nw4r::math::FAbs */
inline f32 FAbs(f32 x) {
    return __fabsf(x);
}
extern "C" {
f32 Atan2FIdx__Q24nw4r4mathFff(f32 y, f32 x);
}
/* nw4r::math::Atan2F */
inline f32 Atan2F(f32 y, f32 x) {
    return 0.024543693f * Atan2FIdx__Q24nw4r4mathFff(y, x);
}
inline f32 DegToRad(f32 deg) {
    return 3.1415927f * deg / 180.0f;
}
inline f32 Clamp(f32 x, f32 low, f32 high) {
    if (x < low) {
        return low;
    }
    if (high < x) {
        return high;
    }
    return x;
}
inline f32 NormalizeAngle(f32 angle) {
    while (angle >= 3.1415927f) {
        angle -= 6.2831855f;
    }
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}
extern "C" {
s32 Stage_IsDrawPointActive(Stage *self, s32 pointNo);
VEC3 Stage_GetDrawPointPosition(Stage *self, s32 pointNo);
s32 RacerDuel_HasDeckCards(void *duel);
s32 RacerDuel_HasEffect36(void *duel);
void Mtx34_Identity(Mtx34 *self);
void Mtx34_SetRotXYZRad(Mtx34 *self, f32 x, f32 y, f32 z);

/* turns towards the best draw point ahead: a short way there and little turning both count */
void CRaceAICtrl_SteerToDrawPoint(CRaceAICtrlEx *self, void *racer, void *duel) {
    f32 maxDistance;
    f32 pointAngle;
    f32 bestAngle;
    f32 turnTime;
    f32 facingAngle;
    f32 angle;
    f32 steer;
    f32 distance;
    f32 time;
    f32 score;
    f32 maxTime;
    f32 bestTime;
    f32 bestScore;
    f32 moveAngle;

    if (self->autoDrive || self->temporary) {
        return;
    }
    if (!RacerDuel_HasDeckCards(duel)) {
        return;
    }
    if (self->brake || self->speed < 1.0f || Vec3_Dot(self->facing, self->nextLineDir) <= 0.0f || self->unk110 < 0.01f) {
        return;
    }

    maxTime = RacerDuel_HasEffect36(duel) ? 30.0f : 60.0f;
    Mtx34 rot;
    Mtx34_ctor(&rot);
    maxDistance = self->unk114 * maxTime;
    s32 count = ((StageEx *)self->stage)->drawPointCount;
    facingAngle = Atan2F(self->facing.x, self->facing.z);
    steer = Clamp(self->steerPart[0], -1.0f, 1.0f);
    bestScore = -1.0f;
    bestTime = 0.0f;

    for (s32 i = 0; i < count; i++) {
        if (Stage_IsDrawPointActive(self->stage, i)) {
            VEC3 toPoint;
            VEC3 direction;
            VEC3 moveDir;

            toPoint = Stage_GetDrawPointPosition(self->stage, i) - self->pos;
            distance = FSqrt(toPoint.x * toPoint.x + toPoint.z * toPoint.z);
            if (15.0f <= distance && distance <= maxDistance && self->unk30 >= FAbs(toPoint.y)) {
                toPoint.y = 0.0f;
                direction = Vec3_Normalize(toPoint);
                if (Vec3_Dot(direction, self->nextLineDir) >= 0.0f) {
                    pointAngle = Atan2F(direction.x, direction.z);
                    time = distance / self->unk114;
                    turnTime = 1.25f * time;
                    angle = NormalizeAngle(pointAngle - facingAngle);

                    if (FAbs(angle) <= FAbs(DegToRad(self->turnRatePerFrame * turnTime))) {
                        Mtx34_Identity(&rot);
                        Mtx34_SetRotXYZRad(&rot, 0.0f, steer * (DegToRad(self->turnRatePerFrame * turnTime)), 0.0f);
                        moveDir = Mtx34_MultVec(&rot, &self->moveDir);
                        moveAngle = Atan2F(moveDir.x, moveDir.z);
                        score = 1.0f + FAbs(NormalizeAngle(pointAngle - moveAngle) / 0.7853982f);

                        if (bestScore < 0.0f || bestScore > time * score) {
                            bestTime = time;
                            bestAngle = angle;
                            bestScore = time * score;
                        }
                    }
                }
            }
        }
    }
    if (bestScore >= 0.0f) {
        self->unk134 = bestTime;
        self->steerPart[1] = 4.0f * FAbs(bestAngle) / (DegToRad(self->turnRatePerFrame * self->unk134));
        if (0.0f <= bestAngle && bestAngle <= 3.1415927f) {
        } else {
            self->steerPart[1] *= -1.0f;
        }
    }
    Mtx34_dtor(&rot, -1);
}
}
#pragma cplusplus reset
