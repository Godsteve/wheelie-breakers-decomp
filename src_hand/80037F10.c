/* Returns 1 while effect 26 is running: attack of the monster raised. */
s32 RacerDuel_HasEffect26(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 26 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}
