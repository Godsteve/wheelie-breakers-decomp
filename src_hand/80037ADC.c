/* Returns 1 when at least one harmful effect is running on this racer. */
s32 RacerDuel_HasBadEffect(RacerDuel *self) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < 20; i++) {
        switch (self->effects[i].type) {
        case 11: /* gauge rate down */
        case 14: /* brake input ignored */
        /* 21: the monster cannot attack. */
        case 21:
        case 27: /* monster values down */
        case 29:
        case 31: /* speed level down */
        case 33: /* handling level down */
        case 35: /* acceleration level down */
        /* 36: black fog. */
        case 36:
            result = 1;
            break;
        }
    }
    return result;
}
