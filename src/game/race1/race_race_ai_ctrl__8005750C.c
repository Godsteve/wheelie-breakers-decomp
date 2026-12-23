/* game/race1/race_race_ai_ctrl__8005750C.c: CRaceAICtrl_AvoidRacers. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 8005750C size 0x25D0 tested: sorts nearby racers and steers around them | live: off: only the avoid part of the steering 0 */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"
#include "wb/lib_r4b.h"
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
extern "C" {
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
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
    f32 heightLimit; /* 0x30 racers further above or below are ignored */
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
    f32 drawPointTime; /* 0x134 frames to the draw point */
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
typedef struct Bezier {
    VEC3 coeff[4]; /* 0x0 */
} Bezier; /* size 0x30 */
typedef struct BezierPoints {
    VEC3 pos[4]; /* 0x0 */
} BezierPoints; /* size 0x30 */
/* Racer with the fields used here */
typedef struct AvoidRacer {
    u8 unk0[0x2C];
    s32 racerNo; /* 0x2C */
    u8 unk30[0x2A4];
    f32 radius; /* 0x2D4 */
    u8 unk2D8[0x154];
    VEC3 pos; /* 0x42C */
    VEC3 velocity; /* 0x438 per second */

    VEC3 GetPos() const { return pos; }
    VEC3 GetVelocity() const { return velocity; }
} AvoidRacer;
typedef struct AvoidRace {
    u8 unk0[0xDC];
    s32 racerCount; /* 0xDC */
} AvoidRace;
/* another racer that could be hit */
typedef struct Obstacle {
    VEC3 pos; /* 0x0 on the ground */
    VEC3 move; /* 0xC in the time that is looked ahead */
    VEC3 hitPos; /* 0x18 where it is at the time of the collision */
    VEC3 left; /* 0x24 its left edge */
    VEC3 right; /* 0x30 */
    VEC3 farLeft; /* 0x3C place to pass it on the left */
    VEC3 farRight; /* 0x48 */
    f32 distance; /* 0x54 */
    f32 side; /* 0x58 distance from the own direction, negative on the right side */
    f32 unk5C;
    f32 radius; /* 0x60 */
    u8 isFirst; /* 0x64 hit before all others */
} Obstacle; /* size 0x68 */

void *Bezier_ctor(Bezier *self);
void dtor_8001EF50(Bezier *self, s32 mode);
}
struct CMtx34 : Mtx34 {
    CMtx34() { Mtx34_ctor(this); }
    ~CMtx34() { Mtx34_dtor(this, -1); }
};
struct CBezier : Bezier {
    CBezier() { Bezier_ctor(this); }
    ~CBezier() { dtor_8001EF50(this, -1); }
};
extern "C" {
s32 RacerDuel_HasEffect36(void *duel);
void Mtx34_Identity(Mtx34 *self);
void Mtx34_SetRotXYZRad(Mtx34 *self, f32 x, f32 y, f32 z);
VEC3 Mtx34_GetAxisZ(const Mtx34 *self);
CMtx34 Racer_GetMtx(AvoidRacer *self);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
AvoidRacer *RaceManager_GetRacer(AvoidRace *race, s32 racerNo);
void Bezier_SetPoints(Bezier *self, const BezierPoints *points);
VEC3 Bezier_GetPoint(const Bezier *self, f32 t);
VEC3 Bezier_GetTangent(const Bezier *self, f32 t);
f32 StagePathCurve_FindNearest(StagePathCurve *self, const VEC3 *pos, f32 coursePos);
void StagePathCurve_GetSegment(StagePathCurve *self, BezierPoints *points, s32 segment, s32 backwards);
f32 CRaceAICtrl_DistanceToLine(CRaceAICtrlEx *self, VEC3 *toLine, const VEC3 *linePos, const VEC3 *lineDir, const VEC3 *pos, s32 wantSide);
s32 RaceAI_CompareSide(const void *a, const void *b);
void qsort(void *base, u32 count, u32 size, s32 (*compare)(const void *, const void *));
}

inline f32 LengthSq(const VEC3 &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}
inline f32 LengthXZ(const VEC3 &v) {
    return FSqrt(v.x * v.x + v.z * v.z);
}

