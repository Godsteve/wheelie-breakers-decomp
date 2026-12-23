/* game/race1/race_stage_path.c  0x8006C3C0-0x8006C6C8. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 StagePathCurve_AddSegment(StagePathCurve *self, s32 segment, s32 offset);
void StagePathCurve_ctor(StagePathCurve *self);
s32 StagePathCurve_dtor(StagePathCurve *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8006C3C0 size 0x14 proven: element constructor, clears three words */
void StagePathCurve_ctor(StagePathCurve *self) {
    self->pointCount = NULL;
    self->points = NULL;
    self->reversed = 0;
}

/* 8006C3D4 size 0x40 proven: element destructor */
s32 StagePathCurve_dtor(StagePathCurve *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}

/* 8006C414 size 0x280 proven: four control points of segment i, wraps and can be reversed */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

typedef struct BezierPoints {
    RaceVec3 point[4];
} BezierPoints; /* size 0x30 */

/* the numbers wrap around at both ends */
static inline void GetPoint(StagePathCurve *self, RaceVec3 *point, s32 index) {
    f32 x, y, z;
    const RaceVec3 *src;

    while (index < 0) {
        index += *self->pointCount;
    }
    index %= *self->pointCount;
    src = &self->points[index];
    z = src->z;
    y = src->y;
    x = src->x;
    point->x = x;
    point->y = y;
    point->z = z;
}

/* the four points of a segment; the numbers wrap around, a reversed curve is read from its end */
void StagePathCurve_GetSegment(StagePathCurve *self, BezierPoints *points, s32 segment, s32 backwards) {
    s32 first;
    s32 step;
    s32 i;

    while (segment < 0) {
        segment += *self->pointCount / 3;
    }
    segment %= *self->pointCount / 3;
    if (self->reversed == 0) {
        step = 1;
        first = segment * 3;
    } else {
        step = -1;
        first = -segment * 3;
    }
    if (backwards == 0) {
        for (i = 0; i < 4; i++) {
            RaceVec3 point;

            GetPoint(self, &point, first + i * step);
            points->point[i].x = point.x;
            points->point[i].y = point.y;
            points->point[i].z = point.z;
        }
    } else {
        for (i = 0; i < 4; i++) {
            RaceVec3 point;

            GetPoint(self, &point, first + i * step);
            points->point[3 - i].x = point.x;
            points->point[3 - i].y = point.y;
            points->point[3 - i].z = point.z;
        }
    }
}
#pragma pop

/* 8006C694 size 0x34 proven: (i + n) modulo segment count */
/* Returns the number of the curve segment that lies offset segments further on. The course is closed, so the
 * number starts again at 0 after the last segment. */
s32 StagePathCurve_AddSegment(StagePathCurve *self, s32 segment, s32 offset) {
    /* Each segment uses 3 points. */
    s32 segmentCount = *self->pointCount / 3;

    return (segmentCount + (offset + segment)) % segmentCount;
}
