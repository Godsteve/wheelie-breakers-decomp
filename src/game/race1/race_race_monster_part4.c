/* game/race1/race_race_monster_part4.c  0x8006E1C0-0x8006E378. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 RaceMonster_ReduceLife(RaceMonster *self, s32 damage);
s32 fn_80038B28(void *duel);

/* 8006E1C0 size 0x11C tested: subtracts from current life, enters state 5 at zero | live: off: no life lost */
s32 fn_80038B28(void *duel);
typedef struct MonsterCard { u8 unk0[6]; s16 life; } MonsterCard;

/* Lets the monster take battle damage and returns damage minus its defence value. At 0 life its destruction is
 * requested. Returns 0 when there is no monster. */
s32 RaceMonster_ApplyDamage(RaceMonster *self, s32 damage) {
    s32 excess;
    s16 oldLife;
    s32 halfLife;

    if (self->cardId < 0) {
        return 0;
    }
    self->lastDamage = -damage;
    excess = damage - self->defense;
    oldLife = self->life;
    /* Tell the duel when this hit takes the life from above half to below half. */
    halfLife = ((MonsterCard *)self->card)->life / 2;
    if (halfLife < oldLife && halfLife > oldLife + self->lastDamage) {
        RacerDuel_CountMonsterDamage(self->duel);
    }
    if ((self->life += self->lastDamage) <= 0) {
        self->life = 0;
        /* Life has just run out: ask for the destruction (state 5). */
        if (oldLife > 0 && fn_80038B28(self->duel)) {
            self->flags |= 8;
            /* In state 2 the request has to wait in nextState. */
            if (self->state == 2 || (self->prevAction != NULL && self->prevState == 2)) {
                self->nextState = 5;
            } else if (self->state < 5) {
                self->state = 5;
            }
        }
    }
    return excess;
}

/* 8006E2DC size 0x9C tested: subtracts without damage bonus, enters state 5 at zero | live: life effect: -500 through it */
/* Takes life from the monster without looking at its defence. A negative value heals it. Returns 0 when the
 * life has run out, otherwise 1. */
s32 RaceMonster_ReduceLife(RaceMonster *self, s32 damage) {
    s32 alive = 1;

    if ((self->life -= damage) <= 0) {
        self->life = 0;
        if (fn_80038B28(self->duel)) {
            /* Ask for the destruction (state 5); in state 2 the request has to wait in nextState. */
            if (self->state == 2) {
                self->nextState = 5;
            } else if (self->state < 5) {
                self->state = 5;
            }
        }
        alive = 0;
    }
    /* After healing, the maximum follows the life. */
    if (self->life > self->maxLife) {
        self->maxLife = self->life;
    }
    return alive;
}
