/* game/race2/race_shot__8009B820.c: Shot_HomeAlongCourse. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009B820 size 0xABC likely: steers velocity along course path curve, turn limited by table 802A6958 | live: ran only where expected */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3e.h"
extern "C" {
struct StagePathCurve;
struct StagePath {
    u8 unk0[8];
    StagePathCurve *curve; /* 0x8 */
};
struct Stage {
    u8 unk0[0x434];
    StagePath *path; /* 0x434 */
    void *aiPath; /* 0x438 */
    StagePath *outlineLeft; /* 0x43C */
    StagePath *outlineRight; /* 0x440 */
};
struct RaceV {
    u8 unk0[0xDC];
    s32 racerCount; /* 0xDC */
    u8 unkE0[0x338];
    u8 soundOn; /* 0x418 */
};
struct RacerView {
    u8 unk0[0x2C];
    s32 index; /* 0x2C */
    u8 unk30[0x3FC];
    VEC3 pos; /* 0x42C */
};
struct Mtx34 {
    Mtx34() {}
    f32 m[3][4];
};
/* ShotRecord of race2.h, corrected */
struct ShotRec {
    u8 unk0[4];
    s16 moveType; /* 0x4 0, 5 course or target; 1 thrown; 2 hit, then area; 3 box; 4 cone */
    s16 flags; /* 0x6 1 = goes on after a hit */
    s16 lifetime; /* 0x8 */
    s16 areaLifetime; /* 0xA */
    s16 areaHitFrame; /* 0xC */
    s16 homingLevel; /* 0xE index of the turn rate tables */
    s16 loopSeId; /* 0x10 */
    f32 flySpeed; /* 0x14 factor for the start velocity; 0 = stays in place */
    f32 hitRadius; /* 0x18 copied to Shot.speed (0xE4) */
    f32 areaRadius; /* 0x1C the same for the area phase */
    f32 coneAngle; /* 0x20 radians */
    f32 range; /* 0x24 */
    s16 modelIndex[2]; /* 0x28 per phase, -1 none */
    f32 modelScale[2]; /* 0x2C */
    s16 effectIndex[2]; /* 0x34 per phase, -1 none */
    f32 effectScale[2]; /* 0x38 */
    u8 unk40[4];
};
/* ray for Stage_CheckHit, in the ten times larger units of the stage data */
struct HitRay {
    VEC3 start; /* 0x0 */
    VEC3 end; /* 0xC */
    s32 kind; /* 0x18 */
    s32 unk1C; /* 0x1C */
    VEC3 hitPos; /* 0x20 */
    u8 unk2C[0x10];
    u32 attr; /* 0x3C of the triangle that was hit */
    u8 unk40[4];
    s32 unk44; /* 0x44 */
};
/* Shot of race2.h with VEC3 members */
struct ShotV {
    void *buf; /* 0x0 */
    void *res; /* 0x4 G3dResource */
    void *model; /* 0x8 */
    AnmSet *anmSet; /* 0xC */
    void *effect; /* 0x10 */
    ShotRec *record; /* 0x14 */
    VEC3 pos; /* 0x18 */
    VEC3 vel; /* 0x24 */
    Mtx34 mtx; /* 0x30 position only */
    Mtx34 drawMtx; /* 0x60 position and yaw */
    VEC3 modelScale; /* 0x90 */
    VEC3 effectScale; /* 0x9C */
    f32 effectScaleBase; /* 0xA8 */
    s32 lifetime; /* 0xAC */
    u8 followsCourse; /* 0xB0 */
    u8 courseDir; /* 0xB1 1 backward, 0 forward */
    u8 unkB2[2];
    s32 pathIndex; /* 0xB4 */
    f32 pathT; /* 0xB8 */
    f32 pathDist; /* 0xBC */
    f32 pathLength; /* 0xC0 */
    s32 unkC4; /* 0xC4 */
    s32 turnWait; /* 0xC8 */
    VEC3 boxHalf; /* 0xCC */
    VEC3 up; /* 0xD8 */
    f32 hitRadius; /* 0xE4 */
    f32 dt; /* 0xE8 1/60 */
    f32 yaw; /* 0xEC */
    s32 phase; /* 0xF0 0 flying, 1 area */
    s32 phaseFrame; /* 0xF4 */
    f32 groundHeight; /* 0xF8 */
    RacerView *owner; /* 0xFC */
    void *files; /* 0x100 RaceResource */
    Stage *course; /* 0x104 */
    RaceV *race; /* 0x108 */
    RacerView *target; /* 0x10C */
    u32 state; /* 0x110 1 free, 2 active, 0x10 pierces, 0x100 loop SE, 0x10000 drawable */
    s16 damage[4]; /* 0x114 */
    u32 damageFlags; /* 0x11C */
    s16 unk120; /* 0x120 */
    s16 boxHit; /* 0x122 -1 until the box test hit something */
    s16 hitCount; /* 0x124 */
    s16 hitRacer[8]; /* 0x126 */
    u8 unk136[2];
    s32 seHandle; /* 0x138 */
    u8 canHitOwner; /* 0x13C */
};
struct Bezier {
    VEC3 coeff[4];
};
f64 acos(f64 x);
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s16 inCharge);
void Mtx34_Identity(Mtx34 *mtx);
void Mtx34_SetRotXYZRad(Mtx34 *mtx, f32 x, f32 y, f32 z);
VEC3 Mtx34_MultVec(Mtx34 *mtx, VEC3 *v);
void *Bezier_ctor(Bezier *self);
void dtor_8001EF50(Bezier *self, s32 inCharge);
void Bezier_SetPoints(Bezier *self, VEC3 *points);
VEC3 Bezier_GetPoint(Bezier *self, f32 t);
f32 Bezier_GetLength(Bezier *self);
f32 Bezier_GetLengthTo(Bezier *self, f32 t);
f32 Bezier_FindParamByLength(Bezier *self, f32 length);
f32 Bezier_FindNearestPoint(Bezier *self, VEC3 pos, f32 *distance, VEC3 *nearest);
f32 StagePathCurve_FindNearest(StagePathCurve *self, const VEC3 *pos, f32 coursePos);
void StagePathCurve_GetSegment(StagePathCurve *self, VEC3 *points, s32 segment, s32 backwards);
s32 StagePathCurve_AddSegment(StagePathCurve *self, s32 segment, s32 step);
RacerView *RaceManager_GetRacer(RaceV *self, s32 index);
s32 Racer_CanBeTargeted(RacerView *self);
/* one entry per homing level */
extern f32 sShotCourseTurnRate[6];
extern const s32 sShotCourseTurnInterval[6]; /* frames between two turns */
extern const s32 sShotTargetSearchInterval[6]; /* frames between two target searches */

