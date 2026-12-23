/* game/engine/race_racer_duel_part2.c  0x80032818-0x8003314C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CRaceCardMotion_DrawEffects(void *motion);
void CRaceCardMotion_DrawModel(void *motion, SceneLayer *layer);
void Effect_AddToDraw2D(Effect *effect);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);
void RacerDuel_AddDGauge(RacerDuel *self, s32 amount);
void RacerDuel_AddHandCard(RacerDuel *self, s16 card, s32 instant);
void RacerDuel_Draw(RacerDuel *self);
s32 RacerDuel_DrawCard(RacerDuel *self, s32 normalDraw, s32 instant, s32 useBonus);
void RacerDuel_SetDestinyDrawThreshold(RacerDuel *self, s16 arg1);
void RacerDuel_SetLifeBonus(RacerDuel *self, s16 arg1);
s32 RacerDuel_TryDestinyDraw(RacerDuel *self);
void RacerEffect_DrawEffects(void *effect);
void RacerEffect_DrawModel(void *effect, SceneLayer *layer);
u32 Racer_GetFlags(Racer *racer);
SceneLayer *SceneManager_GetLayer(SceneManager *manager, s32 index);
void fn_80032E8C(void);
extern SceneManager *g_sceneManager;

/* 80032818 size 0x2D8 proven: fixed hand, deck and life from tutorial data */
#pragma push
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
#pragma pop

