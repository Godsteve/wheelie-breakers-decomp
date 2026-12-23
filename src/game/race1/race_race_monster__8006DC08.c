/* game/race1/race_race_monster__8006DC08.c: RaceMonster_ApplyCardEffects. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006DC08 size 0x2E0 likely: runs the two effect entries of the field card for a timing | live: ran only where expected */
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

}

/* effects of the monster on the field, if it waits for this trigger */
extern "C" s32 RaceMonster_ApplyCardEffects(RaceMonster *self, s32 trigger, s32 side, s32 racerNo) {
    s32 sourceRacer;
    s32 applied;
    s16 target;
    u8 affected[8];

    if (self->cardId >= 0 && self->card != NULL && ((MonsterCardRecord *)self->card)->trigger == trigger && ((MonsterCardRecord *)self->card)->triggerSide == side && RacerDuel_CheckCondition(self->duel, ((MonsterCardRecord *)self->card)->conditionKind, ((MonsterCardRecord *)self->card)->conditionValue, racerNo)) {
        sourceRacer = racerNo;
        if (((MonsterCardRecord *)self->card)->triggerSide == 0) {
            sourceRacer = (s16)((RacerNoView *)self->racer)->racerNo;
        }
        applied = 0;
        for (s32 k = 0; k < 8; k++) {
            affected[k] = 0;
        }
        for (s32 i = 0; i < 2; i++) {
            s32 done = RacerDuel_ExecuteEffect(self->duel, ((MonsterCardRecord *)self->card)->effectKind[i], ((MonsterCardRecord *)self->card)->effectValue[i], ((MonsterCardRecord *)self->card)->effectValue2[i], ((MonsterCardRecord *)self->card)->effectTarget[i], ((MonsterCardRecord *)self->card)->effectFrames, sourceRacer, racerNo);

            for (s32 j = 0; j < 8; j++) {
                affected[j] = (affected[j] | RacerDuel_IsAffected(self->duel, j)) != 0;
            }
            if (((MonsterCardRecord *)self->card)->effectKind[i] == 0x18 || ((MonsterCardRecord *)self->card)->effectKind[i] == 0x19 || ((MonsterCardRecord *)self->card)->effectKind[i] == 0x2C) {
                ((DuelTimerView *)self->duel)->unk234 = 90;
            }
            if (done && ((MonsterCardRecord *)self->card)->effectKind[i] >= 0 && ((MonsterCardRecord *)self->card)->effectTarget[i] != 0) {
                applied = 1;
                target = ((MonsterCardRecord *)self->card)->effectTarget[i];
            }
        }
        if (applied) {
            s16 logNo;
            s32 ownNo;

            ownNo = ((RacerNoView *)self->racer)->racerNo;
            logNo = ownNo;
            if (target == 1) {
                if (affected[racerNo]) {
                    void *racer = RaceManager_GetRacer(self->race, racerNo);

                    Racer_AddDuelLog(racer, self->cardId, logNo, -1);
                    RacerDuel_ShowActivation(Racer_GetDuel(racer), 2);
                }
            } else if (target == 2) {
                s32 count;
                u8 *hit;
                s32 i;
                void *other;

                count = ((RaceCountView *)self->race)->racerCount;
                for (i = 0, hit = affected; i < count; hit++, i++) {
                    if (i != ownNo && *hit) {
                        other = RaceManager_GetRacer(self->race, i);
                        Racer_AddDuelLog(other, self->cardId, logNo, -1);
                        RacerDuel_ShowActivation(Racer_GetDuel(other), 2);
                    }
                }
            } else if (target == 3) {
                s32 i;
                s32 count;
                u8 *hit;
                void *other;

                count = ((RaceCountView *)self->race)->racerCount;
                for (i = 0, hit = affected; i < count; hit++, i++) {
                    if (*hit) {
                        other = RaceManager_GetRacer(self->race, i);
                        Racer_AddDuelLog(other, self->cardId, logNo, -1);
                        RacerDuel_ShowActivation(Racer_GetDuel(other), 2);
                    }
                }
            }
        }
    }
    return 0;
}
#pragma cplusplus reset
