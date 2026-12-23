f32 Stage_GetCourseLength(Stage *stage);
f32 Stage_GetCourseDistance(Stage *stage, f32 coursePos);
f32 Stage_GetGoalDistance(Stage *stage);

/* Returns how far a racer has driven in the race, measured in course units from the goal line. It is used to
 * compare racers and to find out who is close to the goal. */
f32 RaceRanking_GetTotalDistance(RaceRanking *self, s32 racerNo) {
    f32 distance;
    f32 courseLength;

    if (racerNo < 0 || racerNo >= 8) {
        return 0.0f;
    }
    distance = 0.0f;
    courseLength = Stage_GetCourseLength(self->stage);
    /* Full laps plus the way on this lap. */
    distance += courseLength * self->lap[racerNo];
    distance += Stage_GetCourseDistance(self->stage, self->coursePos[racerNo]);
    /* The course counts from its own start, not from the goal line, so the distance to the goal line is taken off. */
    if (self->stage->goalCoursePos <= self->coursePos[racerNo]) {
        distance -= Stage_GetGoalDistance(self->stage);
    } else {
        distance += courseLength - Stage_GetGoalDistance(self->stage);
    }
    return distance;
}
