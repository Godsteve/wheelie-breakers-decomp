/* Returns 1 while an effect makes the D-Gauge fill more slowly. */
s32 RacerDuel_HasGaugeRateDown(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 11 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}
