/* game/race1/race_race_ai_ctrl__800568C4.c: CRaceAICtrl_CheckCourseEdge. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800568C4 size 0x630 tested: distance to the outline paths | live: edge timers 60/27; off: 0 */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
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
/* vector with the inline functions that this file shows */
struct CourseVec3 {
    f32 x; /* 0x0 */
    f32 y; /* 0x4 */
    f32 z; /* 0x8 */

    CourseVec3() {
    }
    CourseVec3(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    CourseVec3 &operator=(const CourseVec3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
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
    CourseVec3 pos; /* 0x4C */
    CourseVec3 prevPos; /* 0x58 */
    CourseVec3 groundPos; /* 0x64 */
    f32 unk70[9]; /* 0x70 */
    CourseVec3 moveDir; /* 0x94 */
    CourseVec3 unkA0; /* 0xA0 */
    CourseVec3 facing; /* 0xAC */
    u8 unkB8[0xC];
    CourseVec3 lineDir; /* 0xC4 */
    u8 unkD0[0x18];
    CourseVec3 nextLineDir; /* 0xE8 */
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




typedef struct Bezier {
    RaceVec3 coeff[4];
} Bezier; /* size 0x30 */
typedef struct BezierPoints {
    RaceVec3 point[4];
} BezierPoints; /* size 0x30 */

void *Bezier_ctor(Bezier *self);
void dtor_8001EF50(Bezier *self, s32 mode);
void Bezier_SetPoints(Bezier *self, BezierPoints *points);
CourseVec3 Bezier_GetPoint(Bezier *self, f32 t);
CourseVec3 Bezier_GetTangent(Bezier *self, f32 t);
f32 Vec3_Dot(CourseVec3 a, CourseVec3 b);
CourseVec3 Vec3_Cross(CourseVec3 a, CourseVec3 b);
f32 CosFIdx__Q24nw4r4mathFf(f32 fidx);
f32 StagePathCurve_FindNearest(StagePathCurve *self, const CourseVec3 *pos, f32 coursePos);
void StagePathCurve_GetSegment(StagePathCurve *self, BezierPoints *points, s32 segment, s32 backwards);
f32 CRaceAICtrl_DistanceToLine(CRaceAICtrlEx *self, CourseVec3 *toLine, const CourseVec3 *linePos, const CourseVec3 *lineDir, const CourseVec3 *pos, s32 a);
f32 Racer_GetMaxSpeed(Racer *racer);
}

static inline bool IsAirborne(CRaceAICtrlEx *self) {
    return self->unk160 >= 3.0f;
}

static inline f32 LengthSq(const CourseVec3 *vec) {
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

static inline f32 CosRad(f32 radians) {
    return CosFIdx__Q24nw4r4mathFf(radians * (256.0f / (2.0f * 3.1415927f)));
}

static inline f32 CosDeg(f32 degrees) {
    return CosRad(3.1415927f * degrees / 180.0f);
}

/* brakes when the bike faces the wrong way or the edge of the course and is close to the line there */
extern "C" void CRaceAICtrl_CheckCourseEdge(CRaceAICtrlEx *self, Racer *racer) {
    if (!IsAirborne(self)) {
        if (self->unk14C[2] <= 0.0f) {
            if (self->unk14C[0] <= 0.0f && self->unk14C[1] <= 0.0f) {
                f32 facing = Vec3_Dot(self->facing, self->nextLineDir);

                if (facing < CosDeg(150.0f)) {
                    if (!(self->speed >= 25.0f) || !(self->unk110 > 20.0f)) {
                        Bezier bezier;
                        BezierPoints points;
                        CourseVec3 point;
                        CourseVec3 tangent;
                        StagePathCurve *curve;
                        f32 coursePos;

                        Bezier_ctor(&bezier);
                        curve = ((StagePath *)self->stage->path)->curves;
                        coursePos = StagePathCurve_FindNearest(curve, &self->pos, -1.0f);
                        StagePathCurve_GetSegment(curve, &points, (s32)coursePos, 0);
                        Bezier_SetPoints(&bezier, &points);
                        coursePos -= (s32)coursePos;
                        point = Bezier_GetPoint(&bezier, coursePos);
                        tangent = Bezier_GetTangent(&bezier, coursePos);
                        if (LengthSq(&tangent) < 0.0001f) {
                            tangent.x = tangent.y = 0.0f;
                            tangent.z = 1.0f;
                        }
                        tangent.y = 0.0f;
                        point.y = 0.0f;
                        if (CRaceAICtrl_DistanceToLine(self, NULL, &point, &tangent, &self->groundPos, NULL) <= 1.25f * self->ownRadius) {
                            self->brake = 1;
                            self->unk14C[1] = 60.0f;
                        }
                        dtor_8001EF50(&bezier, -1);
                    }
                    return;
                }
                facing = __fabsf(facing);
                if (facing < __fabsf(CosDeg(45.0f))) {
                    if (!(self->speed >= 25.0f) || !(self->unk110 > 20.0f)) {
                        Bezier bezier;
                        BezierPoints points;
                        CourseVec3 point;
                        CourseVec3 tangent;
                        CourseVec3 side;
                        StagePathCurve *curve;
                        f32 coursePos;
                        bool left;

                        Bezier_ctor(&bezier);
                        side = Vec3_Cross(self->facing, CourseVec3(0.0f, 1.0f, 0.0f));
                        left = Vec3_Dot(side, self->nextLineDir) >= 0.0f;
                        if (self->path->reversed) {
                            left = !left;
                        }
                        if (left) {
                            curve = self->outlineLeft;
                        } else {
                            curve = self->outlineRight;
                        }
                        coursePos = StagePathCurve_FindNearest(curve, &self->pos, -1.0f);
                        StagePathCurve_GetSegment(curve, &points, (s32)coursePos, 0);
                        Bezier_SetPoints(&bezier, &points);
                        coursePos -= (s32)coursePos;
                        point = Bezier_GetPoint(&bezier, coursePos);
                        tangent = Bezier_GetTangent(&bezier, coursePos);
                        if (LengthSq(&tangent) < 0.0001f) {
                            tangent.x = tangent.y = 0.0f;
                            tangent.z = 1.0f;
                        }
                        tangent.y = 0.0f;
                        point.y = 0.0f;
                        if (CRaceAICtrl_DistanceToLine(self, NULL, &point, &tangent, &self->groundPos, NULL) <= 1.25f * self->ownRadius) {
                            self->brake = 1;
                            self->unk14C[0] = 45.0f;
                        }
                        dtor_8001EF50(&bezier, -1);
                    }
                }
            } else {
                s32 ready = 0;
                f32 facing = Vec3_Dot(self->facing, self->nextLineDir);
                f32 speed = 0.8f * (3.4f * Racer_GetMaxSpeed(racer) / 15.0f);

                if (self->unk14C[1] > 0.0f) {
                    if (self->speed >= speed && self->unk110 <= -speed && facing >= CosDeg(100.0f)) {
                        ready = 1;
                    }
                    if (!ready) {
                        self->brake = 1;
                    } else {
                        self->unk14C[1] = 0.0f;
                        self->unk14C[2] = 30.0f;
                    }
                } else {
                    if (self->speed >= speed && self->unk110 <= -speed && facing >= CosDeg(50.0f)) {
                        ready = 1;
                    }
                    if (!ready) {
                        self->brake = 1;
                    } else {
                        self->unk14C[0] = 0.0f;
                        self->unk14C[2] = 30.0f;
                    }
                }
            }
        } else {
            self->unk14C[0] = 0.0f;
            self->unk14C[1] = 0.0f;
        }
    } else {
        self->unk14C[0] = 0.0f;
        self->unk14C[1] = 0.0f;
        self->unk14C[2] = 0.0f;
    }
}
#pragma cplusplus reset
