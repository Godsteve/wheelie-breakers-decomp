/* game/story/ai_aipriority__800AF554.c: AIPriority_GetCardScore. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800AF554 size 0x11C tested: sums priorities of entries whose conditions hold | live: very low score: no card is played, the riders ask again and again */
#include "wb/story.h"

#pragma push
#pragma dont_inline off /* the original build inlines small helpers */
#pragma always_inline on
#pragma inline_depth(8)
typedef struct AITestCondition {
    u8 group;      /* 0x0 which racers are looked at */
    u8 number;     /* 0x1 distance or count in the group; 8 or more: all */
    u8 test;       /* 0x2 index in sAIConditionTests */
    u8 kind;       /* 0x3 */
    u16 comparator; /* 0x4 */
    u16 value;     /* 0x6 */
    u16 unk8;
} AITestCondition;

typedef struct AITargets {
    void *racers[8]; /* 0x00 */
    s32 count;       /* 0x20 */
    s32 needed;      /* 0x24 how many must pass; negative: only the racer itself may pass */
} AITargets;

AITestCondition *AICardData_GetCondition(AICardData *data, s32 index);
s32 AIPriority_SelectTargets(AIPriority *self, AITargets *out, const AITestCondition *condition);
extern s32 (*const sAIConditionTests[])(void *context, const AITestCondition *condition, AITargets *targets, s32 card);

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

/* base score of the card plus the scores of all conditions that hold */
s32 AIPriority_GetCardScore(AIPriority *self, s32 card) {
    AITargets targets;
    AIPriorityEntry *entry = FindPriorityEntry(self, card);
    s32 score;
    s32 count;
    s32 i;
    AITestCondition *condition;

    if (entry != NULL) {
        score = entry->baseScore;
        count = entry->count;
        for (i = 0; i < count; i++) {
            condition = AICardData_GetCondition(self->data, entry->conditions[i]);
            if (AIPriority_SelectTargets(self, &targets, condition) && sAIConditionTests[condition->test](self->owner, condition, &targets, card)) {
                score += entry->scores[i];
            }
        }
        return score;
    }
    return 0;
}
#pragma pop
