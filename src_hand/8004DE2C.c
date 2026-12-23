/* Returns the direction of the course at the place of this racer. */
RaceVec3 RaceRanking_GetCourseDirection(RaceRanking *self, s32 racerNo) {
    return self->direction[racerNo];
}
