/* game/race1/race_race_monster_part8.c  0x8006FA28-0x8006FD58. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void AnmBlend_SetWeight(void *self, s32 slot, f32 weight);
void RaceMonster_UpdateAnimBlend(RaceMonster *self);

/* 8006FA28 size 0x1C0 likely: runs the summon effects of the card | live: ran only where expected */
/* monster card record */
typedef struct MonsterCardRecord {
    u8 unk0[0x1A];
    s16 effectValue[6]; /* 0x1A effects that start when the monster appears; the last one is a kind plus one */
} MonsterCardRecord; /* size not known, at least 0x26 */
typedef struct RacerNoView {
    u8 unk0[0x2C];
    s32 racerNo; /* 0x2C */
} RacerNoView;
typedef struct RaceMonsterEffectView {
    u8 unk0[0x198];
    s32 effectId; /* 0x198 */
} RaceMonsterEffectView;

void RacerDuel_CheckTraps(void *duel, s32 trigger, s32 value, s32 racerNo);
s32 RacerDuel_NewEffectId(void *duel);
s32 RaceMonster_ApplyCardEffects(RaceMonster *self, s32 trigger, s32 value, s32 racerNo);
void RaceManager_TriggerMonsterEffectsOfOthers(void *race, s32 trigger, s32 value, s32 racerNo);
void RaceManager_CheckTrapsOfOthers(void *race, s32 trigger, s32 value, s32 racerNo);
s32 RacerDuel_ExecuteEffect(void *duel, s32 kind, s16 value, s32 value2, s32 target, s32 frames, s16 sourceRacer, s32 racerNo);

/* traps and effects that react to a new monster */
void RaceMonster_OnSummoned(RaceMonster *self) {
    s16 racerNo = ((RacerNoView *)self->racer)->racerNo;
    MonsterCardRecord *card;

    RacerDuel_CheckTraps(self->duel, 1, 0, racerNo);
    ((RaceMonsterEffectView *)self)->effectId = RacerDuel_NewEffectId(self->duel);
    RaceMonster_ApplyCardEffects(self, 1, 0, racerNo);
    RaceManager_TriggerMonsterEffectsOfOthers(self->race, 1, 2, racerNo);
    RaceManager_CheckTrapsOfOthers(self->race, 1, 2, racerNo);
    if (((MonsterCardRecord *)self->card)->effectValue[0] > 0) {
        RacerDuel_ExecuteEffect(self->duel, 0x1E, ((MonsterCardRecord *)self->card)->effectValue[0], 0, 0, 0, racerNo, racerNo);
    }
    if (((MonsterCardRecord *)self->card)->effectValue[1] > 0) {
        RacerDuel_ExecuteEffect(self->duel, 0x20, ((MonsterCardRecord *)self->card)->effectValue[1], 0, 0, 0, racerNo, racerNo);
    }
    if (((MonsterCardRecord *)self->card)->effectValue[2] > 0) {
        RacerDuel_ExecuteEffect(self->duel, 0x22, ((MonsterCardRecord *)self->card)->effectValue[2], 0, 0, 0, racerNo, racerNo);
    }
    if (((MonsterCardRecord *)self->card)->effectValue[3] > 0) {
        RacerDuel_ExecuteEffect(self->duel, 0xA, ((MonsterCardRecord *)self->card)->effectValue[3], 0, 0, 0, racerNo, racerNo);
    }
    if (((MonsterCardRecord *)self->card)->effectValue[4] > 0) {
        RacerDuel_ExecuteEffect(self->duel, 0x30, ((MonsterCardRecord *)self->card)->effectValue[4], 0, 0, 0, racerNo, racerNo);
    }
    if (((MonsterCardRecord *)self->card)->effectValue[5] > 0) {
        RacerDuel_ExecuteEffect(self->duel, 0x31, ((MonsterCardRecord *)self->card)->effectValue[5] - 1, 0, 0, 0, racerNo, racerNo);
    }
}

/* 8006FBE8 size 0x170 likely: blend weights over five frames | live: ran only where expected */
/* cross-fades from the previous to the current motion within five frames */
void RaceMonster_UpdateAnimBlend(RaceMonster *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->blendFrames > 0) {
            f32 weight = 1.0f - (f32)(6 - self->blendFrames) / 5.0f;

            AnmBlend_SetWeight(self->bodyBlend[i], self->prevAnim, weight);
            if (self->cardBlend[i] != NULL) {
                AnmBlend_SetWeight(self->cardBlend[i], self->prevAnim, weight);
            }
            AnmBlend_SetWeight(self->bodyBlend[i], self->anim, 1.0f - weight);
        } else {
            if (self->prevAnim >= 0) {
                AnmBlend_SetWeight(self->bodyBlend[i], self->prevAnim, 0.0f);
                if (self->cardBlend[i] != NULL) {
                    AnmBlend_SetWeight(self->cardBlend[i], self->prevAnim, 0.0f);
                }
            }
            if (self->anim >= 0) {
                AnmBlend_SetWeight(self->bodyBlend[i], self->anim, 1.0f);
                if (self->cardBlend[i] != NULL) {
                    AnmBlend_SetWeight(self->cardBlend[i], self->anim, 1.0f);
                }
            }
        }
    }
}
