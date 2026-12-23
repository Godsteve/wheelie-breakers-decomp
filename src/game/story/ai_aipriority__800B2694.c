/* game/story/ai_aipriority__800B2694.c: AIPriority_TestLap. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800B2694 size 0x204 tested: test table entry; lap | live: all AI conditions pointed at it: the comparator gets the real value of the racers (lap 0) */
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
s16 Racer_GetLap(void *racer);
s32 Racer_IsFinalLap(void *racer);

/* Condition test on the lap. Comparators 0 to 4 compare the lap of the chosen riders with a value; from 5 on
 * the question is whether they are on the final lap. Returns 1 when the condition holds. */
s32 AIPriority_TestLap(AITestContext *context, const AITestCondition *condition, AITargets *targets, s32 card) {
    s32 hits = 0;
    s32 i;

    switch (condition->kind) {
    case 0:
        /* The table has only five comparators. */
        if (condition->comparator < 5) {
            /* At least 'needed' of the chosen riders must pass the test. */
            if (targets->needed >= 0) {
                for (i = 0; i < targets->count; i++) {
                    if (sAIComparators[condition->comparator](Racer_GetLap(targets->racers[i]), condition->value)) {
                        hits++;
                        if (targets->needed <= hits) {
                            return 1;
                        }
                    }
                }
            /* A negative number means: the racer passes and none of the chosen riders does. */
            } else {
                if (sAIComparators[condition->comparator](Racer_GetLap(context->racer), condition->value)) {
                    for (i = 0; i < targets->count; i++) {
                        if (sAIComparators[condition->comparator](Racer_GetLap(targets->racers[i]), condition->value)) {
                            return 0;
                        }
                    }
                    return 1;
                }
            }
        } else {
            if (targets->needed >= 0) {
                for (i = 0; i < targets->count; i++) {
                    /* The same two ways of counting, with the final lap as the test. */
                    if (Racer_IsFinalLap(targets->racers[i])) {
                        hits++;
                        if (targets->needed <= hits) {
                            return 1;
                        }
                    }
                }
            } else {
                if (Racer_IsFinalLap(context->racer)) {
                    for (i = 0; i < targets->count; i++) {
                        if (Racer_IsFinalLap(targets->racers[i])) {
                            return 0;
                        }
                    }
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
