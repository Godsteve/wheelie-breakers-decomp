/* game/race2/race_shot__8009B574.c: Shot_InitCourseFollow. Belongs to game/race2/race_shot.c, kept apart because its declarations differ from its neighbours'. */
/* 8009B574 size 0x2AC likely: finds nearest course path curve and direction at spawn | live: ran only where expected */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
struct Bezier {
    VEC3 coeff[4];
};
struct StagePathCurve;
struct StagePath {
    u8 unk0[8];
    StagePathCurve *curve; /* 0x8 */
};
struct CourseView {
    u8 unk0[0x434];
    StagePath *path; /* 0x434 */
};
struct RacerView {
    u8 unk0[0x42C];
    VEC3 pos; /* 0x42C */
};
struct ShotView {
    u8 unk0[0x14];
    ShotRecord *record; /* 0x14 */
    VEC3 pos; /* 0x18 */
    VEC3 vel; /* 0x24 */
    u8 unk30[0x81];
    s8 courseDir; /* 0xB1 1 backward, 0 forward */
    u8 unkB2[2];
    s32 pathIndex; /* 0xB4 */
    f32 pathT; /* 0xB8 */
    f32 pathDist; /* 0xBC */
    f32 pathLength; /* 0xC0 */
    u8 unkC4[0x38];
    RacerView *owner; /* 0xFC */
    void *files; /* 0x100 */
    CourseView *course; /* 0x104 */
    void *race; /* 0x108 */
    RacerView *target; /* 0x10C */
};
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);
void *Bezier_ctor(Bezier *self);
void dtor_8001EF50(Bezier *self, s32 inCharge);
void Bezier_SetPoints(Bezier *self, VEC3 *points);
f32 Bezier_GetLength(Bezier *self);
f32 Bezier_GetLengthTo(Bezier *self, f32 t);
VEC3 Bezier_GetTangent(Bezier *self, f32 t);
f32 StagePathCurve_FindNearest(StagePathCurve *self, const VEC3 *pos, f32 coursePos);
void StagePathCurve_GetSegment(StagePathCurve *self, VEC3 *points, s32 segment, s32 backwards);

static inline VEC3 GetPos(const RacerView *racer) {
    return racer->pos;
}

/* Finds the place on the course path where a homing shot without a target starts to follow it. */
void Shot_InitCourseFollow(ShotView *self) {
    if (self->target == NULL && !(self->record->homingLookAhead <= 0.0f)) {
        Bezier bezier;
        VEC3 points[4];
        VEC3 tangent;
        VEC3 dir;
        Bezier_ctor(&bezier);
        StagePathCurve *curve = self->course->path->curve;
        f32 coursePos = StagePathCurve_FindNearest(curve, &GetPos(self->owner), -1.0f);
        self->pathIndex = (s32)coursePos;
        StagePathCurve_GetSegment(curve, points, (s32)coursePos, 0);
        Bezier_SetPoints(&bezier, points);
        self->pathT = coursePos - (s32)coursePos;
        self->pathLength = Bezier_GetLength(&bezier);
        self->pathDist = Bezier_GetLengthTo(&bezier, coursePos - (s32)coursePos);
        tangent = Bezier_GetTangent(&bezier, coursePos - (s32)coursePos);
        if (tangent.LenSq() < 0.0001f) {
            tangent.x = tangent.y = 0.0f;
            tangent.z = 1.0f;
        } else {
            tangent = Vec3_Normalize(tangent);
        }
        dir = Vec3_Normalize(self->vel);
        if (Vec3_Dot(tangent, dir) >= 0.0f) {
            self->courseDir = 0;
        } else {
            self->courseDir = 1;
        }
        dtor_8001EF50(&bezier, -1);
    }
}
}
#pragma cplusplus reset
