/* Notes a running effect in the first free of 20 places. id ties together all effects of one card. When no
 * place is free, the effect is lost. */
void RacerDuel_AddEffect(RacerDuel *self, s32 id, s16 type, s16 value, s16 value2, s16 time) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 0) {
            break;
        }
    }
    if (i >= 0 && i < 20) {
        self->effects[i].type = type;
        self->effects[i].value = value;
        self->effects[i].value2 = value2;
        self->effects[i].time = time;
        self->effects[i].id = id;
    }
}
