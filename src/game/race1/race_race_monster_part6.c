/* game/race1/race_race_monster_part6.c  0x8006E7F4-0x8006EA70. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 CardInfo_GetMonster(void *arg0, s32 arg1);
void RaceMonster_AddAttack(RaceMonster *self, s32 arg1);
void RaceMonster_AddDefense(RaceMonster *self, s32 arg1);
s16 RaceMonster_GetAttackBonus(RaceMonster *self);
s16 RaceMonster_GetCardAttackCost(RaceMonster *self);
s16 RaceMonster_GetCardLevel(RaceMonster *self);
s16 RaceMonster_GetCardSummonCost(RaceMonster *self);
s16 RaceMonster_GetCardType(RaceMonster *self);
s16 RaceMonster_GetDefenseBonus(RaceMonster *self);
f32 RaceMonster_GetLifeRatio(RaceMonster *self);
s16 RaceMonster_GetMonsterType(RaceMonster *self);
s32 RaceMonster_GetPreviousCard(RaceMonster *self);
s32 RaceMonster_IsDestroyPending(RaceMonster *self);
s32 RaceMonster_IsDestroying(RaceMonster *self);
s32 RaceMonster_IsIdle(RaceMonster *self);
s32 RaceMonster_IsSummoned(RaceMonster *self);
s32 RaceMonster_IsSynchro(RaceMonster *self);
extern void *gCardInfo;

/* 8006E7F4 size 0x3C tested: state 3 or later | live: returns 0: monster HUD gone */
s32 RaceMonster_IsSummoned(RaceMonster *self) {
    if ((s32) self->state < 3) {
        return 0;
    }
    if (((void *) self->prevAction != NULL) && ((s32) self->prevState < 3)) {
        return 0;
    }
    return 1;
}

/* 8006E830 size 0x34 tested: state 3 and no summon in progress | live: returns 0: "Attack ON" and the attack are gone */
s32 RaceMonster_IsIdle(RaceMonster *self) {
    if (((s32) self->state == 3) && (((void *) self->prevAction == NULL) || ((s32) self->prevState != 2))) {
        return 1;
    }
    return 0;
}

/* 8006E864 size 0xC tested: returns flag 0x10 (card type 4 on type 3) | live: flag 0x10 only after a synchro monster was summoned over a tuner */
s32 RaceMonster_IsSynchro(RaceMonster *self) {
    return ((u32) self->flags >> 4U) & 1;
}

/* 8006E870 size 0x14 likely: state 6 | live: ran only where expected */
s32 RaceMonster_IsDestroying(RaceMonster *self) {
    return (self->state - 6) == 0;
}

/* 8006E884 size 0x14 likely: state 5 | live: ran only where expected */
s32 RaceMonster_IsDestroyPending(RaceMonster *self) {
    return (self->state - 5) == 0;
}

/* 8006E898 size 0x58 tested: card s16 +0x12, subtracted from speed counters on summon | live: counter 12 to 2 for a card of cost 10; written cost 5 is taken */
s16 RaceMonster_GetCardSummonCost(RaceMonster *self) {
    void *temp_r3;

    if ((s32) self->state == 1) {
        return M2C_FIELD(CardInfo_GetMonster(gCardInfo, self->cardId), s16 *, 0x12);
    }
    temp_r3 = self->card;
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, s16 *, 0x12);
    }
    return -1;
}

/* 8006E8F0 size 0x1C tested: card s16 +0x14, compared with speed counters before an attack | live: the cost taken at an attack is this value */
s16 RaceMonster_GetCardAttackCost(RaceMonster *self) {
    void *temp_r3;

    temp_r3 = self->card;
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, s16 *, 0x14);
    }
    return 0;
}

/* 8006E90C size 0x28 tested: current attack minus card s16 +8 | live: value chooses the colour of the ATK number */
s16 RaceMonster_GetAttackBonus(RaceMonster *self) {
    s16 var_r0;
    void *temp_r4;

    temp_r4 = self->card;
    var_r0 = 0;
    if (temp_r4 != NULL) {
        var_r0 = self->attack - M2C_FIELD(temp_r4, s16 *, 8);
    }
    return var_r0;
}

/* 8006E934 size 0x28 tested: current defence minus card s16 +0xA | live: value chooses the colour of the DEF number */
s16 RaceMonster_GetDefenseBonus(RaceMonster *self) {
    s16 var_r0;
    void *temp_r4;

    temp_r4 = self->card;
    var_r0 = 0;
    if (temp_r4 != NULL) {
        var_r0 = self->defense - M2C_FIELD(temp_r4, s16 *, 0xA);
    }
    return var_r0;
}

/* 8006E95C size 0x48 tested: +0x19C / +0x19E | live: life 1000 of 5000: gauge 20 percent */
f32 RaceMonster_GetLifeRatio(RaceMonster *self) {
    return (f32) self->life / (f32) self->maxLife;
}

/* 8006E9A4 size 0x1C tested: live test: New live check over all monster cards: +0xE matches the type line exactly (0 Dragon, 1 Warrior, 2 Winged Beast, 3 Rock, 4 Fiend, 5 Zombie, 6 Machine, 7 Plant, 8 Reptile, 9 Beast, 10 Fairy). */
s16 RaceMonster_GetMonsterType(RaceMonster *self) {
    void *temp_r3;

    temp_r3 = self->card;
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, s16 *, 0xE);
    }
    return -1;
}

/* 8006E9C0 size 0x1C likely: card s16 +4 | live: not reached */
s16 RaceMonster_GetCardType(RaceMonster *self) {
    void *temp_r3;

    temp_r3 = self->card;
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, s16 *, 4);
    }
    return -1;
}

/* 8006E9DC size 0x1C guess: card s16 +0xC, compared with level style conditions | live: ran only where expected */
s16 RaceMonster_GetCardLevel(RaceMonster *self) {
    void *temp_r3;

    temp_r3 = self->card;
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, s16 *, 0xC);
    }
    return -1;
}

/* 8006E9F8 size 0x8 tested: returns +0x190 | live: gives the card of the monster before (3) */
s32 RaceMonster_GetPreviousCard(RaceMonster *self) {
    return self->prevCardId;
}

/* 8006EA00 size 0x38 tested: +0x1A0, clamped copy 0..9999 | live: off: +500 of Dragon Treasure missing */
void RaceMonster_AddAttack(RaceMonster *self, s32 arg1) {
    s32 temp_r0;

    temp_r0 = self->attack + arg1;
    self->attack = temp_r0;
    self->attackShown = temp_r0;
    if (temp_r0 > 0x270F) {
        self->attackShown = 0x270F;
        return;
    }
    if (temp_r0 < 0) {
        self->attackShown = 0;
    }
}

/* 8006EA38 size 0x38 tested: +0x1A8, clamped copy 0..9999 | live: defence bonus of the card appears through it */
void RaceMonster_AddDefense(RaceMonster *self, s32 arg1) {
    s32 temp_r0;

    temp_r0 = self->defense + arg1;
    self->defense = temp_r0;
    self->defenseShown = temp_r0;
    if (temp_r0 > 0x270F) {
        self->defenseShown = 0x270F;
        return;
    }
    if (temp_r0 < 0) {
        self->defenseShown = 0;
    }
}
