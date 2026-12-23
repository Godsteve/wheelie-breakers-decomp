/* game/engine/race_racer_duel__80033650.c: RacerDuel_PlayPendingCard. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 80033650 size 0x16C proven: monster, attack, magic or trap */
#include "wb/engine.h"

typedef struct CardRecord { u16 number; u16 kind; } CardRecord;
extern void *gCardInfo;
extern s16 s_setCardStateTimes[];
void RacerDuel_SummonMonster(RacerDuel *self);
void RacerDuel_MonsterAttackCommand(RacerDuel *self);
void RacerDuel_ActivateMagic(RacerDuel *self);
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);

/* Carries out the chosen action: 0 summon a monster, 1 attack, 2 play a magic card, 3 set a trap card. */
void RacerDuel_PlayPendingCard(RacerDuel *self, s32 action) {
    switch (action) {
    case 0:
        RacerDuel_SummonMonster(self);
        break;
    case 1:
        RacerDuel_MonsterAttackCommand(self);
        break;
    case 2:
        RacerDuel_ActivateMagic(self);
        break;
    case 3:
        /* Kind 2 = trap card; three at most can be set. */
        if (self->pendingCard >= 0 && CardInfo_GetCard(gCardInfo, self->pendingCard)->kind == 2 && self->setCount < 3) {
            s16 card;

            RacerDuel_RemoveHandCard(self, self->pendingHandSlot, 3);
            card = self->pendingCard;
            if (self->setCount < 3) {
                self->setCards[self->setCount] = card;
                /* State 1 = the card is just being set; the timer ends this state. */
                self->setState[self->setCount] = 1;
                self->setFlags[self->setCount] |= 0x10000;
                self->setTimer[self->setCount] = s_setCardStateTimes[1];
                self->setCount++;
                (*(s16 *)self->unkEC)--;
                if (*(s16 *)self->unkEC < 0) {
                    *(s16 *)self->unkEC = 0;
                }
            }
            /* The choice has been carried out; the rider says his line for a played card. */
            self->pendingCard = -1;
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                RaceVoice_Request(self->telop, self->racerIndex, 7, 0);
            }
        }
        break;
    }
}
