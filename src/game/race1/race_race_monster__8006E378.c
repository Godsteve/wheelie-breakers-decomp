/* game/race1/race_race_monster__8006E378.c: RaceMonster_Summon. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006E378 size 0x148 tested: sets the card, state 1 or synchro flag 0x10 | live: summon of a chosen card goes through it, card number and state set */
#include "wb/race1.h"

typedef struct MonsterCard { u8 unk0[4]; s16 kind; } MonsterCard;
MonsterCard *CardInfo_GetMonster(void *cardInfo, s32 cardId);
extern void *gCardInfo;
typedef struct RacerNo { u8 unk0[0x2C]; s32 racerNo; } RacerNo;

/* Puts a monster on the field at pos. If one is already there it is replaced (state 1); otherwise the new
 * models are created at once. */
void RaceMonster_Summon(RaceMonster *self, s32 cardId, RaceVec3 *pos) {
    s32 synchro = 0;

    self->summonPos.x = pos->x;
    self->summonPos.y = pos->y;
    self->summonPos.z = pos->z;
    /* Flag 0x10 = this is a synchro summon. */
    self->flags &= ~0x10;
    if (self->cardId >= 0) {
        self->prevCardId = self->cardId;
        self->cardId = cardId;
        self->state = 1;
        /* Card kind 3 is synchro and 4 is tuner: a synchro monster that takes the place of a tuner. Flag 0x20 blocks this for one summon. */
        if (!(self->flags & 0x20) && CardInfo_GetMonster(gCardInfo, cardId)->kind == 3
            && CardInfo_GetMonster(gCardInfo, self->prevCardId)->kind == 4) {
            synchro = 1;
            self->flags |= 0x10;
        }
    } else {
        self->cardId = cardId;
        self->prevCardId = -1;
        RaceMonster_DestroyModels(self);
        RaceMonster_CreateModels(self);
    }
    self->flags &= ~0x20;
    self->nextState = 0;
    /* Flag 8 = the destruction of the monster is asked for. */
    self->flags &= ~8;
    /* Status bit 14 = synchro summon, 12 = normal summon, for both lists of the race display. */
    if (synchro) {
        RaceManager_SetHudStatusFlag14C(self->race, ((RacerNo *)self->racer)->racerNo, 14);
        RaceManager_SetHudStatusFlag16C(self->race, ((RacerNo *)self->racer)->racerNo, 14);
    } else {
        RaceManager_SetHudStatusFlag14C(self->race, ((RacerNo *)self->racer)->racerNo, 12);
        RaceManager_SetHudStatusFlag16C(self->race, ((RacerNo *)self->racer)->racerNo, 12);
    }
}
