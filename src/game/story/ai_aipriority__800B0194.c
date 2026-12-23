/* game/story/ai_aipriority__800B0194.c: AIPriority_TestHand. Belongs to game/story/ai_aipriority.c, kept apart because its declarations differ from its neighbours'. */
/* 800B0194 size 0x12BC tested: test table entry; hand cards | live: all AI conditions pointed at it: the comparator gets the real value of the racers (hand count 5) */
#include "wb/story.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
typedef struct AITestCondition {
    u16 unk0;
    u8 test;       /* 0x2 index in sAIConditionTests */
    u8 kind;       /* 0x3 */
    u16 comparator; /* 0x4 index in sAIComparators */
    u16 value;     /* 0x6 */
    u16 unk8;
} AITestCondition;

typedef struct AIRacerDuel {
    u8 unk0[0x86];
    s16 handCount; /* 0x86 */
} AIRacerDuel;

typedef struct AITestContext {
    void *unk0[4];
    void *racer;      /* 0x10 the racer that decides */
    AIRacerDuel *duel;       /* 0x14 its RacerDuel */
    void *racers[8];  /* 0x18 */
    s32 racerCount;   /* 0x38 */
    s32 unk3C;
    s32 unk40;
    f32 unk44[4]; /* [3] is tested by kind 9 */
} AITestContext;

typedef struct AITargets {
    void *racers[8]; /* 0x00 */
    s32 count;       /* 0x20 */
    s32 needed;      /* 0x24 how many must pass; negative: only the racer itself may pass */
} AITargets;

extern s32 (*sAIComparators[])(s32 a, s32 b);

typedef struct CardRecord {
    u16 number; /* 0x0 */
    u16 kind;   /* 0x2 0 monster */
    u16 index;  /* 0x4 */
} CardRecord;

typedef struct MonsterRecord {
    u8 unk0[0x4];
    s16 kind; /* 0x4 */
    u8 unk6[0x8];
    s16 unkE; /* 0xE */
} MonsterRecord;

#pragma cplusplus on
extern "C" {
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *info, s32 card);
MonsterRecord *CardInfo_GetMonster(void *info, s32 index);
AIRacerDuel *Racer_GetDuel(void *racer);
s32 RacerDuel_HasFieldMonster(AIRacerDuel *duel);
s32 RacerDuel_GetHandCard(AIRacerDuel *duel, s32 index);
s32 RacerDuel_GetHandCardType(AIRacerDuel *duel, s32 index);

/* hand cards: number of cards, of monsters, magic and trap cards, of a certain card, of monsters
   of a kind (record 0x4) or of a monster type (record 0xE); kinds 7 and 8 only count while no monster is on the field.
   Kind 8 leaves that check out for the other racers. Kind 9 compares the frames since the last card. */
