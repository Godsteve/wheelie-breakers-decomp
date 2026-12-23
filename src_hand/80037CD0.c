/* Returns 1 while an effect lowers the speed level. */
s32 RacerDuel_HasSpeedDown(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 31 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}
