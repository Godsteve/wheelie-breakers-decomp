#pragma push
#pragma dont_inline off /* the original build inlines small helpers */
#pragma always_inline on
#pragma inline_depth(8)
static inline AIPriorityEntry *FindPriorityEntry(AIPriority *self, s32 card) {
    s32 i;
    s32 count = self->entryCount;

    if (card >= 0) {
        for (i = 0; i < count; i++) {
            if (card == self->entries[i].card) {
                return &self->entries[i];
            }
        }
    }
    return NULL;
}

/* Returns the score for throwing this card away, or 0 when the card is not in the table. */
s32 AIPriority_GetDiscardScore(AIPriority *self, s32 card) {
    AIPriorityEntry *entry = FindPriorityEntry(self, card);

    if (entry != NULL) {
        return entry->discardScore;
    }
    return 0;
}
#pragma pop
