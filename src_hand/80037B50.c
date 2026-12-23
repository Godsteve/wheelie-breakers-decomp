/* Returns 1 while effect 14 is running: the brakes do not work. */
s32 RacerDuel_HasEffect14(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 14 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}
