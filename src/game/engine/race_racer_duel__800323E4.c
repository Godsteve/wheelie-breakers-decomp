/* game/engine/race_racer_duel__800323E4.c: RacerDuel_Reset. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 800323E4 size 0x434 proven: 4000 life points, shuffles 25 cards, first hand */
#include "wb/engine.h"

typedef struct DeckData { s16 unk0; s16 cards[25]; s16 count; } DeckData;
/* RacerDuel with the types of more fields known */
typedef struct DuelState {
    /* 0x000 */ void *resource;
    /* 0x004 */ void *telop; /* 800A3908 object */
    /* 0x008 */ Racer *racer;
    /* 0x00C */ void *monster;
    /* 0x010 */ RaceManager *raceManager;
    /* 0x014 */ u8 pad14[0x4];
    /* 0x018 */ void *modelEffect;
    /* 0x01C */ void *magicEffects[2];
    /* 0x024 */ void *unk24;
    /* 0x028 */ void *unk28;
    /* 0x02C */ Effect *effect;
    /* 0x030 */ u8 pad30[0xC];
    /* 0x03C */ s32 barrierTypes[2];
    /* 0x044 */ void *barrierModels[2];
    /* 0x04C */ DeckData *deckData;
    /* 0x050 */ s16 deck[25];
    /* 0x082 */ s16 deckCount;
    /* 0x084 */ s16 deckPos;
    /* 0x086 */ s16 handCount;
    /* 0x088 */ s16 hand[6];
    /* 0x094 */ u32 handFlags[6]; /* bit 0 cannot be played, 0x10000 being removed */
    /* 0x0AC */ s16 handState[6];
    /* 0x0B8 */ s16 handTimer[6];
    /* 0x0C4 */ s16 unkC4;
    /* 0x0C6 */ s16 discardCount;
    /* 0x0C8 */ s16 unkC8;
    /* 0x0CA */ s16 setCount;
    /* 0x0CC */ s16 setCards[3];
    /* 0x0D2 */ u8 padD2[0x2];
    /* 0x0D4 */ u32 setFlags[3];
    /* 0x0E0 */ s16 setState[3];
    /* 0x0E6 */ s16 setTimer[3];
    /* 0x0EC */ s16 unkEC;
    /* 0x0EE */ s16 usedCards[25];
    /* 0x120 */ s16 usedCount;
    /* 0x122 */ s16 lifePoints; /* 0-9999, start 4000 */
    /* 0x124 */ s16 prevLifePoints;
    /* 0x126 */ s16 dCounter; /* 0-12 */
    /* 0x128 */ s16 dGauge; /* 1000 gives one counter */
    /* 0x12A */ s16 gaugeRate;
    /* 0x12C */ s16 unk12C;
    /* 0x12E */ u8 hudEnabled;
    /* 0x12F */ u8 pad12F[0x1];
    /* 0x130 */ u32 flags;
    /* 0x134 */ s16 racerIndex;
    /* 0x136 */ s16 unk136;
    /* 0x138 */ s16 effect48Value;
    /* 0x13A */ u8 pad13A[0x2];
    /* 0x13C */ s32 nextEffectId;
    /* 0x140 */ s32 effectId; /* id given to effects of the current card */
    /* 0x144 */ DuelEffect effects[20];
    /* 0x234 */ s16 lastTrap;
    /* 0x236 */ s16 effect6Value;
    /* 0x238 */ s16 unk238;
    /* 0x23A */ s16 costModifierA;
    /* 0x23C */ s16 costModifierB;
    /* 0x23E */ s16 handCursor;
    /* 0x240 */ s16 prevHandCursor;
    /* 0x242 */ u8 pad242[0x2];
    /* 0x244 */ s16 fieldMonster; /* card number, -1 none */
    /* 0x246 */ s16 pendingCard;
    /* 0x248 */ s16 pendingHandSlot;
    /* 0x24A */ u8 attackRequest;
    /* 0x24B */ u8 pad24B[0x1];
    /* 0x24C */ s16 busyCard;
    /* 0x24E */ s16 lastCount; /* result used by value kind 11 */
    /* 0x250 */ s16 unk250;
    /* 0x252 */ u8 pad252[0x2];
    /* 0x254 */ s16 unk254;
    /* 0x256 */ s16 unk256;
    /* 0x258 */ s16 unk258;
    /* 0x25A */ u8 unk25A;
    /* 0x25B */ u8 pad25B[0x1];
    /* 0x25C */ s32 lastValue; /* result used by value kinds 9 and 12 */
    /* 0x260 */ s32 unk260;
    /* 0x264 */ s16 effect49Value;
    /* 0x266 */ u8 pad266[0x2];
    /* 0x268 */ u32 usedTrapBits[4]; /* once per lap */
    /* 0x278 */ s32 timer278;
    /* 0x27C */ u8 destinyDrawUsed;
    /* 0x27D */ u8 affected[8];
    /* 0x285 */ u8 pad285[0x7];
    /* 0x28C */ u32 statusBits;
    /* 0x290 */ u8 unk290;
    /* 0x291 */ u8 pad291[0x1];
    /* 0x292 */ s16 effect36Count;
    /* 0x294 */ s16 barrierCount;
    /* 0x296 */ s16 logCount;
    /* 0x298 */ s16 logCards[10];
    /* 0x2AC */ s16 logSources[10];
    /* 0x2C0 */ s32 logTypes[5];
    /* 0x2D4 */ u8 pad2D4[0x14];
    /* 0x2E8 */ s16 unk2E8;
    /* 0x2EA */ s16 unk2EA;
    /* 0x2EC */ u8 unk2EC;
    /* 0x2ED */ u8 unk2ED;
    /* 0x2EE */ u8 pad2EE[0x2];
    /* 0x2F0 */ f32 unk2F0;
    /* 0x2F4 */ u8 unk2F4;
    /* 0x2F5 */ u8 pad2F5[0x1];
    /* 0x2F6 */ u8 unk2F6[2];
    /* 0x2F8 */ u8 lifeChanged;
    /* 0x2F9 */ u8 pad2F9[0x3];
    /* 0x2FC */ Mtx34f mtx2FC;
    /* 0x32C */ Mtx34f mtx32C;
    /* 0x35C */ Mtx34f mtx35C;
    /* 0x38C */ Mtx34f barrierMtx[2];
    /* 0x3EC */ s32 unk3EC;
    /* 0x3F0 */ s32 showMessages[4]; /* -1 free */
    /* 0x400 */ s32 hideMessages[4]; /* -1 free */
    /* 0x410 */ s32 unk410;
    /* 0x414 */ s32 activationType;
    /* 0x418 */ s32 activationTimer;
    /* 0x41C */ s16 *eventData;
    /* 0x420 */ s16 eventValue;
    /* 0x422 */ u8 finishMessageShown;
    /* 0x423 */ u8 pad423[0x1];
    /* 0x424 */ s32 statMonstersLost;
    /* 0x428 */ s32 stat428;
    /* 0x42C */ s32 statMonsterDamage;
    /* 0x430 */ s32 unk430;
    /* 0x434 */ s32 unk434;
    /* 0x438 */ s32 statTrapsUsed;
    /* 0x43C */ s32 unk43C;
    /* 0x440 */ s32 unk440;
    /* 0x444 */ s32 unk444;
    /* 0x448 */ s32 unk448;
    /* 0x44C */ s16 unk44C;
    /* 0x44E */ u8 pad44E[0x2];
    /* 0x450 */ s32 unk450;
    /* 0x454 */ s32 unk454;
    /* 0x458 */ s32 unk458;
    /* 0x45C */ s32 unk45C;
    /* 0x460 */ s32 unk460;
    /* 0x464 */ u8 pad464[0x4];
    /* 0x468 */ s32 unk468;
    /* 0x46C */ s32 unk46C;
    /* 0x470 */ s32 unk470;
    /* 0x474 */ s32 unk474;
    /* 0x478 */ u8 pad478[0x14];
    /* 0x48C */ s32 unk48C;
} DuelState;
extern const f32 lbl_803B2D10;
void RacerDuel_ShuffleCards(DuelState *self, s16 *deck, s16 *cards, s16 count);
void RacerEffect_SetFiles(void *effect, void *resource);
void RacerEffect_Stop(void *effect);
void CRaceCardMotion_SetData(void *motion, void *resource);
void CRaceCardMotion_Stop(void *motion);
void *Effect_dtor(Effect *effect, s16 inCharge);

