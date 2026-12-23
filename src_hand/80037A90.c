/* Returns 1 when at least one helpful effect is running on this racer. */
s32 RacerDuel_HasGoodEffect(RacerDuel *self) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < 20; i++) {
        switch (self->effects[i].type) {
        case 10: /* gauge rate up */
        case 26: /* monster values up */
        case 28:
        case 30: /* speed level up */
        case 32: /* handling level up */
        case 34: /* acceleration level up */
            result = 1;
            break;
        }
    }
    return result;
}
