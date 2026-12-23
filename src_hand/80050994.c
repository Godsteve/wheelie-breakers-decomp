/* Makes all draw points and action points ready again and clears the flags of the course. */
void Stage_Reset(Stage *self) {
    s32 i;

    for (i = 0; i < self->drawPointCount; i++) {
        self->drawPointFlags[i] = 0;
    }
    for (i = 0; i < self->actionPointCount; i++) {
        self->actionPointFlags[i] = 0;
    }
    self->flags = 0;
}