/* Sets the card game state of a racer to the values of a race start: shuffled deck, empty hand, no traps, 4000
 * life points and no counters. */
void RacerDuel_Reset(DuelState *self) {
    s32 i;

    /* Take over the deck in random order. */
    self->deckCount = self->deckData->count;
    RacerDuel_ShuffleCards(self, self->deck, self->deckData->cards, self->deckCount);
    self->deckPos = 0;
    self->handCount = 0;
    /* Six empty places in the hand; -1 = no card, flag 1 = cannot be played. */
    for (i = 0; i < 6; i++) {
        self->hand[i] = -1;
        self->handFlags[i] = 1;
        self->handState[i] = 0;
        self->handTimer[i] = 0;
    }
    self->unkC4 = 0;
    self->discardCount = 0;
    self->unkC8 = 0;
    self->setCount = 0;
    /* Three places for set traps. */
    for (i = 0; i < 3; i++) {
        self->setCards[i] = -1;
        self->setFlags[i] = 0;
        self->setState[i] = 0;
        self->setTimer[i] = 0;
    }
    self->unkEC = 0;
    /* List of the cards that were used. */
    for (i = 0; i < 25; i++) {
        self->usedCards[i] = -1;
    }
    self->usedCount = 0;
    /* unk12C is a bonus on the 4000 life points. */
    self->lifePoints = self->unk12C + 4000;
    self->prevLifePoints = self->lifePoints;
    self->dCounter = 0;
    self->dGauge = 0;
    self->flags = 0;
    self->gaugeRate = 0;
    self->handCursor = -1;
    self->prevHandCursor = -1;
    self->fieldMonster = -1;
    self->pendingCard = -1;
    self->busyCard = -1;
    self->pendingHandSlot = -1;
    self->lastCount = 0;
    self->lastValue = 0;
    self->unk250 = 0;
    self->nextEffectId = 1;
    self->effectId = 1;
    /* No card effect is running (type 0). */
    for (i = 0; i < 20; i++) {
        self->effects[i].type = 0;
    }
    self->lastTrap = 0;
    self->effect6Value = 0;
    self->unk238 = 12;
    self->costModifierA = 0;
    self->costModifierB = 0;
    self->hudEnabled = 0;
    /* Only human players have a card display. */
    if (self->racer->isHuman) {
        self->hudEnabled = 1;
    }
    self->attackRequest = 0;
    self->unk2EC = 0;
    /* Connect the effect objects with the race resources and stop them. */
    RacerEffect_SetFiles(self->modelEffect, self->resource);
    RacerEffect_Stop(self->modelEffect);
    self->unk2F4 = 0;
    CRaceCardMotion_SetData(self->magicEffects[0], self->resource);
    CRaceCardMotion_Stop(self->magicEffects[0]);
    self->unk2F6[0] = 0;
    CRaceCardMotion_SetData(self->magicEffects[1], self->resource);
    CRaceCardMotion_Stop(self->magicEffects[1]);
    self->unk2F6[1] = 0;
    for (i = 0; i < 2; i++) {
        CRaceCardMotion_SetData(self->barrierModels[i], self->resource);
        CRaceCardMotion_Stop(self->barrierModels[i]);
        self->barrierTypes[i] = 0;
    }
    if (self->effect != NULL) {
        Effect_dtor(self->effect, 1);
        self->effect = NULL;
    }
    self->logCount = 0;
    /* Empty the list of cards that hit this racer. */
    for (i = 0; i < 10; i++) {
        self->logCards[i] = -1;
        self->logSources[i] = -1;
    }
    self->unk2E8 = 0;
    self->unk2EA = 0;
    self->unk450 = 0;
    self->unk454 = 0;
    self->unk458 = 0;
    self->unk45C = 0;
    self->unk460 = -1;
    self->unk468 = 0;
    self->unk46C = 0;
    self->unk470 = -1;
    self->unk28 = NULL;
    self->unk24 = NULL;
    self->effect48Value = 0;
    self->effect49Value = 0;
    self->finishMessageShown = 0;
    /* No messages wait to be shown or hidden. */
    for (i = 0; i < 4; i++) {
        self->showMessages[i] = -1;
        self->hideMessages[i] = -1;
    }
    self->unk410 = 0;
    self->activationType = 0;
    self->activationTimer = 0;
    self->unk250 = 0;
    self->unk3EC = 0;
    self->eventData = NULL;
    /* Counters for the points after the race. */
    self->statMonstersLost = 0;
    self->stat428 = 0;
    self->statMonsterDamage = 0;
    self->unk430 = 0;
    self->unk434 = 0;
    self->statTrapsUsed = 0;
    self->unk43C = 0;
    self->unk440 = 0;
    self->unk444 = 0;
    self->unk48C = 0;
    self->lifeChanged = 0;
    self->unk254 = -1;
    self->unk256 = -2;
    self->unk258 = 0;
    self->unk25A = 0;
    self->unk2ED = 0;
    self->unk2F0 = lbl_803B2D10;
    self->unk260 = -1;
    self->unk448 = -1;
    self->unk44C = -1;
    for (i = 0; i < 4; i++) {
        self->usedTrapBits[i] = 0;
    }
    self->destinyDrawUsed = 0;
    self->timer278 = -1;
    self->unk474 = 0;
    self->unk290 = 0;
    self->effect36Count = 0;
    self->barrierCount = 0;
}
