/* Looks for a card in the three tables of forbidden cards. Returns its first entry, or NULL when it is in none
 * of them or nothing is loaded. */
AIForbiddenEntry *AICardData_FindForbidden(AICardData *self, s32 card) {
    s32 table;
    s32 i;

    if (self->arqData != NULL && card >= 0) {
        for (table = 0; table < 3; table++) {
            /* The number of entries is the halfword at +2 of the file. */
            for (i = 0; i < M2C_FIELD(self->angData[table], u16 *, 2); i++) {
                if (card == self->forbidden[table][i].card) {
                    return &self->forbidden[table][i];
                }
            }
        }
    }
    return NULL;
}