/* obstacles[no] with the offset calculated as a signed number */
inline Obstacle &ObstacleAt(Obstacle *list, s32 no) {
    return *(Obstacle *)((u8 *)list + no * (s32)sizeof(Obstacle));
}
/* steers around other racers that would be hit soon: first checks the way to the draw point, then the steering of the line */
extern "C" void CRaceAICtrl_AvoidRacers(CRaceAICtrlEx *self, AvoidRacer *racer, void *duel) {
    s32 last;
    s32 hit;
    s32 i;
    s32 count;
    f32 otherRadius;
    f32 steerLeft;
    f32 steerRight;
    f32 lookAhead;
    f32 lastRadius;

    if (self->brake || self->speed < 1.0f || self->unk110 < 0.01f) {
        return;
    }
    lookAhead = RacerDuel_HasEffect36(duel) ? 35.0f : 70.0f;
    AvoidRacer *racers[8] = {NULL};
    Obstacle obstacles[10];
    CMtx34 rot;
    VEC3 point;
    VEC3 pos;
    VEC3 toOther;
    VEC3 dir;
    VEC3 otherMove;
    VEC3 passDir;
    VEC3 move;
    VEC3 turnedMove;
    VEC3 moveDir;
    VEC3 moveSide;
    VEC3 up(0.0f, 1.0f, 0.0f);
    VEC3 farSide = Vec3_Cross(self->farDir, up);
    s32 ownNo = racer->racerNo;
    s32 racerCount = ((AvoidRace *)self->race)->racerCount;

    for (i = 0; i < racerCount; i++) {
        racers[i] = RaceManager_GetRacer((AvoidRace *)self->race, i);
    }
    if (0.0f != self->steerPart[1]) {
        move = racer->GetVelocity() * self->drawPointTime * 1.0f / 60.0f;
        f32 reach = Vec3_Length(move);
        f32 steer = Clamp(self->steerPart[1], -1.0f, 1.0f);

        Mtx34_Identity(&rot);
        Mtx34_SetRotXYZRad(&rot, 0.0f, steer * DegToRad(self->turnRate), 0.0f);
        turnedMove = Mtx34_MultVec(&rot, &move);
        moveDir = Vec3_Normalize(turnedMove);
        last = -1;
        for (i = 0; i < racerCount; i++) {
            if (i != ownNo) {
                AvoidRacer *other = racers[i];

                hit = 0;
                point = pos = other->GetPos();
                otherMove = other->GetVelocity() * self->drawPointTime * 1.0f / 60.0f;
                otherMove.y = 0.0f;
                pos.y = 0.0f;
                toOther = point - self->pos;
                otherRadius = other->radius;
                f32 distance = LengthXZ(toOther);

                if (self->heightLimit >= FAbs(toOther.y)) {
                    toOther.y = 0.0f;
                    if (distance <= 1.1f * (self->ownRadius + otherRadius)) {
                        if (0.0f < distance) {
                            if (LengthSq(toOther) < 0.0001f) {
                                dir = Mtx34_GetAxisZ(&Racer_GetMtx(racer));
                            }
                            dir = Vec3_Normalize(toOther);
                            if (Vec3_Dot(moveDir, dir) > 0.0f) {
                                hit = 1;
                            }
                        }
                    } else {
                        if (distance <= reach) {
                            if (LengthSq(toOther) < 0.0001f) {
                                dir = Mtx34_GetAxisZ(&Racer_GetMtx(racer));
                            }
                            dir = Vec3_Normalize(toOther);
                            if (Vec3_Dot(moveDir, dir) > 0.0f) {
                                hit = 1;
                            }
                        }
                        if (!hit) {
                            toOther = pos + otherMove - self->groundPos;
                            if (Vec3_Length(toOther) <= reach) {
                                if (LengthSq(toOther) < 0.0001f) {
                                    dir = Mtx34_GetAxisZ(&Racer_GetMtx(racer));
                                }
                                dir = Vec3_Normalize(toOther);
                                if (Vec3_Dot(moveDir, dir) > 0.0f) {
                                    hit = 1;
                                }
                            }
                        }
                    }
                }
                if (hit) {
                    last++;
                    obstacles[last].pos = pos;
                    obstacles[last].move = otherMove;
                    obstacles[last].radius = otherRadius;
                }
            }
        }
        count = last + 1;
        hit = 0;
        if (count > 0) {
            for (i = 0; i < count; i++) {
                pos = obstacles[i].pos;
                otherMove = obstacles[i].move;
                f32 radius = obstacles[i].radius;

                if (Vec3_Length(pos - self->groundPos) <= self->ownRadius + radius) {
                    hit = 1;
                    break;
                }
                f32 enterX;
                f32 leaveX;
                f32 enterZ;
                f32 leaveZ;

                if (FAbs(turnedMove.x - otherMove.x) >= 0.001f) {
                    enterX = (pos.x - self->groundPos.x - 1.1f * (self->ownRadius + radius)) / (turnedMove.x - otherMove.x);
                    leaveX = (pos.x - self->groundPos.x - -1.1f * (self->ownRadius + radius)) / (turnedMove.x - otherMove.x);
                    if (enterX > leaveX) {
                        f32 swap = enterX;

                        enterX = leaveX;
                        leaveX = swap;
                    }
                } else if (self->groundPos.x - 1.1f * (self->ownRadius + radius) <= pos.x && pos.x <= self->groundPos.x + 1.1f * (self->ownRadius + radius)) {
                    leaveX = enterX = 0.0f;
                } else {
                    leaveX = enterX = -1.0f;
                }
                if (FAbs(turnedMove.z - otherMove.z) >= 0.001f) {
                    enterZ = (pos.z - self->groundPos.z - 1.1f * (self->ownRadius + radius)) / (turnedMove.z - otherMove.z);
                    leaveZ = (pos.z - self->groundPos.z - -1.1f * (self->ownRadius + radius)) / (turnedMove.z - otherMove.z);
                    if (enterZ > leaveZ) {
                        f32 swap = enterZ;

                        enterZ = leaveZ;
                        leaveZ = swap;
                    }
                } else if (self->groundPos.z - 1.1f * (self->ownRadius + radius) <= pos.z && pos.z <= self->groundPos.z + 1.1f * (self->ownRadius + radius)) {
                    leaveZ = enterZ = 0.0f;
                } else {
                    leaveZ = enterZ = -1.0f;
                }
                if (leaveX >= 0.0f && leaveZ >= 0.0f) {
                    if (enterX < 0.0f) {
                        enterX = 0.0f;
                    }
                    if (enterZ < 0.0f) {
                        enterZ = 0.0f;
                    }
                    if (enterX <= leaveZ && enterZ <= leaveX) {
                        f32 time = enterX < enterZ ? enterX : enterZ;

                        if (time <= 1.0f) {
                            dir = (pos + otherMove * time) - (self->groundPos + turnedMove * time);
                            if (LengthSq(dir) < 0.0001f) {
                                dir = Mtx34_GetAxisZ(&Racer_GetMtx(racer));
                            }
                            dir = Vec3_Normalize(dir);
                            if (Vec3_Dot(moveDir, dir) > 0.0f) {
                                hit = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (!hit) {
            return;
        }
    }
    self->steerPart[1] = 0.0f;
    move = racer->GetVelocity() * lookAhead * 1.0f / 60.0f;
    f32 reach = Vec3_Length(move);
    f32 steer = Clamp(self->steerPart[0], -1.0f, 1.0f);

    Mtx34_Identity(&rot);
    Mtx34_SetRotXYZRad(&rot, 0.0f, steer * DegToRad(self->turnRate), 0.0f);
    turnedMove = Mtx34_MultVec(&rot, &move);
    moveDir = Vec3_Normalize(turnedMove);
    moveSide = Vec3_Cross(moveDir, up);
    last = -1;
    for (i = 0; i < racerCount; i++) {
        if (i != ownNo) {
            AvoidRacer *other = racers[i];

            hit = 0;
            point = pos = other->GetPos();
            otherMove = other->GetVelocity() * lookAhead * 1.0f / 60.0f;
            otherMove.y = 0.0f;
            pos.y = 0.0f;
            toOther = point - self->pos;
            otherRadius = other->radius;
            f32 distance = LengthXZ(toOther);

            if (self->heightLimit >= FAbs(toOther.y)) {
                toOther.y = 0.0f;
                if (distance <= 1.1f * (self->ownRadius + otherRadius)) {
                    if (0.0f < distance) {
                        if (LengthSq(toOther) < 0.0001f) {
                            dir = Mtx34_GetAxisZ(&Racer_GetMtx(racer));
                        }
                        dir = Vec3_Normalize(toOther);
                        if (Vec3_Dot(moveDir, dir) > 0.0f) {
                            hit = 1;
                        }
                    }
                } else {
                    if (distance <= reach) {
                        if (LengthSq(toOther) < 0.0001f) {
                            dir = Mtx34_GetAxisZ(&Racer_GetMtx(racer));
                        }
                        dir = Vec3_Normalize(toOther);
                        if (Vec3_Dot(moveDir, dir) > 0.0f) {
                            hit = 1;
                        }
                    }
                    if (!hit) {
                        toOther = pos + otherMove - self->groundPos;
                        if (Vec3_Length(toOther) <= reach) {
                            if (LengthSq(toOther) < 0.0001f) {
                                dir = Mtx34_GetAxisZ(&Racer_GetMtx(racer));
                            }
                            dir = Vec3_Normalize(toOther);
                            if (Vec3_Dot(moveDir, dir) > 0.0f) {
                                hit = 1;
                            }
                        }
                    }
                }
            }
            if (hit) {
                last++;
                obstacles[last].pos = pos;
                obstacles[last].move = otherMove;
                obstacles[last].radius = otherRadius;
            }
        }
    }
    count = last + 1;
    if (count > 0) {
        f32 hitTimes[10];
        s32 found;
        f32 firstTime = 10.0f * lookAhead;

        found = 0;
        for (i = 0; i < count; i++) {
            pos = obstacles[i].pos;
            otherMove = obstacles[i].move;
            /* the original reads the radius of the last entry here, not of the current one */
            lastRadius = obstacles[last].radius;
            hitTimes[i] = 1.0f + lookAhead;
            if (Vec3_Length(pos - self->groundPos) <= self->ownRadius + lastRadius) {
                hitTimes[i] = 0.0f;
                firstTime = 0.0f;
                found = 1;
            } else {
                f32 speed = Vec3_Length(otherMove);
                f32 enterX;
                f32 leaveX;
                f32 enterZ;
                f32 leaveZ;

                if (FAbs(turnedMove.x - otherMove.x) >= 0.001f) {
                    f32 ownPart = 1.0f + FAbs(0.5f * turnedMove.x / reach);
                    f32 otherPart = speed > 0.0f ? 1.0f + FAbs(0.5f * otherMove.x / speed) : 0.0f;

                    enterX = (pos.x - self->groundPos.x - (self->ownRadius * ownPart + lastRadius * otherPart)) / (turnedMove.x - otherMove.x);
                    leaveX = (pos.x - self->groundPos.x - -(self->ownRadius * ownPart + lastRadius * otherPart)) / (turnedMove.x - otherMove.x);
                    if (enterX > leaveX) {
                        f32 swap = enterX;

                        enterX = leaveX;
                        leaveX = swap;
                    }
                } else if (self->groundPos.x - 1.1f * (self->ownRadius + lastRadius) <= pos.x && pos.x <= self->groundPos.x + 1.1f * (self->ownRadius + lastRadius)) {
                    leaveX = enterX = 0.0f;
                } else {
                    leaveX = enterX = -1.0f;
                }
                if (FAbs(turnedMove.z - otherMove.z) >= 0.001f) {
                    f32 ownPart = 1.0f + FAbs(0.5f * turnedMove.z / reach);
                    f32 otherPart = speed > 0.0f ? 1.0f + FAbs(0.5f * otherMove.z / speed) : 0.0f;

                    enterZ = (pos.z - self->groundPos.z - (self->ownRadius * ownPart + lastRadius * otherPart)) / (turnedMove.z - otherMove.z);
                    leaveZ = (pos.z - self->groundPos.z - -(self->ownRadius * ownPart + lastRadius * otherPart)) / (turnedMove.z - otherMove.z);
                    if (enterZ > leaveZ) {
                        f32 swap = enterZ;

                        enterZ = leaveZ;
                        leaveZ = swap;
                    }
                } else if (self->groundPos.z - 1.1f * (self->ownRadius + lastRadius) <= pos.z && pos.z <= self->groundPos.z + 1.1f * (self->ownRadius + lastRadius)) {
                    leaveZ = enterZ = 0.0f;
                } else {
                    leaveZ = enterZ = -1.0f;
                }
                if (leaveX >= 0.0f && leaveZ >= 0.0f) {
                    if (enterX < 0.0f) {
                        enterX = 0.0f;
                    }
                    if (enterZ < 0.0f) {
                        enterZ = 0.0f;
                    }
                    if (enterX <= leaveZ && enterZ <= leaveX) {
                        f32 time = enterX < enterZ ? enterX : enterZ;

                        if (time <= 1.5f) {
                            dir = (pos + otherMove * time) - (self->groundPos + turnedMove * time);
                            if (LengthSq(dir) < 0.0001f) {
                                dir = Mtx34_GetAxisZ(&Racer_GetMtx(racer));
                            }
                            dir = Vec3_Normalize(dir);
                            if (Vec3_Dot(moveDir, dir) > 0.0f) {
                                hitTimes[i] = time * lookAhead;
                                found = 1;
                                if (firstTime > hitTimes[i]) {
                                    firstTime = hitTimes[i];
                                }
                            }
                        }
                    }
                }
            }
        }
        if (found) {
            CBezier bezier;
            BezierPoints points;
            StagePathCurve *leftLine;
            StagePathCurve *rightLine;
            s32 leftNo;
            s32 rightNo;
            s32 leftFree;
            s32 nearest;
            s32 rightFree;
            f32 avoid;

            nearest = -1;
            for (i = 0; i < count; i++) {
                obstacles[i].hitPos = obstacles[i].pos + obstacles[i].move * (firstTime / lookAhead);
                toOther = obstacles[i].hitPos - self->groundPos;
                obstacles[i].distance = Vec3_Length(toOther);
                obstacles[i].side = Vec3_Length(Vec3_Cross(turnedMove, toOther)) / reach;
                obstacles[i].left = obstacles[i].hitPos + farSide * -(self->ownRadius + obstacles[i].radius);
                obstacles[i].right = obstacles[i].hitPos + farSide * (self->ownRadius + obstacles[i].radius);
                obstacles[i].farLeft = obstacles[i].hitPos + farSide * -(1.25f * self->ownRadius + obstacles[i].radius);
                obstacles[i].farRight = obstacles[i].hitPos + farSide * (1.25f * self->ownRadius + obstacles[i].radius);
                if (LengthSq(toOther) < 0.0001f) {
                    passDir = moveDir;
                } else {
                    passDir = Vec3_Normalize(toOther);
                }
                if (Vec3_Dot(moveSide, passDir) > 0.0f) {
                    obstacles[i].side *= -1.0f;
                }
                if (firstTime == hitTimes[i]) {
                    obstacles[i].isFirst = 1;
                } else {
                    obstacles[i].isFirst = 0;
                }
            }
            qsort(obstacles, count, sizeof(Obstacle), RaceAI_CompareSide);
            for (i = 0; i < count; i++) {
                if (obstacles[i].isFirst) {
                    nearest = i;
                }
            }
            if (obstacles[nearest].distance > self->ownRadius + obstacles[nearest].radius) {
                s32 goLeft;
                f32 coursePos;
                f32 moveAngle;
                bool forward;

                /* racers that are too close together to pass between them count as one */
                rightFree = 1;
                rightNo = nearest;
                for (s32 i = nearest; i > 0; i--) {
                    if (Vec3_Length(obstacles[i].hitPos - ObstacleAt(obstacles, i - 1).hitPos) > self->ownRadius + obstacles[i].radius + obstacles[i - 1].radius) {
                        break;
                    }
                    rightNo = i - 1;
                }
                leftFree = 1;
                leftNo = nearest;
                for (i = nearest; i < count - 1; i++) {
                    if (Vec3_Length(ObstacleAt(obstacles, i + 1).hitPos - obstacles[i].hitPos) > self->ownRadius + obstacles[i + 1].radius + obstacles[i].radius) {
                        break;
                    }
                    leftNo = i + 1;
                }
                forward = Vec3_Dot(self->facing, self->nextLineDir) >= 0.0f;
                if (self->path->reversed) {
                    forward = !forward;
                }
                if (forward) {
                    leftLine = self->outlineLeft;
                    rightLine = self->outlineRight;
                } else {
                    leftLine = self->outlineRight;
                    rightLine = self->outlineLeft;
                }
                {
                    point = obstacles[rightNo].right;
                    point.y = self->pos.y;
                    coursePos = StagePathCurve_FindNearest(rightLine, &point, -1.0f);
                    StagePathCurve_GetSegment(rightLine, &points, (s32)coursePos, 0);
                    Bezier_SetPoints(&bezier, &points);
                    coursePos -= (s32)coursePos;
                    pos = Bezier_GetPoint(&bezier, coursePos);
                    toOther = Bezier_GetTangent(&bezier, coursePos);
                    if (LengthSq(toOther) < 0.0001f) {
                        toOther.x = toOther.y = 0.0f;
                        toOther.z = 1.0f;
                    }
                    toOther.y = 0.0f;
                    pos.y = 0.0f;
                    const VEC3 &edge = obstacles[rightNo].right;

                    if (CRaceAICtrl_DistanceToLine(self, &pos, &pos, &toOther, &edge, 0) <= self->ownRadius || Vec3_Length(pos - self->groundPos) < Vec3_Length(edge - self->groundPos)) {
                        rightNo = -1;
                        rightFree = 0;
                    }
                }
                {
                    point = obstacles[leftNo].left;
                    point.y = self->pos.y;
                    coursePos = StagePathCurve_FindNearest(leftLine, &point, -1.0f);
                    StagePathCurve_GetSegment(leftLine, &points, (s32)coursePos, 0);
                    Bezier_SetPoints(&bezier, &points);
                    coursePos -= (s32)coursePos;
                    pos = Bezier_GetPoint(&bezier, coursePos);
                    toOther = Bezier_GetTangent(&bezier, coursePos);
                    if (LengthSq(toOther) < 0.0001f) {
                        toOther.x = toOther.y = 0.0f;
                        toOther.z = 1.0f;
                    }
                    toOther.y = 0.0f;
                    pos.y = 0.0f;
                    const VEC3 &edge = obstacles[leftNo].left;

                    if (CRaceAICtrl_DistanceToLine(self, &pos, &pos, &toOther, &edge, 0) <= self->ownRadius || Vec3_Length(pos - self->groundPos) < Vec3_Length(edge - self->groundPos)) {
                        leftNo = -1;
                        leftFree = 0;
                    }
                }
                if (leftNo < 0 && rightNo < 0) {
                    leftNo = rightNo = nearest;
                }
                goLeft = 1;
                moveAngle = Atan2F(self->moveDir.x, self->moveDir.z);
                if (firstTime < 4.0f) {
                    firstTime = 4.0f;
                } else if (firstTime > self->farTime) {
                    firstTime = self->farTime;
                }
                if (leftNo >= 0) {
                    passDir = obstacles[leftNo].farLeft - self->groundPos;
                    if (LengthSq(passDir) < 0.0001f) {
                        passDir = self->moveDir;
                    } else {
                        passDir = Vec3_Normalize(passDir);
                    }
                    f32 angle = Atan2F(passDir.x, passDir.z) - moveAngle;

                    angle = NormalizeAngle(angle);
                    steerLeft = FAbs(angle) / DegToRad(self->turnRatePerFrame * firstTime);
                    if (angle < 0.0f) {
                        steerLeft *= -1.0f;
                    }
                }
                if (rightNo >= 0) {
                    passDir = obstacles[rightNo].farRight - self->groundPos;
                    if (LengthSq(passDir) < 0.0001f) {
                        passDir = self->moveDir;
                    } else {
                        passDir = Vec3_Normalize(passDir);
                    }
                    f32 angle = Atan2F(passDir.x, passDir.z) - moveAngle;

                    angle = NormalizeAngle(angle);
                    steerRight = FAbs(angle) / DegToRad(self->turnRatePerFrame * firstTime);
                    if (angle < 0.0f) {
                        steerRight *= -1.0f;
                    }
                }
                if (rightNo >= 0 && leftNo >= 0) {
                    if (FAbs(steerLeft - self->steerPart[0]) < FAbs(steerRight - self->steerPart[0])) {
                        avoid = steerLeft + steerLeft - self->steerPart[0];
                    } else {
                        avoid = steerRight + steerRight - self->steerPart[0];
                        goLeft = 0;
                    }
                } else if (leftNo >= 0) {
                    avoid = steerLeft + steerLeft - self->steerPart[0];
                } else {
                    avoid = steerRight + steerRight - self->steerPart[0];
                    goLeft = 0;
                }
                if (goLeft) {
                    if (leftFree && avoid < self->steerPart[0]) {
                        avoid = self->steerPart[0];
                    }
                } else {
                    if (rightFree && avoid > self->steerPart[0]) {
                        avoid = self->steerPart[0];
                    }
                }
            } else {
                avoid = obstacles[nearest].side < 0.0f ? 2.0f : -2.0f;
            }
            self->steerPart[2] = avoid;
        }
    }
}
#pragma cplusplus reset