/* 80032AF0 size 0x2E8 proven: gauge, timers, effects, hand and HUD */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct RaceHud { u8 unk0[0x14]; void *lifeHuds[4]; } RaceHud;
typedef struct DuelTimersView { u8 unk0[0x24]; void *shots[2]; u8 unk2C[0x41C]; s32 timer448; u8 unk44C[0x40]; s32 frameCount; } DuelTimersView;
void RacerDuel_UseHandCard(RacerDuel *self, s32 slot, s32 force);
void RacerDuel_UpdateHand(RacerDuel *self);
void RacerDuel_UpdateSetCards(RacerDuel *self);
void RacerDuel_UpdateCardHud(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdatePlayable(RacerDuel *self);
s32 RaceMonster_IsIdle(void *monster);
s32 RaceMonster_GetCardAttackCost(void *monster);
void RacerDuel_UpdateHandHud(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdateMeters(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdateMessageHud(RacerDuel *self, RaceHud *raceHud);
void RaceLifeHud_StartChange(void *hud, s32 life, s32 oldLife);
void RacerDuel_UpdateLogHud(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdateCutIn(RacerDuel *self, RaceHud *raceHud);
s32 Effect_IsFinished(Effect *effect);
void *Effect_dtor(Effect *effect, s16 inCharge);
void Effect_Update(Effect *effect);
void RacerDuel_UpdateActivationHud(RacerDuel *self, RaceHud *raceHud);
void RacerDuel_UpdateStatusBits(RacerDuel *self);
void RacerDuel_RemoveEffect(RacerDuel *self, s32 slot);
void RacerDuel_UpdateEffectModelMtx(RacerDuel *self);
s32 Shot_IsFree(void *shot);
void RacerDuel_SendStatusToHud(RacerDuel *self);

static inline void RacerDuel_UpdateEffectTimes(RacerDuel *self) {
    s32 i;
    for (i = 0; i < 20; i++) {
        if (self->effects[i].type != 0 && self->effects[i].time > 0) {
            if (--self->effects[i].time == 0) {
                RacerDuel_RemoveEffect(self, i);
            }
        }
    }
}

/* Runs the card game of one racer for one frame: hand, set traps, running effects and, for human players, the
 * display. */
void RacerDuel_Update(RacerDuel *self, RaceHud *raceHud) {
    DuelTimersView *timers = (DuelTimersView *)self;
    s32 shot;

    /* busyCard is a hand place that was chosen earlier; use this card now. */
    if (self->busyCard >= 0) {
        RacerDuel_UseHandCard(self, self->busyCard, 1);
        self->busyCard = -1;
    }
    RacerDuel_UpdateHand(self);
    RacerDuel_UpdateSetCards(self);
    if (self->hudEnabled) {
        RacerDuel_UpdateCardHud(self, raceHud);
    }
    RacerDuel_UpdatePlayable(self);
    /* Flag 4 = attacking is not possible now. The cost must be covered by the counters, unless flag 0x80000 (free attack) is set. */
    self->flags &= ~4;
    if (self->fieldMonster >= 0) {
        if (RaceMonster_IsIdle(self->monster)) {
            s32 cost = RaceMonster_GetCardAttackCost(self->monster) - self->costModifierB;

            if (self->dCounter < cost && !(self->flags & 0x80000)) {
                self->flags |= 4;
            }
        } else {
            self->flags |= 4;
        }
    } else {
        self->flags |= 4;
    }
    /* Flag 0x800000 = the monster may not attack. */
    if (self->flags & 0x800000) {
        self->flags |= 4;
    }
    if (self->hudEnabled) {
        RacerDuel_UpdateHandHud(self, raceHud);
        RacerDuel_UpdateMeters(self, raceHud);
        RacerDuel_UpdateMessageHud(self, raceHud);
        /* Let the life point display move to the new value. */
        if (self->prevLifePoints != self->lifePoints || self->lifeChanged) {
            RaceLifeHud_StartChange(raceHud->lifeHuds[self->racer->index], self->lifePoints, self->prevLifePoints);
            self->lifeChanged = 0;
        }
        self->prevLifePoints = self->lifePoints;
        RacerDuel_UpdateLogHud(self, raceHud);
        RacerDuel_UpdateCutIn(self, raceHud);
        if (self->effect != NULL) {
            /* Delete the 2D effect when it has ended. */
            if (Effect_IsFinished(self->effect)) {
                if (self->effect != NULL) {
                    Effect_dtor(self->effect, 1);
                    self->effect = NULL;
                }
            } else {
                Effect_Update(self->effect);
            }
        }
    }
    RacerDuel_UpdateActivationHud(self, raceHud);
    RacerDuel_UpdateStatusBits(self);
    RacerDuel_UpdateEffectTimes(self);
    RacerDuel_UpdateEffectModelMtx(self);
    /* Forget shots that have ended and move the second one up to the first place. */
    for (shot = 0; shot < 2; shot++) {
        if (timers->shots[shot] != NULL && Shot_IsFree(timers->shots[shot])) {
            timers->shots[shot] = NULL;
            if (shot == 0 && timers->shots[1] != NULL) {
                timers->shots[0] = timers->shots[1];
                timers->shots[1] = NULL;
                shot = -1;
            }
        }
    }
    RacerDuel_SendStatusToHud(self);
    /* These timers count only when they were started; -1 = off. */
    if (timers->timer448 >= 0) {
        timers->timer448++;
    }
    if (self->timer278 >= 0) {
        self->timer278++;
    }
    timers->frameCount++;
}
#pragma pop

/* 80032DD8 size 0xB4 likely: barrier and magic models | live: ran only where expected */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void CRaceCardMotion_UpdateMatrix(void *motion, Mtx34f *mtx);
void RacerEffect_CalcEffects(void *effect, Mtx34f *mtx);

static inline void RacerDuel_UpdateBarrierModels(RacerDuel *self) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (self->barrierTypes[i] != 0) {
            CRaceCardMotion_UpdateMatrix(self->barrierModels[i], &self->barrierMtx[i]);
        }
    }
}

/* Moves the visible effects of the card game to their new places: model effect, both card effects and the
 * barriers. Each one only while it is switched on. */
void RacerDuel_UpdateEffectModels(RacerDuel *self) {
    if (self->unk2D4[0x18]) {
        RacerEffect_CalcEffects(self->modelEffect, &self->mtx2FC);
    }
    if (self->unk2D4[0x20]) {
        CRaceCardMotion_UpdateMatrix(self->magicEffects[0], &self->mtx32C);
    }
    if (self->unk2D4[0x22]) {
        CRaceCardMotion_UpdateMatrix(self->magicEffects[1], &self->mtx35C);
    }
    RacerDuel_UpdateBarrierModels(self);
}
#pragma pop

/* 80032E8C size 0x4 none:  | live: not reached */
void fn_80032E8C(void) {

}

/* 80032E90 size 0x10C proven: draws effect models */
/* Draws the effects of the card game: model effect, both card effects and barriers go to layer 20. */
void RacerDuel_Draw(RacerDuel *self) {
    SceneLayer *layer = SceneManager_GetLayer(g_sceneManager, 20);
    s32 i;

    if (self->unk2D4[0x18]) {
        RacerEffect_DrawModel(self->modelEffect, layer);
        RacerEffect_DrawEffects(self->modelEffect);
    }
    if (self->unk2D4[0x20]) {
        CRaceCardMotion_DrawModel(self->magicEffects[0], layer);
        CRaceCardMotion_DrawEffects(self->magicEffects[0]);
    }
    if (self->unk2D4[0x22]) {
        CRaceCardMotion_DrawModel(self->magicEffects[1], layer);
        CRaceCardMotion_DrawEffects(self->magicEffects[1]);
    }
    for (i = 0; i < 2; i++) {
        if (self->barrierTypes[i] != 0) {
            CRaceCardMotion_DrawModel(self->barrierModels[i], layer);
            CRaceCardMotion_DrawEffects(self->barrierModels[i]);
        }
    }
    /* The 2D effect on the screen is hidden while the player looks back (flag 0x1000). */
    if (self->effect != NULL && !(Racer_GetFlags(self->racer) & 0x1000)) {
        Effect_AddToDraw2D(self->effect);
    }
}

/* 80032F9C size 0x70 proven: 1000 points give one counter, max 12 */
/* Fills the D-Gauge. More than 1000 points give one counter, and 12 counters are the most a racer can have. */
void RacerDuel_AddDGauge(RacerDuel *self, s32 amount) {
    s16 gain;

    if (self->dCounter >= 12) {
        self->dGauge = 0;
        return;
    }
    /* Card effects can change the rate, but at least 1 point is always added. */
    gain = amount + self->gaugeRate;
    if (gain <= 0) {
        gain = 1;
    }
    self->dGauge += gain;
    /* Above 1000: one more counter, and the gauge starts from 0. Points above 1000 are lost. */
    if (self->dGauge > 1000) {
        self->dCounter++;
        if (self->dCounter > 12) {
            self->dCounter = 12;
        }
        self->dGauge = 0;
    }
}

/* 8003300C size 0x8 tested: live test: Code: RacerDuel_TryDestinyDraw compares the counted situation points with this value (plus a card effect). | was RacerDuel_SetUnk136 */
void RacerDuel_SetDestinyDrawThreshold(RacerDuel *self, s16 arg1) {
    self->unk136 = arg1;
}

/* 80033014 size 0x8 tested: live test: Code: RacerDuel_Reset sets lifePoints = unk12C + 4000. The wrapper 8002AD20 Racer_SetDuelUnk12C should follow as Racer_SetLifeBonus. | was RacerDuel_SetUnk12C */
void RacerDuel_SetLifeBonus(RacerDuel *self, s16 arg1) {
    self->unk12C = arg1;
}

/* 8003301C size 0x130 proven: deck to hand, hand limit 6 */
/* Draws cards from the deck into the hand. normalDraw allows a Destiny Draw and a voice line; useBonus draws as
 * many extra cards as effect 49 allows. Returns 1 when a card was drawn or the
 * draw is remembered for later. */
s32 RacerDuel_DrawCard(RacerDuel *self, s32 normalDraw, s32 instant, s32 useBonus) {
    s32 result = 0;
    s32 count = 1;
    s32 i;

    if (useBonus) {
        count = self->effect49Value + 1;
    }
    for (i = 0; i < count; i++) {
        if (self->deckPos < self->deckCount) {
            if (self->handCount < 6) {
                result = 0;
                if (normalDraw) {
                    /* The Destiny Draw is tried first; if it works, this round draws no card from the top of the deck. */
                    result = RacerDuel_TryDestinyDraw(self);
                }
                if (!result) {
                    s32 instantAdd = instant;

                    if (normalDraw) {
                        instantAdd = 0;
                    }
                    RacerDuel_AddHandCard(self, self->deck[self->deckPos++], instantAdd);
                    result = 1;
                    if (normalDraw && !instant) {
                        if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                            RaceVoice_Request(self->telop, self->racerIndex, 1, 0);
                        }
                    }
                }
            /* The hand is full, but a card is just leaving it: remember to draw as soon as there is room. */
            } else if (self->flags & 0x4000) {
                *(s16 *)self->unkC4 = 1;
                result = 1;
            }
        }
    }
    return result;
}
