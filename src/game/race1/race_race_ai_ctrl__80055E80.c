/* game/race1/race_race_ai_ctrl__80055E80.c: CRaceAICtrl_CalcCourseSteer. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 80055E80 size 0xA44 tested: steering towards the lane point ahead on the AI path | live: off: course part of the steering 0, others remain */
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
    VEC3 farPos; /* 0x70 point of the line far ahead */
    VEC3 nearPos; /* 0x7C point of the line a little ahead */
    VEC3 nearestPos; /* 0x88 */
    VEC3 moveDir; /* 0x94 */
    VEC3 unkA0; /* 0xA0 */
    VEC3 facing; /* 0xAC */
    VEC3 farDir; /* 0xB8 from the bike to farPos */
    VEC3 lineDir; /* 0xC4 of the line at farPos */
    VEC3 nearDir; /* 0xD0 from the bike to nearPos */
    VEC3 nearLineDir; /* 0xDC of the line at nearPos */
    VEC3 nextLineDir; /* 0xE8 */
    s32 segment; /* 0xF4 -1 unknown */
    f32 segmentLength; /* 0xF8 */
    f32 segmentPos; /* 0xFC length up to the bike */
    f32 segmentParam; /* 0x100 */
    f32 maxSpeed; /* 0x104 of the machine without help */
    f32 speed; /* 0x108 */
    f32 prevSpeed; /* 0x10C */
    f32 unk110; /* 0x110 */
    f32 unk114; /* 0x114 */
    f32 radius; /* 0x118 */
    f32 turnRate; /* 0x11C */
    f32 turnRatePerFrame; /* 0x120 */
    f32 farTime; /* 0x124 */
    f32 farParam; /* 0x128 */
    f32 nearTime; /* 0x12C */
    f32 nearParam; /* 0x130 */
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
/* cubic Bezier piece of a course curve */
typedef struct Bezier {
    VEC3 coeff[4];
} Bezier; /* size 0x30 */
typedef struct BezierPoints {
    VEC3 point[4];
} BezierPoints; /* size 0x30 */
extern "C" {
void *Bezier_ctor(Bezier *self);
void dtor_8001EF50(Bezier *self, s32 mode);
void Bezier_SetPoints(Bezier *self, const BezierPoints *points);
VEC3 Bezier_GetPoint(const Bezier *self, f32 t);
VEC3 Bezier_GetTangent(const Bezier *self, f32 t);
void StagePathCurve_GetSegment(StagePathCurve *self, BezierPoints *points, s32 segment, s32 backwards);
}
extern "C" {
f32 FrSqrt__Q24nw4r4mathFf(f32 x);
void Warning__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267AA4[]; /* "arithmetic.h" */
extern const char lbl_80267A80[]; /* "FSqrt: Input is out of the domain." */
}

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

