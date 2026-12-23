/* game/race1/race_stage__80051D1C.c: Stage_GetCourseDistance. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 80051D1C size 0x194 likely: distance in metres for a course position | live: ran only where expected */
#include "wb/race1.h"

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

}

static inline StagePathCurve *GetCurve(Stage *self) {
    return self->path->curves;
}

/* course position (segment number plus fraction) to metres */
extern "C" f32 Stage_GetCourseDistance(Stage *self, f32 coursePos) {
    f32 distance = 0.0f;
    s32 segment = coursePos;
    StagePathCurve *curve = GetCurve(self);
    BezierPoints points;
    Bezier bezier;

    for (s32 i = 0; i < segment; i++) {
        distance += self->segmentLength[i];
    }
    StagePathCurve_GetSegment(curve, &points, segment, 0);
    Bezier_ctor(&bezier);
    Bezier_SetPoints(&bezier, &points);
    distance += Bezier_GetLengthTo(&bezier, coursePos - segment);
    dtor_8001EF50(&bezier, -1);
    return distance;
}
#pragma cplusplus reset
