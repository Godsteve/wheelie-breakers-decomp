/* Raises or lowers the handling level and passes the new level on to both wheels. */
void Racer_AddHandlingLevel(Racer *self, s32 amount) {
    Racer *walk;
    s32 i;

    i = 0;
    /* The pointer moves on by 4 bytes per round, so wheels[0] is first one wheel and then the other. */
    walk = self;
    self->handlingLevel += amount;
    do {
        BikeWheel_SetHandlingLevel(walk->wheels[0], self->handlingLevel);
        i += 1;
        walk = (Racer *)((s8 *)walk + 4);
    } while (i < 2);
}
