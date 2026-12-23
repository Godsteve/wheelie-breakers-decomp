/* game/story/ai_aipriority__800AF670.c: AIPriority_IsCardForbidden. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800AF670 size 0xCC tested: tests the forbidden list conditions | live: returning 1: no score is asked and no card is played */
#include "wb/story.h"

AIForbiddenEntry *AICardData_FindForbidden(AICardData *self, s32 card);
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

/* Returns 1 when one of the conditions that forbid this card is true at the moment, else 0. Cards without an
 * entry are never forbidden. */
s32 AIPriority_IsCardForbidden(AIPriority *self, s32 card) {
    AITargets targets;
    AIForbiddenEntry *entry = AICardData_FindForbidden(self->data, card);
    s32 count;
    s32 i;
    AITestCondition *condition;

    if (entry != NULL) {
        count = entry->count;
        for (i = 0; i < count; i++) {
            /* The entry only holds condition numbers; one true condition is enough. */
            condition = AICardData_GetCondition(self->data, entry->conditions[i]);
            if (AIPriority_SelectTargets(self, &targets, condition) && sAIConditionTests[condition->test](self->owner, condition, &targets, card)) {
                return 1;
            }
        }
    }
    return 0;
}
