/* game/race1/race_stage_part7.c  0x80051C28-0x80051D1C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

f32 Stage_GetCourseSegmentCount(Stage *self);

/* 80051C28 size 0x4C tested: point count / 3 of the course path | live: returns 27; the 27 segment lengths sum exactly to the course length */
f32 Stage_GetCourseSegmentCount(Stage *self) {
    return (f32) (*self->path->curves->pointCount / 3);
}

/* 80051C74 size 0xA8 likely: evaluates the course spline at a position | live: ran only where expected */
typedef struct Bezier { RaceVec3 coeff[4]; } Bezier; /* size 0x30 */
void StagePathCurve_GetSegment(StagePathCurve *curve, RaceVec3 *points, s32 segment, s32 wrap);
void Bezier_ctor(Bezier *self);
void Bezier_SetPoints(Bezier *self, RaceVec3 *points);
void Bezier_GetPoint(RaceVec3 *out, Bezier *self, f32 t);
void dtor_8001EF50(Bezier *self, s32 mode);

/* Returns the point in space that belongs to a course position. The whole part of coursePos is the number of
 * the segment, the rest is the way through it (0 to 1). */
void Stage_GetCoursePoint(RaceVec3 *out, Stage *self, f32 coursePos) {
    RaceVec3 points[4];
    Bezier bezier;
    s32 segment = (s32)coursePos;
    f32 t = coursePos - segment;

    /* Each segment is a Bezier curve with four points. */
    StagePathCurve_GetSegment(self->path->curves, points, segment, 0);
    Bezier_ctor(&bezier);
    Bezier_SetPoints(&bezier, points);
    Bezier_GetPoint(out, &bezier, t);
    dtor_8001EF50(&bezier, -1);
}