/* Steers a homing shot without a target along the course and looks for a racer to lock on to. */
void Shot_HomeAlongCourse(ShotV *self) {
    if (!(self->record->flySpeed <= 0.0f)) {
        VEC3 racerPos[8];
        VEC3 racerDir[8];
        Bezier bezier;
        VEC3 points[4];
        Mtx34 rot;
        f32 racerDistance[8];
        s32 racerIndex[8];
        VEC3 pos;
        VEC3 coursePoint;
        VEC3 courseDir;
        VEC3 vel;
        VEC3 velDir;
        VEC3 side;
        f32 distance;
        StagePathCurve *curve;
        StagePathCurve *outline;
        s32 segment;

        Bezier_ctor(&bezier);
        curve = self->course->path->curve;
        if (self->turnWait <= 0 || self->unkC4 <= 0) {
            pos = self->pos;
            pos.y = 0.0f;
            StagePathCurve_GetSegment(curve, points, self->pathIndex, 0);
            Bezier_SetPoints(&bezier, points);
            self->pathT = Bezier_FindNearestPoint(&bezier, pos, &distance, NULL);
            if (self->pathT < 0.0f || 1.0f < self->pathT) {
                if (1.0f < self->pathT) {
                    self->pathIndex = StagePathCurve_AddSegment(curve, self->pathIndex, 1);
                } else if (self->pathT < 0.0f) {
                    self->pathIndex = StagePathCurve_AddSegment(curve, self->pathIndex, -1);
                }
                StagePathCurve_GetSegment(curve, points, self->pathIndex, 0);
                Bezier_SetPoints(&bezier, points);
                self->pathT = Bezier_FindNearestPoint(&bezier, pos, &distance, NULL);
                self->pathLength = Bezier_GetLength(&bezier);
            }
            self->pathDist = Bezier_GetLengthTo(&bezier, self->pathT);
            f32 ahead = self->record->flySpeed / 4.0f;
            segment = self->pathIndex;
            f32 length;
            f32 segmentLength = self->pathLength;
            if (self->courseDir == 0) {
                length = self->pathDist + ahead;
                while (length > segmentLength) {
                    segment = StagePathCurve_AddSegment(curve, segment, 1);
                    StagePathCurve_GetSegment(curve, points, segment, 0);
                    Bezier_SetPoints(&bezier, points);
                    length -= segmentLength;
                    segmentLength = Bezier_GetLength(&bezier);
                }
            } else {
                length = self->pathDist - ahead;
                while (0.0f > length) {
                    segment = StagePathCurve_AddSegment(curve, segment, -1);
                    StagePathCurve_GetSegment(curve, points, segment, 0);
                    Bezier_SetPoints(&bezier, points);
                    length += Bezier_GetLength(&bezier);
                }
            }
            coursePoint = Bezier_GetPoint(&bezier, Bezier_FindParamByLength(&bezier, length));
            courseDir = coursePoint - pos;
            courseDir.y = 0.0f;
            if (courseDir.LenSq() < 0.0001f) {
                courseDir.x = courseDir.y = 0.0f;
                courseDir.z = 1.0f;
            } else {
                courseDir = Vec3_Normalize(courseDir);
            }
        }
        if (self->turnWait > 0) {
            self->turnWait--;
        } else {
            Mtx34_ctor(&rot);
            vel = self->vel;
            vel.y = 0.0f;
            velDir = Vec3_Normalize(vel);
            f32 dot = Vec3_Dot(velDir, courseDir);
            if (dot > 1.0f) {
                dot = 1.0f;
            } else if (dot < -1.0f) {
                dot = -1.0f;
            }
            f32 angle = acos(dot);
            if (angle > sShotCourseTurnRate[self->record->homingLevel]) {
                angle = sShotCourseTurnRate[self->record->homingLevel];
            }
            side = Vec3_Cross(velDir, VEC3(0.0f, 1.0f, 0.0f));
            if (Vec3_Dot(courseDir, side) >= 0.0f) {
                angle *= -1.0f;
            }
            Mtx34_Identity(&rot);
            Mtx34_SetRotXYZRad(&rot, 0.0f, angle, 0.0f);
            vel = Mtx34_MultVec(&rot, &vel);
            self->vel.x = vel.x;
            self->vel.z = vel.z;
            self->turnWait = sShotCourseTurnInterval[self->record->homingLevel];
            Mtx34_dtor(&rot, -1);
        }
        if (self->unkC4 > 0) {
            self->unkC4--;
        } else {
            VEC3 front = self->vel;
            f32 minDot = CosRad(self->record->coneAngle);
            f32 range = self->record->range;
            s32 racerCount = self->race->racerCount;
            s32 ownerIndex = self->owner->index;
            s32 count = 0;

            pos = self->pos;
            pos.y -= self->groundHeight;
            front.y = 0.0f;
            front = Vec3_Normalize(front);
            for (s32 i = 0; i < racerCount; i++) {
                if (i != ownerIndex && Racer_CanBeTargeted(RaceManager_GetRacer(self->race, i))) {
                    VEC3 targetPos = RaceManager_GetRacer(self->race, i)->pos;
                    VEC3 dir = targetPos - pos;
                    if (10.0f >= FAbs(dir.y)) {
                        dir.y = 0.0f;
                        f32 length = Vec3_Length(dir);
                        if (length < range) {
                            dir = Vec3_Normalize(dir);
                            if (Vec3_Dot(dir, front) >= minDot) {
                                racerPos[count] = targetPos;
                                racerDir[count] = dir;
                                racerDistance[count] = length;
                                racerIndex[count] = i;
                                count++;
                            }
                        }
                    }
                }
            }
            if (count > 0) {
                VEC3 courseSide = Vec3_Cross(courseDir, VEC3(0.0f, 1.0f, 0.0f));
                f32 best = -1.0f;
                s32 bestIndex = -1;
                for (s32 i = 0; i < count; i++) {
                    s32 isLeft = !(Vec3_Dot(courseSide, racerDir[i]) >= 0.0f);
                    if (self->courseDir != 0) {
                        isLeft = !isLeft;
                    }
                    if (isLeft) {
                        outline = self->course->outlineLeft->curve;
                    } else {
                        outline = self->course->outlineRight->curve;
                    }
                    f32 outlinePos = StagePathCurve_FindNearest(outline, &racerPos[i], -1.0f);
                    StagePathCurve_GetSegment(outline, points, (s32)outlinePos, 0);
                    Bezier_SetPoints(&bezier, points);
                    VEC3 toOutline;
                    toOutline = Bezier_GetPoint(&bezier, outlinePos - (s32)outlinePos) - pos;
                    toOutline.y = 0.0f;
                    if (Vec3_Length(toOutline) >= racerDistance[i]) {
                        if (best < 0.0f || best > racerDistance[i]) {
                            best = racerDistance[i];
                            bestIndex = racerIndex[i];
                        }
                    }
                }
                if (bestIndex >= 0) {
                    self->target = RaceManager_GetRacer(self->race, bestIndex);
                }
            }
            self->unkC4 = sShotTargetSearchInterval[self->record->homingLevel];
        }
        dtor_8001EF50(&bezier, -1);
    }
}
}
#pragma cplusplus reset
