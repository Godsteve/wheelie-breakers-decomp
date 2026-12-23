/* game/story/ai_aipriority__800B1A64.c: AIPriority_TestStatus. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800B1A64 size 0xAD4 tested: test table entry; status effects | live: all AI conditions pointed at it: it asks RacerDuel_HasEffect.., HasSpeedUp, HasGaugeRateUp */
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
void *Racer_GetDuel(void *racer);
u32 Racer_GetFlags(void *racer);
s32 RacerDuel_HasEffect45(void *duel);
s32 RacerDuel_HasEffect36(void *duel);
s32 RacerDuel_HasEffect14(void *duel);
s32 RacerDuel_HasSpeedUp(void *duel);
s32 RacerDuel_HasSpeedDown(void *duel);
s32 RacerDuel_HasGoodEffect(void *duel);
s32 RacerDuel_HasBadEffect(void *duel);
s32 RacerDuel_HasCostModifier(void *duel);
s32 RacerDuel_HasGaugeRateUp(void *duel);
s32 RacerDuel_HasGaugeRateDown(void *duel);
s32 RacerDuel_HasEffect26(void *duel);
s32 RacerDuel_HasEffect27(void *duel);

/* effects on the racers. Where a good and a bad effect exist the comparator field chooses:
   0 neither, 1 the good one, 2 the bad one */
s32 AIPriority_TestStatus(AITestContext *context, const AITestCondition *condition, AITargets *targets, s32 card) {
    s32 hits = 0;
    s32 i;

    switch (condition->kind) {
    case 0:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if (RacerDuel_HasEffect45(Racer_GetDuel(targets->racers[i]))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (RacerDuel_HasEffect45(context->duel)) {
                for (i = 0; i < targets->count; i++) {
                    if (RacerDuel_HasEffect45(Racer_GetDuel(targets->racers[i]))) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 1:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if (RacerDuel_HasEffect36(Racer_GetDuel(targets->racers[i]))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (RacerDuel_HasEffect36(context->duel)) {
                for (i = 0; i < targets->count; i++) {
                    if (RacerDuel_HasEffect36(Racer_GetDuel(targets->racers[i]))) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 2:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if (Racer_GetFlags(targets->racers[i]) & 0x10000) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (Racer_GetFlags(context->racer) & 0x10000) {
                for (i = 0; i < targets->count; i++) {
                    if (Racer_GetFlags(targets->racers[i]) & 0x10000) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 3:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if (RacerDuel_HasEffect14(Racer_GetDuel(targets->racers[i]))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (RacerDuel_HasEffect14(context->duel)) {
                for (i = 0; i < targets->count; i++) {
                    if (RacerDuel_HasEffect14(Racer_GetDuel(targets->racers[i]))) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 4:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if ((condition->comparator == 0 && !RacerDuel_HasSpeedUp(Racer_GetDuel(targets->racers[i])) && !RacerDuel_HasSpeedDown(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 1 && RacerDuel_HasSpeedUp(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 2 && RacerDuel_HasSpeedDown(Racer_GetDuel(targets->racers[i])))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if ((condition->comparator == 0 && !RacerDuel_HasSpeedUp(context->duel) && !RacerDuel_HasSpeedDown(context->duel)) || (condition->comparator == 1 && RacerDuel_HasSpeedUp(context->duel)) || (condition->comparator == 2 && RacerDuel_HasSpeedDown(context->duel))) {
                for (i = 0; i < targets->count; i++) {
                    if ((condition->comparator == 0 && !RacerDuel_HasSpeedUp(Racer_GetDuel(targets->racers[i])) && !RacerDuel_HasSpeedDown(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 1 && RacerDuel_HasSpeedUp(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 2 && RacerDuel_HasSpeedDown(Racer_GetDuel(targets->racers[i])))) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 5:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if ((condition->comparator == 0 && !RacerDuel_HasGoodEffect(Racer_GetDuel(targets->racers[i])) && !RacerDuel_HasBadEffect(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 1 && RacerDuel_HasGoodEffect(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 2 && RacerDuel_HasBadEffect(Racer_GetDuel(targets->racers[i])))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if ((condition->comparator == 0 && !RacerDuel_HasGoodEffect(context->duel) && !RacerDuel_HasBadEffect(context->duel)) || (condition->comparator == 1 && RacerDuel_HasGoodEffect(context->duel)) || (condition->comparator == 2 && RacerDuel_HasBadEffect(context->duel))) {
                for (i = 0; i < targets->count; i++) {
                    if ((condition->comparator == 0 && !RacerDuel_HasGoodEffect(Racer_GetDuel(targets->racers[i])) && !RacerDuel_HasBadEffect(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 1 && RacerDuel_HasGoodEffect(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 2 && RacerDuel_HasBadEffect(Racer_GetDuel(targets->racers[i])))) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 6:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if (RacerDuel_HasCostModifier(Racer_GetDuel(targets->racers[i]))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (RacerDuel_HasCostModifier(context->duel)) {
                for (i = 0; i < targets->count; i++) {
                    if (RacerDuel_HasCostModifier(Racer_GetDuel(targets->racers[i]))) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 7:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if ((condition->comparator == 0 && !RacerDuel_HasGaugeRateUp(Racer_GetDuel(targets->racers[i])) && !RacerDuel_HasGaugeRateDown(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 1 && RacerDuel_HasGaugeRateUp(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 2 && RacerDuel_HasGaugeRateDown(Racer_GetDuel(targets->racers[i])))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if ((condition->comparator == 0 && !RacerDuel_HasGaugeRateUp(context->duel) && !RacerDuel_HasGaugeRateDown(context->duel)) || (condition->comparator == 1 && RacerDuel_HasGaugeRateUp(context->duel)) || (condition->comparator == 2 && RacerDuel_HasGaugeRateDown(context->duel))) {
                for (i = 0; i < targets->count; i++) {
                    if ((condition->comparator == 0 && !RacerDuel_HasGaugeRateUp(Racer_GetDuel(targets->racers[i])) && !RacerDuel_HasGaugeRateDown(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 1 && RacerDuel_HasGaugeRateUp(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 2 && RacerDuel_HasGaugeRateDown(Racer_GetDuel(targets->racers[i])))) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 8:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if ((condition->comparator == 0 && !RacerDuel_HasEffect26(Racer_GetDuel(targets->racers[i])) && !RacerDuel_HasEffect27(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 1 && RacerDuel_HasEffect26(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 2 && RacerDuel_HasEffect27(Racer_GetDuel(targets->racers[i])))) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if ((condition->comparator == 0 && !RacerDuel_HasEffect26(context->duel) && !RacerDuel_HasEffect27(context->duel)) || (condition->comparator == 1 && RacerDuel_HasEffect26(context->duel)) || (condition->comparator == 2 && RacerDuel_HasEffect27(context->duel))) {
                for (i = 0; i < targets->count; i++) {
                    if ((condition->comparator == 0 && !RacerDuel_HasEffect26(Racer_GetDuel(targets->racers[i])) && !RacerDuel_HasEffect27(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 1 && RacerDuel_HasEffect26(Racer_GetDuel(targets->racers[i]))) || (condition->comparator == 2 && RacerDuel_HasEffect27(Racer_GetDuel(targets->racers[i])))) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    }
    return 0;
}
