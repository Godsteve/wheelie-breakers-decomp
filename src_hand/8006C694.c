/* Returns the number of the curve segment that lies offset segments further on. The course is closed, so the
 * number starts again at 0 after the last segment. */
s32 StagePathCurve_AddSegment(StagePathCurve *self, s32 segment, s32 offset) {
    /* Each segment uses 3 points. */
    s32 segmentCount = *self->pointCount / 3;

    return (segmentCount + (offset + segment)) % segmentCount;
}
