/* Returns 1 when a draw point can be taken, 0 when it is gone for now or the number is wrong. */
s32 Stage_IsDrawPointActive(Stage *self, s32 pointNo) {
    if (pointNo < 0 || pointNo > self->drawPointCount) {
        return 0;
    }
    return !(self->drawPointFlags[pointNo] & 1);
}
