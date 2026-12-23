/* game/story/ai_aipriority_part2.c  0x800AF73C-0x800AF808. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 AIPriority_CmpEq(s32 arg0, s32 arg1);
s32 AIPriority_CmpGe(AIPriority *self, s32 arg1);
s32 AIPriority_CmpGt(AIPriority *self, s32 arg1);
s32 AIPriority_CmpLe(AIPriority *self, s32 arg1);
s32 AIPriority_CmpLt(AIPriority *self, s32 arg1);

/* 800AF73C size 0x64 tested: score used for discards | live: full hand at a draw point: 6 scores, then one discard; off(0): 120 scores, no discard */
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

/* 800AF7A0 size 0x10 proven: a == b, comparator table 8026B6B0 */
s32 AIPriority_CmpEq(s32 arg0, s32 arg1) {
    return arg0 == arg1;
}

/* 800AF7B0 size 0x14 proven: a >= b */
s32 AIPriority_CmpGe(AIPriority *self, s32 arg1) {
    return arg1 <= (s32) self;
}

/* 800AF7C4 size 0x14 proven: a <= b */
s32 AIPriority_CmpLe(AIPriority *self, s32 arg1) {
    return (s32) self <= arg1;
}

/* 800AF7D8 size 0x18 proven: a > b */
s32 AIPriority_CmpGt(AIPriority *self, s32 arg1) {
    return arg1 < (s32) self;
}

/* 800AF7F0 size 0x18 proven: a < b */
s32 AIPriority_CmpLt(AIPriority *self, s32 arg1) {
    return (s32) self < arg1;
}
