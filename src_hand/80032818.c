#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* fixed cards of a tutorial race; -1 = empty */
typedef struct TutorialSetup {
    /* 0x00 */ s16 hand[6];
    /* 0x0C */ s16 setCards[3];
    /* 0x12 */ s16 deck[25];
    /* 0x44 */ s16 fieldMonster;
    /* 0x46 */ s16 lifePoints;
    /* 0x48 */ s16 dCounter;
} TutorialSetup;
extern s16 s_setCardStateTimes[];

/* Gives the racer the hand, traps, deck and values of a tutorial step instead of the normal start. Card number
 * -1 means an empty place. */
void RacerDuel_ApplyTutorialSetup(RacerDuel *self, TutorialSetup *setup) {
    s32 i;

    /* Hand: take only the places that hold a card. */
    self->handCount = 0;
    for (i = 0; i < 6; i++) {
        if (setup->hand[i] >= 0) {
            self->hand[self->handCount++] = setup->hand[i];
        }
    }
    for (i = 0; i < self->handCount; i++) {
        self->handState[i] = 0;
        self->handFlags[i] = 0x10000;
    }
    if (self->handCount > 0) {
        self->handCursor = 0;
    } else {
        self->handCursor = -1;
    }
    /* Set traps, starting with the state "being set" (1). */
    self->setCount = 0;
    for (i = 0; i < 3; i++) {
        if (setup->setCards[i] >= 0) {
            self->setCards[self->setCount++] = setup->setCards[i];
        }
    }
    for (i = 0; i < self->setCount; i++) {
        s32 state = self->setState[i] = 1;
        self->setFlags[i] |= 0x10000;
        self->setTimer[i] = s_setCardStateTimes[state];
    }
    /* The deck keeps the given order; it is not shuffled. */
    self->deckCount = 0;
    self->deckPos = 0;
    for (i = 0; i < 25; i++) {
        self->deck[i] = setup->deck[i];
        if (self->deck[i] >= 0) {
            self->deckCount++;
        }
    }
    /* Monster on the field, life points and counters. */
    if (setup->fieldMonster >= 0) {
        self->fieldMonster = setup->fieldMonster;
    }
    self->lifePoints = self->prevLifePoints = setup->lifePoints;
    self->dCounter = setup->dCounter;
}
