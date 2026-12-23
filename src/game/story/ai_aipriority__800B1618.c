/* game/story/ai_aipriority__800B1618.c: AIPriority_TestSetCards. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800B1618 size 0x1C8 tested: test table entry; set cards | live: all AI conditions pointed at it: the comparator gets the real value of the racers (set card count) */
#include "wb/story.h"

typedef struct AITestCondition {
    u16 unk0;
    u8 test;       /* 0x2 index in sAIConditionTests */
    u8 kind;       /* 0x3 */
    u16 comparator; /* 0x4 index in sAIComparators */
    u16 value;     /* 0x6 */
    u16 unk8;
} AITestCondition;

typedef struct AITestContext {
    void *unk0[4];
    void *racer;      /* 0x10 the racer that decides */
    void *duel;       /* 0x14 its RacerDuel */
    void *racers[8];  /* 0x18 */
    s32 racerCount;   /* 0x38 */
    s32 unk3C;
    s32 unk40;
    f32 unk44[4];
} AITestContext;

typedef struct AITargets {
    void *racers[8]; /* 0x00 */
    s32 count;       /* 0x20 */
    s32 needed;      /* 0x24 how many must pass; negative: only the racer itself may pass */
} AITargets;

extern s32 (*sAIComparators[])(s32 a, s32 b);
typedef struct AIRacerDuel {
    u8 unk0[0xCA];
    s16 setCardCount; /* 0xCA */
} AIRacerDuel;

AIRacerDuel *Racer_GetDuel(void *racer);
s32 RacerDuel_GetSetCard(AIRacerDuel *duel, s32 index);

/* Condition test on set cards. Kind 0 compares how many set cards the chosen riders have; kind 1 compares how
 * many copies of the card in question the racer has set. Returns 1 when the condition holds. */
s32 AIPriority_TestSetCards(AITestContext *context, const AITestCondition *condition, AITargets *targets, s32 card) {
    s32 hits = 0;
    s32 i;

    switch (condition->kind) {
    case 0:
        /* At least 'needed' of the chosen riders must pass the test. */
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if (sAIComparators[condition->comparator](Racer_GetDuel(targets->racers[i])->setCardCount, condition->value)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        /* A negative number means: the racer passes and none of the chosen riders does. */
        } else {
            if (sAIComparators[condition->comparator](((AIRacerDuel *)context->duel)->setCardCount, condition->value)) {
                for (i = 0; i < targets->count; i++) {
                    if (sAIComparators[condition->comparator](Racer_GetDuel(targets->racers[i])->setCardCount, condition->value)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 1: {
        s32 count = ((AIRacerDuel *)context->duel)->setCardCount;

        for (i = 0; i < count; i++) {
            /* Count the copies. */
            if (card == RacerDuel_GetSetCard(context->duel, i)) {
                hits++;
            }
        }
        if (sAIComparators[condition->comparator](hits, condition->value)) {
            return 1;
        }
        break;
    }
    }
    return 0;
}