/* keeps an angle between -pi and pi */
inline void Wrap(f32 &angle) {
    while (angle >= 3.1415927f) {
        angle -= 6.2831855f;
    }
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
}
extern "C" {
s32 RacerDuel_HasEffect36(void *duel);
f32 StagePathCurve_FindNearest(StagePathCurve *self, const VEC3 *pos, f32 coursePos);
s32 StagePathCurve_AddSegment(StagePathCurve *self, s32 segment, s32 step);
f32 Bezier_GetLength(Bezier *self);
f32 Bezier_GetLengthTo(Bezier *self, f32 t);
f32 Bezier_FindParamByLength(Bezier *self, f32 length);
f32 Bezier_FindNearestPoint(const Bezier *self, VEC3 pos, f32 *distance, VEC3 *nearest);

/* finds the bike on its line and steers to a point of the line a little ahead */
void CRaceAICtrl_CalcCourseSteer(CRaceAICtrlEx *self, Racer *racer, void *duel) {
    Bezier bezier;
    BezierPoints points;
    f32 lineDistance;

    Bezier_ctor(&bezier);
    if (self->segment < 0) {
        f32 linePos = StagePathCurve_FindNearest(self->path, &self->pos, -1.0f);

        self->segment = linePos;
        StagePathCurve_GetSegment(self->path, &points, self->segment, 0);
        Bezier_SetPoints(&bezier, &points);
        self->segmentParam = linePos - (s32)linePos;
        self->segmentLength = Bezier_GetLength(&bezier);
        self->segmentPos = Bezier_GetLengthTo(&bezier, self->segmentParam);
    } else {
        StagePathCurve_GetSegment(self->path, &points, self->segment, 0);
        Bezier_SetPoints(&bezier, &points);
        self->segmentParam = Bezier_FindNearestPoint(&bezier, self->groundPos, &lineDistance, &self->nearestPos);
        if (self->segmentParam < 0.0f || 1.0f < self->segmentParam) {
            if (1.0f < self->segmentParam) {
                self->segment = StagePathCurve_AddSegment(self->path, self->segment, 1);
            } else if (self->segmentParam < 0.0f) {
                self->segment = StagePathCurve_AddSegment(self->path, self->segment, -1);
            }
            StagePathCurve_GetSegment(self->path, &points, self->segment, 0);
            Bezier_SetPoints(&bezier, &points);
            self->segmentParam = Bezier_FindNearestPoint(&bezier, self->groundPos, &lineDistance, &self->nearestPos);
            self->segmentLength = Bezier_GetLength(&bezier);
        }
        self->segmentPos = Bezier_GetLengthTo(&bezier, self->segmentParam);
    }
    self->nextLineDir = Bezier_GetTangent(&bezier, self->segmentParam);
    if (self->nextLineDir.LenSq() < 0.0001f) {
        self->nextLineDir.x = self->nextLineDir.y = 0.0f;
        self->nextLineDir.z = 1.0f;
    } else {
        self->nextLineDir = Vec3_Normalize(self->nextLineDir);
    }

    if (self->speed < 10.0f) {
        self->nearTime = 10.0f;
    } else if (self->speed < 30.0f) {
        self->nearTime = self->speed;
    } else {
        self->nearTime = 30.0f;
    }

    f32 ahead = self->unk114 * self->nearTime;
    if (ahead < self->nearTime) {
        ahead = self->nearTime;
    }
    if (ahead < 5.0f) {
        ahead = 5.0f;
    }
    ahead = self->segmentPos + ahead;
    s32 segment = self->segment;
    f32 length = self->segmentLength;
    while (ahead > length) {
        segment = StagePathCurve_AddSegment(self->path, segment, 1);
        StagePathCurve_GetSegment(self->path, &points, segment, 0);
        Bezier_SetPoints(&bezier, &points);
        ahead -= length;
        length = Bezier_GetLength(&bezier);
    }
    self->nearParam = Bezier_FindParamByLength(&bezier, ahead);
    self->nearPos = Bezier_GetPoint(&bezier, self->nearParam);
    self->nearDir = self->nearPos - self->groundPos;
    if (self->nearDir.LenSq() < 0.0001f) {
        self->nearDir.x = self->nearDir.y = 0.0f;
        self->nearDir.z = 1.0f;
    } else {
        self->nearDir = Vec3_Normalize(self->nearDir);
    }

    f32 nearAngle = Atan2F(self->nearDir.x, self->nearDir.z);
    f32 facingAngle = Atan2F(self->facing.x, self->facing.z);
    f32 angle = nearAngle - facingAngle;
    Wrap(angle);
    f32 gain;
    if (self->speed < 15.0f) {
        gain = 0.03f * (0.1f + 0.9f * self->speed / 15.0f);
    } else {
        gain = 0.03f;
    }
    self->steerPart[0] = gain * FAbs(angle) / DegToRad(self->turnRatePerFrame);
    if (0.0f <= angle && angle <= 3.1415927f) {
    } else {
        self->steerPart[0] *= -1.0f;
    }

    self->nearLineDir = Bezier_GetTangent(&bezier, self->nearParam);
    if (self->nearLineDir.LenSq() < 0.0001f) {
        self->nearLineDir.x = self->nearLineDir.y = 0.0f;
        self->nearLineDir.z = 1.0f;
    } else {
        self->nearLineDir = Vec3_Normalize(self->nearLineDir);
    }

    /* facing nearly along the line and little to steer: go straight on, as long as the timer unk140 runs */
    f32 lineAngle = Atan2F(self->nearLineDir.x, self->nearLineDir.z) - facingAngle;
    Wrap(lineAngle);
    if (!self->autoDrive && !self->temporary && FAbs(lineAngle) <= 0.17453294f && self->unk140 > 0.0f && FAbs(self->steerPart[0]) < 0.5f) {
        self->steerPart[0] = 0.0f;
    }
    if (!(FAbs(lineAngle) <= 0.17453294f)) {
        if (0.0f <= lineAngle && lineAngle <= 3.1415927f) {
            self->steerPart[0] += 0.1f * self->lanePos + 0.05f;
        } else {
            self->steerPart[0] -= 0.1f * self->lanePos + 0.05f;
        }
    }

    if (self->speed < 10.0f) {
        self->farTime = 10.0f;
    } else if (self->speed < 90.0f) {
        self->farTime = self->speed;
    } else {
        self->farTime = 90.0f;
    }
    if (RacerDuel_HasEffect36(duel) && self->farTime > 27.000002f) {
        self->farTime = 27.000002f;
    }
    f32 farLength;
    f32 farRest;
    f32 farAhead = self->unk114 * self->farTime;
    if (!RacerDuel_HasEffect36(duel)) {
        if (farAhead < self->speed) {
            farAhead = self->speed;
        }
        if (farAhead < 5.0f) {
            farAhead = 5.0f;
        }
    }
    farRest = self->segmentPos + farAhead;
    segment = self->segment;
    farLength = self->segmentLength;
    StagePathCurve_GetSegment(self->path, &points, segment, 0);
    Bezier_SetPoints(&bezier, &points);
    while (farRest > farLength) {
        segment = StagePathCurve_AddSegment(self->path, segment, 1);
        StagePathCurve_GetSegment(self->path, &points, segment, 0);
        Bezier_SetPoints(&bezier, &points);
        farRest -= farLength;
        farLength = Bezier_GetLength(&bezier);
    }
    self->farParam = Bezier_FindParamByLength(&bezier, farRest);
    self->farPos = Bezier_GetPoint(&bezier, self->farParam);
    self->farDir = self->farPos - self->groundPos;
    if (self->farDir.LenSq() < 0.0001f) {
        self->farDir.x = self->farDir.y = 0.0f;
        self->farDir.z = 1.0f;
    } else {
        self->farDir = Vec3_Normalize(self->farDir);
    }
    self->lineDir = Bezier_GetTangent(&bezier, self->farParam);
    if (self->lineDir.LenSq() < 0.0001f) {
        self->lineDir.x = self->lineDir.y = 0.0f;
        self->lineDir.z = 1.0f;
    } else {
        self->lineDir = Vec3_Normalize(self->lineDir);
    }

    /* steer half as much when the course ahead is nearly straight or turns to the other side */
    f32 courseAngle = Atan2F(self->nextLineDir.x, self->nextLineDir.z);
    f32 curve = Atan2F(self->lineDir.x, self->lineDir.z) - courseAngle;
    Wrap(curve);
    if (0.0f != self->steerPart[0] && FAbs(self->steerPart[0]) < 1.0f) {
        if (FAbs(curve) <= 0.17453294f) {
            self->steerPart[0] *= 0.5f;
        } else if ((0.0f <= curve && self->steerPart[0] < 0.0f) || (0.0f <= self->steerPart[0] && curve < 0.0f)) {
            self->steerPart[0] *= 0.5f;
        }
    }
    dtor_8001EF50(&bezier, -1);
}
}
#pragma cplusplus reset
