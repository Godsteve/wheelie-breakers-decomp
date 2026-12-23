/* Returns one end of the goal line: the left one when left is set, otherwise the right one. */
RaceVec3 Stage_GetGoalPost(Stage *self, s32 left) {
    if (left) {
        return self->goalPostLeft;
    }
    return self->goalPostRight;
}
