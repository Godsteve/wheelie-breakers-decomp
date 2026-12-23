/* game/race1/race_race_ai_ctrl__8005562C.c: CRaceAICtrl_UpdateCards. Belongs to game/race1/race_race_ai_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 8005562C size 0x120 tested: card timers and card actions | live: off: computer racers use no cards */
#include "wb/race1.h"

typedef struct CRaceAICtrlCards {
    /* 0x000 */ u8 unk0[0x144];
    /* 0x144 */ f32 monsterWait;
    /* 0x148 */ u8 unk148;
    /* 0x149 */ u8 hadFieldMonster;
    /* 0x14A */ u8 unk14A[0x12];
    /* 0x15C */ f32 cardWait;
    /* 0x160 */ u8 unk160[0x28];
    /* 0x188 */ f32 framesSinceCard;
    /* 0x18C */ u8 cardUsed;
    /* 0x190 */ u8 unk190[0x1C];
    /* 0x1AC */ f32 cardCooldown;
} CRaceAICtrlCards;
s32 RacerDuel_HasFieldMonster(void *duel);
void CRaceAICtrl_SelectCardAction(CRaceAICtrlCards *self, void *racer, void *duel, s32 canPlayCard);

/* Runs the timers for the card play of a computer racer and lets it choose an action when it may. canPlayCard
 * allows playing cards. */
void CRaceAICtrl_UpdateCards(CRaceAICtrlCards *self, void *racer, void *duel, s32 canPlayCard) {
    self->cardUsed = 0;
    if (self->monsterWait > 0.0f) {
        self->monsterWait -= 1.0f;
    }
    if (self->cardCooldown > 0.0f) {
        self->cardCooldown -= 1.0f;
    }
    /* The monster has just been lost: wait 300 frames. */
    if (self->hadFieldMonster && !RacerDuel_HasFieldMonster(duel)) {
        self->monsterWait = 300.0f;
    }
    self->hadFieldMonster = RacerDuel_HasFieldMonster(duel);
    /* Choose something to do. */
    if (self->cardWait <= 0.0f) {
        CRaceAICtrl_SelectCardAction(self, racer, duel, canPlayCard);
    }
    /* Count the frames since the last card, up to 60000. */
    if (self->cardUsed == 0) {
        if (self->framesSinceCard < 60000.0f) {
            self->framesSinceCard += 1.0f;
        } else {
            self->framesSinceCard = 60000.0f;
        }
    } else {
        self->framesSinceCard = 0.0f;
    }
}
