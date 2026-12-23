/* Returns which kind of error stopped the save job (0 = no error), so that the right message can be shown.
 * Unknown NAND error codes give 6. */
s32 SaveDataManager_GetErrorKind(SaveDataManager *self) {
    s32 kind;

    /* Job 8 = stopped by an error. */
    if (self->job != 8) {
        return 0;
    }
    kind = 6;
    switch (self->nandError) {
    case -4:
        kind = 4;
        break;
    case -15:
    case -5:
        kind = 1;
        break;
    case -9:
        kind = 2;
        break;
    case -11:
        kind = 3;
        break;
    case -18:
        kind = 7;
        break;
    case -19:
        kind = 8;
        break;
    case -64:
        kind = 5;
        break;
    }
    return kind;
}
