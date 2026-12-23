/* game/race1/race_stage__80054C88.c: Stage_CalcCourseLengths. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 80054C88 size 0x260 tested: sums spline segment lengths | live: off: only course length and goal distance stay unset */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
/* cubic Bezier piece of a course curve */
typedef struct Bezier {
    u8 unk0[0x30];
} Bezier; /* size 0x30 */
typedef struct BezierPoints {
    RaceVec3 point[4];
} BezierPoints; /* size 0x30 */

void StagePathCurve_GetSegment(StagePathCurve *self, BezierPoints *points, s32 segment, s32 a);
void *Bezier_ctor(Bezier *self);
void Bezier_SetPoints(Bezier *self, BezierPoints *points);
f32 Bezier_GetLengthTo(Bezier *self, f32 t);
void dtor_8001EF50(Bezier *self, s32 mode);
f32 Bezier_GetLength(Bezier *self);
void *operator_new_array(u32 size, s32 heap);

}

static inline StagePathCurve *GetCurve(Stage *self) {
    return self->path->curves;
}

/* measures every course segment and the way from the first point to the goal line */
extern "C" void Stage_CalcCourseLengths(Stage *self) {
    StagePathCurve *curve = GetCurve(self);
    s32 segmentCount = *curve->pointCount / 3;

    self->segmentLength = (f32 *)operator_new_array(segmentCount * sizeof(f32), 0);
    self->courseLength = 0.0f;
    for (s32 i = 0; i < segmentCount; i++) {
        BezierPoints points;
        Bezier bezier;

        StagePathCurve_GetSegment(curve, &points, i, 0);
        Bezier_ctor(&bezier);
        Bezier_SetPoints(&bezier, &points);
        self->segmentLength[i] = Bezier_GetLength(&bezier);
        self->courseLength += self->segmentLength[i];
        dtor_8001EF50(&bezier, -1);
    }
    {
        BezierPoints goalPoints;
        Bezier goalBezier;
        s32 segment = self->goalCoursePos;

        self->goalDistance = 0.0f;
        for (s32 i = 0; i < segment; i++) {
            self->goalDistance += self->segmentLength[i];
        }
        StagePathCurve_GetSegment(curve, &goalPoints, segment, 0);
        Bezier_ctor(&goalBezier);
        Bezier_SetPoints(&goalBezier, &goalPoints);
        self->goalDistance += Bezier_GetLengthTo(&goalBezier, self->goalCoursePos - segment);
        dtor_8001EF50(&goalBezier, -1);
    }
}
#pragma cplusplus reset
