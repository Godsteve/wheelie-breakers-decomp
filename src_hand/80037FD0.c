/* Returns 1 while effect 27 is running: attack of the monster lowered. */
s32 RacerDuel_HasEffect27(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 27 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}