s32 AIPriority_TestHand(AITestContext *context, const AITestCondition *condition, AITargets *targets, s32 card) {
    s32 hits = 0;
    s32 i;

    switch (condition->kind) {
    case 0:
        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                if (sAIComparators[condition->comparator](Racer_GetDuel(targets->racers[i])->handCount, condition->value)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            if (sAIComparators[condition->comparator](context->duel->handCount, condition->value)) {
                for (i = 0; i < targets->count; i++) {
                    if (sAIComparators[condition->comparator](Racer_GetDuel(targets->racers[i])->handCount, condition->value)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    case 1: {
        AIRacerDuel *duel;
        s32 count;
        s32 found;
        s32 j;

        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                duel = Racer_GetDuel(targets->racers[i]);
                count = duel->handCount;
                found = 0;
                for (j = 0; j < count; j++) {
                    if (RacerDuel_GetHandCardType(duel, j) == 0) {
                        found++;
                    }
                }
                if (sAIComparators[condition->comparator](found, condition->value)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            duel = context->duel;
            count = duel->handCount;
            found = 0;
            for (j = 0; j < count; j++) {
                if (RacerDuel_GetHandCardType(duel, j) == 0) {
                    found++;
                }
            }
            if (sAIComparators[condition->comparator](found, condition->value)) {
                for (i = 0; i < targets->count; i++) {
                    duel = Racer_GetDuel(targets->racers[i]);
                    count = duel->handCount;
                    found = 0;
                    for (j = 0; j < count; j++) {
                        if (RacerDuel_GetHandCardType(duel, j) == 0) {
                            found++;
                        }
                    }
                    if (sAIComparators[condition->comparator](found, condition->value)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    }
    case 2: {
        AIRacerDuel *duel;
        s32 count;
        s32 found;
        s32 j;

        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                duel = Racer_GetDuel(targets->racers[i]);
                count = duel->handCount;
                found = 0;
                for (j = 0; j < count; j++) {
                    if (RacerDuel_GetHandCardType(duel, j) == 1) {
                        found++;
                    }
                }
                if (sAIComparators[condition->comparator](found, condition->value)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            duel = context->duel;
            count = duel->handCount;
            found = 0;
            for (j = 0; j < count; j++) {
                if (RacerDuel_GetHandCardType(duel, j) == 1) {
                    found++;
                }
            }
            if (sAIComparators[condition->comparator](found, condition->value)) {
                for (i = 0; i < targets->count; i++) {
                    duel = Racer_GetDuel(targets->racers[i]);
                    count = duel->handCount;
                    found = 0;
                    for (j = 0; j < count; j++) {
                        if (RacerDuel_GetHandCardType(duel, j) == 1) {
                            found++;
                        }
                    }
                    if (sAIComparators[condition->comparator](found, condition->value)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    }
    case 3: {
        AIRacerDuel *duel;
        s32 count;
        s32 found;
        s32 j;

        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                duel = Racer_GetDuel(targets->racers[i]);
                count = duel->handCount;
                found = 0;
                for (j = 0; j < count; j++) {
                    if (RacerDuel_GetHandCardType(duel, j) == 2) {
                        found++;
                    }
                }
                if (sAIComparators[condition->comparator](found, condition->value)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            duel = context->duel;
            count = duel->handCount;
            found = 0;
            for (j = 0; j < count; j++) {
                if (RacerDuel_GetHandCardType(duel, j) == 2) {
                    found++;
                }
            }
            if (sAIComparators[condition->comparator](found, condition->value)) {
                for (i = 0; i < targets->count; i++) {
                    duel = Racer_GetDuel(targets->racers[i]);
                    count = duel->handCount;
                    found = 0;
                    for (j = 0; j < count; j++) {
                        if (RacerDuel_GetHandCardType(duel, j) == 2) {
                            found++;
                        }
                    }
                    if (sAIComparators[condition->comparator](found, condition->value)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    }
    case 4: {
        AIRacerDuel *duel;
        s32 count;
        s32 found;
        s32 j;

        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                duel = Racer_GetDuel(targets->racers[i]);
                count = duel->handCount;
                found = 0;
                for (j = 0; j < count; j++) {
                    if (condition->comparator == RacerDuel_GetHandCard(duel, j)) {
                        found++;
                    }
                }
                if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            duel = context->duel;
            count = duel->handCount;
            found = 0;
            for (j = 0; j < count; j++) {
                if (condition->comparator == RacerDuel_GetHandCard(duel, j)) {
                    found++;
                }
            }
            if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                for (i = 0; i < targets->count; i++) {
                    duel = Racer_GetDuel(targets->racers[i]);
                    count = duel->handCount;
                    found = 0;
                    for (j = 0; j < count; j++) {
                        if (condition->comparator == RacerDuel_GetHandCard(duel, j)) {
                            found++;
                        }
                    }
                    if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    }
    case 5: {
        AIRacerDuel *duel;
        s32 count;
        s32 found;
        s32 j;
        void *info = gCardInfo;

        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                duel = Racer_GetDuel(targets->racers[i]);
                count = duel->handCount;
                found = 0;
                for (j = 0; j < count; j++) {
                    if (RacerDuel_GetHandCardType(duel, j) == 0) {
                        CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                        MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                        if (monster->kind == condition->comparator) {
                            found++;
                        }
                    }
                }
                if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            duel = context->duel;
            count = duel->handCount;
            found = 0;
            for (j = 0; j < count; j++) {
                if (RacerDuel_GetHandCardType(duel, j) == 0) {
                    CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                    MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                    if (monster->kind == condition->comparator) {
                        found++;
                    }
                }
            }
            if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                for (i = 0; i < targets->count; i++) {
                    duel = Racer_GetDuel(targets->racers[i]);
                    count = duel->handCount;
                    found = 0;
                    for (j = 0; j < count; j++) {
                        if (RacerDuel_GetHandCardType(duel, j) == 0) {
                            CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                            MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                            if (monster->kind == condition->comparator) {
                                found++;
                            }
                        }
                    }
                    if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    }
    case 6: {
        AIRacerDuel *duel;
        s32 count;
        s32 found;
        s32 j;
        void *info = gCardInfo;

        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                duel = Racer_GetDuel(targets->racers[i]);
                count = duel->handCount;
                found = 0;
                for (j = 0; j < count; j++) {
                    if (RacerDuel_GetHandCardType(duel, j) == 0) {
                        CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                        MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                        if (monster->unkE == condition->comparator) {
                            found++;
                        }
                    }
                }
                if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                    hits++;
                    if (targets->needed <= hits) {
                        return 1;
                    }
                }
            }
        } else {
            duel = context->duel;
            count = duel->handCount;
            found = 0;
            for (j = 0; j < count; j++) {
                if (RacerDuel_GetHandCardType(duel, j) == 0) {
                    CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                    MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                    if (monster->unkE == condition->comparator) {
                        found++;
                    }
                }
            }
            if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                for (i = 0; i < targets->count; i++) {
                    duel = Racer_GetDuel(targets->racers[i]);
                    count = duel->handCount;
                    found = 0;
                    for (j = 0; j < count; j++) {
                        if (RacerDuel_GetHandCardType(duel, j) == 0) {
                            CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                            MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                            if (monster->unkE == condition->comparator) {
                                found++;
                            }
                        }
                    }
                    if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        break;
    }
    case 7: {
        AIRacerDuel *duel;
        s32 count;
        s32 found;
        s32 j;

        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                duel = Racer_GetDuel(targets->racers[i]);
                if (!RacerDuel_HasFieldMonster(duel)) {
                    count = duel->handCount;
                    found = 0;
                    for (j = 0; j < count; j++) {
                        if (condition->comparator == RacerDuel_GetHandCard(duel, j)) {
                            found++;
                        }
                    }
                    if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                        hits++;
                        if (targets->needed <= hits) {
                            return 1;
                        }
                    }
                }
            }
        } else {
            duel = context->duel;
            if (!RacerDuel_HasFieldMonster(duel)) {
                count = duel->handCount;
                found = 0;
                for (j = 0; j < count; j++) {
                    if (condition->comparator == RacerDuel_GetHandCard(duel, j)) {
                        found++;
                    }
                }
                if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                    for (i = 0; i < targets->count; i++) {
                        duel = Racer_GetDuel(targets->racers[i]);
                        if (!RacerDuel_HasFieldMonster(duel)) {
                            count = duel->handCount;
                            found = 0;
                            for (j = 0; j < count; j++) {
                                if (condition->comparator == RacerDuel_GetHandCard(duel, j)) {
                                    found++;
                                }
                            }
                            if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                                return 0;
                            }
                        }
                    }
                    return 1;
                }
            }
        }
        break;
    }
    case 8: {
        AIRacerDuel *duel;
        s32 count;
        s32 found;
        s32 j;
        void *info = gCardInfo;

        if (targets->needed >= 0) {
            for (i = 0; i < targets->count; i++) {
                duel = Racer_GetDuel(targets->racers[i]);
                if (!RacerDuel_HasFieldMonster(duel)) {
                    count = duel->handCount;
                    found = 0;
                    for (j = 0; j < count; j++) {
                        if (RacerDuel_GetHandCardType(duel, j) == 0) {
                            CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                            MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                            if (monster->kind == condition->comparator) {
                                found++;
                            }
                        }
                    }
                    if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                        hits++;
                        if (targets->needed <= hits) {
                            return 1;
                        }
                    }
                }
            }
        } else {
            duel = context->duel;
            if (!RacerDuel_HasFieldMonster(duel)) {
                count = duel->handCount;
                found = 0;
                for (j = 0; j < count; j++) {
                    if (RacerDuel_GetHandCardType(duel, j) == 0) {
                        CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                        MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                        if (monster->kind == condition->comparator) {
                            found++;
                        }
                    }
                }
                if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                    for (i = 0; i < targets->count; i++) {
                        duel = Racer_GetDuel(targets->racers[i]);
                        count = duel->handCount;
                        found = 0;
                        for (j = 0; j < count; j++) {
                            if (RacerDuel_GetHandCardType(duel, j) == 0) {
                                CardRecord *record = CardInfo_GetCard(info, RacerDuel_GetHandCard(duel, j));
                                MonsterRecord *monster = CardInfo_GetMonster(info, record->index);

                                if (monster->kind == condition->comparator) {
                                    found++;
                                }
                            }
                        }
                        if ((condition->value != 0 && sAIComparators[1](found, condition->value)) || (condition->value == 0 && found == 0)) {
                            return 0;
                        }
                    }
                    return 1;
                }
            }
        }
        break;
    }
    case 9:
        if (sAIComparators[condition->comparator](context->unk44[3], condition->value)) {
            return 1;
        }
        break;
    }
    return 0;
}
}
#pragma cplusplus reset
