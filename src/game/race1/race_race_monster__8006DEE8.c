/* game/race1/race_race_monster__8006DEE8.c: RaceMonster_ApplyEffectsOfCard. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006DEE8 size 0x2D8 likely: same for a given card id | live: ran only where expected */
#include "wb/race1.h"

/* wb-flags: -ipa file */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
/* monster card record */
typedef struct MonsterCardRecord {
    u8 unk0[0x26];
    s16 trigger; /* 0x26 */
    s16 triggerSide; /* 0x28 0: the owner of the monster counts as the source */
    s16 effectKind[2]; /* 0x2A */
    s16 effectValue[2]; /* 0x2E */
    s16 effectValue2[2]; /* 0x32 */
    s16 effectTarget[2]; /* 0x36 1 the source, 2 the others, 3 all */
    s16 effectFrames; /* 0x3A */
    s16 conditionKind; /* 0x3C */
    s16 conditionValue; /* 0x3E */
} MonsterCardRecord; /* size not known, at least 0x40 */
typedef struct RacerNoView {
    u8 unk0[0x2C];
    s32 racerNo; /* 0x2C */
} RacerNoView;
typedef struct RaceCountView {
    u8 unk0[0xDC];
    s32 racerCount; /* 0xDC */
} RaceCountView;
typedef struct DuelTimerView {
    u8 unk0[0x234];
    s16 unk234; /* 0x234 frames */
} DuelTimerView;

s32 RacerDuel_CheckCondition(void *duel, s32 kind, s32 value, s32 racerNo);
s32 RacerDuel_ExecuteEffect(void *duel, s32 kind, s16 value, s32 value2, s32 target, s32 frames, s16 sourceRacer, s32 racerNo);
s32 RacerDuel_IsAffected(void *duel, s32 racerNo);
void RacerDuel_ShowActivation(void *duel, s32 kind);
void *RaceManager_GetRacer(void *race, s32 racerNo);
void *Racer_GetDuel(void *racer);
void Racer_AddDuelLog(void *racer, s32 cardId, s16 logNo, s32 a);
void *CardInfo_GetMonster(void *cardInfo, s32 cardId);
extern void *gCardInfo;

}

/* effects of a card that is not on the field, if it waits for this trigger */
extern "C" s32 RaceMonster_ApplyEffectsOfCard(RaceMonster *self, s32 cardId, s32 trigger, s32 side, s32 racerNo) {
    MonsterCardRecord *card = (MonsterCardRecord *)CardInfo_GetMonster(gCardInfo, cardId);
    s32 sourceRacer;
    s32 applied;
    s16 target;
    s32 count;
    u8 *hit;
    u8 affected[8];

    if (cardId >= 0 && card != NULL && card->trigger == trigger && card->triggerSide == side && RacerDuel_CheckCondition(self->duel, card->conditionKind, card->conditionValue, racerNo)) {
        sourceRacer = racerNo;
        if (card->triggerSide == 0) {
            sourceRacer = (s16)((RacerNoView *)self->racer)->racerNo;
        }
        applied = 0;
        for (s32 k = 0; k < 8; k++) {
            affected[k] = 0;
        }
        for (s32 i = 0; i < 2; i++) {
            s32 done = RacerDuel_ExecuteEffect(self->duel, card->effectKind[i], card->effectValue[i], card->effectValue2[i], card->effectTarget[i], card->effectFrames, sourceRacer, racerNo);

            for (s32 j = 0; j < 8; j++) {
                affected[j] = (affected[j] | RacerDuel_IsAffected(self->duel, j)) != 0;
            }
            if (card->effectKind[i] == 0x18 || card->effectKind[i] == 0x19 || card->effectKind[i] == 0x2C) {
                ((DuelTimerView *)self->duel)->unk234 = 90;
            }
            if (done && card->effectKind[i] >= 0 && card->effectTarget[i] != 0) {
                applied = 1;
                target = card->effectTarget[i];
            }
        }
        if (applied) {
            s32 ownNo;
            s16 logNo;

            ownNo = ((RacerNoView *)self->racer)->racerNo;
            logNo = ownNo;
            if (target == 1) {
                if (affected[racerNo]) {
                    void *first = RaceManager_GetRacer(self->race, racerNo);

                    Racer_AddDuelLog(first, cardId, logNo, -1);
                    RacerDuel_ShowActivation(Racer_GetDuel(first), 2);
                }
            } else if (target == 2) {
                s32 i;
                void *other;

                count = ((RaceCountView *)self->race)->racerCount;
                hit = affected;
                for (i = 0; i < count; hit++, i++) {
                    if (i != ownNo && *hit) {
                        other = RaceManager_GetRacer(self->race, i);
                        Racer_AddDuelLog(other, cardId, logNo, -1);
                        RacerDuel_ShowActivation(Racer_GetDuel(other), 2);
                    }
                }
            } else if (target == 3) {
                s32 i;
                void *other;

                count = ((RaceCountView *)self->race)->racerCount;
                hit = affected;
                for (i = 0; i < count; hit++, i++) {
                    if (*hit) {
                        other = RaceManager_GetRacer(self->race, i);
                        Racer_AddDuelLog(other, cardId, logNo, -1);
                        RacerDuel_ShowActivation(Racer_GetDuel(other), 2);
                    }
                }
            }
        }
    }
    return 0;
}
#pragma cplusplus reset
