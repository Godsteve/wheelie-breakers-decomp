/* Brings back draw points and action points that were taken. Flag 1 = taken; it is cleared when the timer of
 * the point runs out. */
void Stage_UpdatePoints(Stage *self) {
    s32 i;

    for (i = 0; i < self->drawPointCount; i++) {
        if (self->drawPointFlags[i] & 1) {
            if (--self->drawPointTimer[i] < 0) {
                self->drawPointFlags[i] &= ~1;
            }
        }
    }
    for (i = 0; i < self->actionPointCount; i++) {
        if (self->actionPointFlags[i] & 1) {
            if (--self->actionPointTimer[i] < 0) {
                self->actionPointFlags[i] &= ~1;
            }
        }
    }
}
