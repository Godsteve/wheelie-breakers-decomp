/* game/story/ai_aipriority__800AFA5C.c: AIPriority_TestFieldMonster. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800AFA5C size 0x738 tested: test table entry; own or enemy monster values | live: all AI conditions pointed at it: the comparator gets the real value of the racers (monster attack 600 / 1900) */
#include "wb/story.h"

#pragma cplusplus on
extern "C" {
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
typedef struct AIRaceMonster {
    u8 unk0[0x19C];
    s16 unk19C; /* 0x19C */
    u8 unk19E[0x6];
    s32 unk1A4; /* 0x1A4 */
} AIRaceMonster;

typedef struct AIRacer {
    u8 unk0[0x14];
    AIRaceMonster *monster; /* 0x14 */
} AIRacer;

typedef struct AIRacerDuel {
    u8 unk0[0x244];
    s16 fieldMonster; /* 0x244 */
} AIRacerDuel;

void *Racer_GetDuel(void *racer);
s16 Racer_GetFieldMonster(void *racer);
s32 RacerDuel_HasFieldMonster(void *duel);
s32 RacerDuel_CanAttack(void *duel);
s16 RaceMonster_GetMonsterType(AIRaceMonster *monster);

/* monsters on the field: 0 present, 1 a certain one, 2 monster type, 3 defense (+19C), 4 attack (+1A4), 5 may attack */
s32 AIPriority_TestFieldMonster(AITestContext *context, const AITestCondition *condition, AITargets *targets, s32 card) {
    s32 hits = 0;
    s32 i;

    switch (condition->kind) {
    case 0:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if ((condition->comparator == 0) == (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[i])) == 0)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if ((condition->comparator == 0) == (RacerDuel_HasFieldMonster(context->duel) == 0)) {
                for (i = 0; i < targets->count; i++) {
                    if ((condition->comparator == 0) == (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[i])) == 0)) {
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
                if ((condition->value == 0) == (Racer_GetFieldMonster(targets->racers[i]) != condition->comparator)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if ((condition->value == 0) == (condition->comparator != ((AIRacerDuel *)context->duel)->fieldMonster)) {
                for (i = 0; i < targets->count; i++) {
                    if ((condition->value == 0) == (Racer_GetFieldMonster(targets->racers[i]) != condition->comparator)) {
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
                if (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[i])) && (condition->value == 0) == (RaceMonster_GetMonsterType(((AIRacer *)targets->racers[i])->monster) != condition->comparator)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (RacerDuel_HasFieldMonster(context->duel) && (condition->value == 0) == (RaceMonster_GetMonsterType(((AIRacer *)context->racer)->monster) != condition->comparator)) {
                for (i = 0; i < targets->count; i++) {
                    if (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[i])) && (condition->value == 0) == (RaceMonster_GetMonsterType(((AIRacer *)targets->racers[i])->monster) != condition->comparator)) {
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
                if (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[i])) && sAIComparators[condition->comparator](((AIRacer *)targets->racers[i])->monster->unk19C, condition->value)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (RacerDuel_HasFieldMonster(context->duel) && sAIComparators[condition->comparator](((AIRacer *)context->racer)->monster->unk19C, condition->value)) {
                for (i = 0; i < targets->count; i++) {
                    if (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[i])) && sAIComparators[condition->comparator](((AIRacer *)targets->racers[i])->monster->unk19C, condition->value)) {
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
                if (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[i])) && sAIComparators[condition->comparator](((AIRacer *)targets->racers[i])->monster->unk1A4, condition->value)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (RacerDuel_HasFieldMonster(context->duel) && sAIComparators[condition->comparator](((AIRacer *)context->racer)->monster->unk1A4, condition->value)) {
                for (i = 0; i < targets->count; i++) {
                    if (RacerDuel_HasFieldMonster(Racer_GetDuel(targets->racers[i])) && sAIComparators[condition->comparator](((AIRacer *)targets->racers[i])->monster->unk1A4, condition->value)) {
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
                if ((condition->comparator == 0) == (RacerDuel_CanAttack(Racer_GetDuel(targets->racers[i])) == 0)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if ((condition->comparator == 0) == (RacerDuel_CanAttack(context->duel) == 0)) {
                for (i = 0; i < targets->count; i++) {
                    if ((condition->comparator == 0) == (RacerDuel_CanAttack(Racer_GetDuel(targets->racers[i])) == 0)) {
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
}
#pragma cplusplus reset
