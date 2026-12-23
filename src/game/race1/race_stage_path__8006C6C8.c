/* game/race1/race_stage_path__8006C6C8.c: StagePathCurve_FindNearest. Belongs to game/race1/race_stage_path.c, kept apart because its declarations differ from its neighbours'. */
/* 8006C6C8 size 0x348 likely: nearest segment and fraction, full or local search | live: ran only where expected */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

/* cubic Bezier piece of a course curve */
typedef struct Bezier {
    u8 unk0[0x30];
} Bezier; /* size 0x30 */
typedef struct BezierPoints {
    RaceVec3 point[4];
} BezierPoints; /* size 0x30 */

void StagePathCurve_GetSegment(StagePathCurve *self, BezierPoints *points, s32 segment, s32 backwards);
void *Bezier_ctor(Bezier *self);
void Bezier_SetPoints(Bezier *self, BezierPoints *points);
f32 Bezier_FindNearestPoint(Bezier *self, RaceVec3 pos, f32 *distance, RaceVec3 *nearest);
void dtor_8001EF50(Bezier *self, s32 mode);

static inline s32 GetSegmentCount(StagePathCurve *self) {
    return *self->pointCount / 3;
}

/* course position (segment number plus fraction) of the point next to pos; the search starts at the segment of
   coursePos, or goes over the whole curve if that is negative */
f32 StagePathCurve_FindNearest(StagePathCurve *self, const RaceVec3 *pos, f32 coursePos) {
    Bezier bezier;
    BezierPoints points;
    RaceVec3 nearest;
    f32 distance;
    f32 result;
    s32 i;
    s32 segmentCount;

    Bezier_ctor(&bezier);
    result = -1.0f;
    segmentCount = GetSegmentCount(self);
    if (coursePos < 0.0f) {
        f32 bestPos;
        f32 bestDistance = result;

        for (i = 0; i < segmentCount; i++) {
            f32 t;

            StagePathCurve_GetSegment(self, &points, i, 0);
            Bezier_SetPoints(&bezier, &points);
            t = Bezier_FindNearestPoint(&bezier, *pos, &distance, &nearest);
            if (t >= 0.0f && t <= 1.0f) {
                if (bestDistance > distance + __fabsf(nearest.y - pos->y) || 0.0f > bestDistance) {
                    bestDistance = distance + __fabsf(nearest.y - pos->y);
                    bestPos = t + i;
                }
            }
        }
        if (bestDistance >= 0.0f) {
            result = bestPos;
        }
    }
    if (result < 0.0f) {
        s32 segment = coursePos;
        s32 direction = 0;

        while (1) {
            f32 t;

            StagePathCurve_GetSegment(self, &points, segment, 0);
            Bezier_SetPoints(&bezier, &points);
            t = Bezier_FindNearestPoint(&bezier, *pos, &distance, NULL);
            if (t >= 0.0f && t <= 1.0f) {
                result = t + segment;
                break;
            }
            if (t < 0.0f) {
                if (direction == 2) {
                    result = segment;
                    break;
                }
                direction = 1;
                segment = (segment + GetSegmentCount(self) - 1) % GetSegmentCount(self);
            } else {
                if (direction == 1) {
                    result = 1.0f + segment;
                    break;
                }
                direction = 2;
                segment = (segment + GetSegmentCount(self) + 1) % GetSegmentCount(self);
            }
        }
    }
    dtor_8001EF50(&bezier, -1);
    return result;
}
