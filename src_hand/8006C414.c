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
