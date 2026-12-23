/* game/engine/race_racer_duel_part6.c  0x80035760-0x80038280. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 CardInfo_GetCard(void *arg0, s32 arg1);
s32 CardInfo_GetMagic(void *arg0, s32 arg1);
s32 RaceMonster_ReduceLife(void *monster, s32 damage);
s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);
void RacerDuel_AddLifeNeg(RacerDuel *self, s16 arg1);
void RacerDuel_AddLifePoints(RacerDuel *self, s32 arg1);
void RacerDuel_AddLog(RacerDuel *self, s16 arg1, s16 arg2, s32 arg3);
s32 RacerDuel_CanAttack(RacerDuel *self);
s32 RacerDuel_CanUseHandCard(RacerDuel *self, s32 slot);
s32 RacerDuel_CanUseSelected(RacerDuel *self);
s32 RacerDuel_DamageMonster(RacerDuel *self, s32 damage);
s16 RacerDuel_GetHandCard(RacerDuel *self, s32 arg1);
u16 RacerDuel_GetHandCardType(RacerDuel *self, s32 arg1);
s16 RacerDuel_GetMonsterAttack(RacerDuel *self);
s16 RacerDuel_GetPendingMagicType(RacerDuel *self);
s16 RacerDuel_GetSetCard(RacerDuel *self, s32 arg1);
s32 RacerDuel_HasBadEffect(RacerDuel *self);
s32 RacerDuel_HasCostModifier(RacerDuel *self);
s32 RacerDuel_HasDeckCards(RacerDuel *self);
s32 RacerDuel_HasEffect14(RacerDuel *self);
s32 RacerDuel_HasEffect26(RacerDuel *self);
s32 RacerDuel_HasEffect27(RacerDuel *self);
s32 RacerDuel_HasEffect36(RacerDuel *self);
s32 RacerDuel_HasEffect45(RacerDuel *self);
s32 RacerDuel_HasFieldMonster(RacerDuel *self);
s32 RacerDuel_HasGaugeRateDown(RacerDuel *self);
s32 RacerDuel_HasGaugeRateUp(RacerDuel *self);
s32 RacerDuel_HasGoodEffect(RacerDuel *self);
s32 RacerDuel_HasSpeedDown(RacerDuel *self);
s32 RacerDuel_HasSpeedUp(RacerDuel *self);
void RacerDuel_HideMessage(RacerDuel *self, s32 message);
u8 RacerDuel_IsAffected(RacerDuel *self, s32 arg1);
s32 RacerDuel_IsHandFull(RacerDuel *self);
s32 RacerDuel_NewEffectId(RacerDuel *self);
void RacerDuel_OnMonsterDestroyed(RacerDuel *self);
void RacerDuel_RemoveEffect(RacerDuel *, s32);
void RacerDuel_RemoveEffectsById(RacerDuel *self, u32 effectId);
void RacerDuel_Revive(RacerDuel *self);
void RacerDuel_SetDownFlags(RacerDuel *self);
void RacerDuel_SetLifePoints(RacerDuel *self, s16 arg1, s32 arg2);
void RacerDuel_ShowMessage(RacerDuel *self, s32 message);
extern void *gCardInfo;

/* 80035760 size 0x1F7C proven: 50 effect ids */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* fields of RacerDuel that the shared header does not name yet */
typedef struct DuelEffectView {
    u8 unk0[0x24E];
    s16 lastCount;      /* 0x24E cards found by effects 17 and 18 */
    u16 deckFlags;      /* 0x250 1 card drawn, 2 number shown, 4 hand full */
    u8 unk252[2];
    s16 currentMagic;   /* 0x254 card number, -1 none */
    u8 unk256[4];
    u8 applyingMagic;   /* 0x25A set while a magic card works on this racer */
    u8 unk25B[0x2B];
    s16 magicHit;       /* 0x286 1 life points hit, 2 monster hit */
} DuelEffectView;
#define VIEW(self) ((DuelEffectView *)(self))
extern s16 s_handCardStateTimes[8];
Racer *RaceManager_GetRacer(RaceManager *manager, s32 index);
void RaceManager_SetHudStatusFlag14C(RaceManager *manager, s32 racerIndex, s32 flag);
s32 RaceVoice_Request(void *voice, s16 racerIndex, s16 kind, u8 front);
s32 RaceMonster_ReduceLife(void *monster, s16 damage);
s32 RaceMonster_IsFlag1D8Clear(void *monster);
void RaceMonster_SetFlag1D8(void *monster);
void RaceMonster_RequestDestroy(void *monster);
s32 Racer_DamageMonster(Racer *racer, s16 damage);
void Racer_AddLifeNeg(Racer *racer, s16 damage);
s32 Racer_CanBeTargeted(Racer *racer);
s16 Racer_GetLifePoints(Racer *racer);
void Racer_SetLifePoints(Racer *racer, s16 life, s32 changed);
void Racer_ApplyStatus(Racer *racer, s32 id, s16 type, s16 value, s16 value2, s16 time);
void Racer_AddDCounter(Racer *racer, s16 amount, s16 source);
void Racer_ApplySlowdown(Racer *racer, s32 damage);
s32 Racer_DestroyRandomTrap(Racer *racer, s32 count, s32 silent);
s32 Racer_SearchDeck(Racer *racer, s32 kind, s16 value);
s32 Racer_DrawCard(Racer *racer, s32 normalDraw, s32 instant, s32 useBonus);
void Racer_ReturnMonsterToDeck(Racer *racer);
RacerDuel *Racer_GetDuel(Racer *racer);
s32 Racer_DiscardRandomHand(Racer *racer, s32 kind, s32 count);
s32 RacerDuel_CalcEffectValue(RacerDuel *self, s32 value, s32 kind, s32 target, s32 source);
void RacerDuel_AddLifePoints(RacerDuel *self, s16 amount);
void RacerDuel_AddHandCard(RacerDuel *self, s16 card, s32 instant);
s32 RacerDuel_SummonFromHand(RacerDuel *self, s32 filter);
void RacerDuel_RemoveEffect(RacerDuel *self, s32 slot);

/* Puts a lasting effect into the first free place of the list of 20. With a full list it is lost. */
static inline void AddEffect(RacerDuel *self, s32 id, s16 type, s16 value, s16 value2, s16 time) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 0) {
            break;
        }
    }
    if (i >= 0 && i < 20) {
        self->effects[i].type = type;
        self->effects[i].value = value;
        self->effects[i].value2 = value2;
        self->effects[i].time = time;
        self->effects[i].id = id;
    }
}

/* Takes life from the own field monster. Returns 1 when there is one. Voice 11 = monster damaged. */
static inline s32 DamageOwnMonster(RacerDuel *self, s16 damage) {
    s32 result;
    result = 0;

    if (self->fieldMonster >= 0) {
        if (RaceMonster_ReduceLife(self->monster, damage) && self->raceManager->soundEnabled && self->racer->soundEnabled) {
            RaceVoice_Request(self->telop, self->racerIndex, 11, 0);
        }
        result = 1;
    }
    return result;
}

/* Changes the D counters and keeps them between 0 and 12. */
static inline void AddDCounter(RacerDuel *self, s32 amount) {
    self->dCounter += amount;
    if (self->dCounter >= 12) {
        self->dCounter = 12;
        self->gaugeRate = 0;
    }
    if (self->dCounter < 0) {
        self->dCounter = 0;
    }
}

/* Asks for a message in the first free of four places. */
static inline void ShowMessage(RacerDuel *self, s32 message) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->showMessages[i] == -1) {
            self->showMessages[i] = message;
            break;
        }
    }
}

/* Sends all cards that are ready (state 0) back to the deck. State 5 = going back to the deck, bit 0x10000 = the
 * state has just changed. */
static inline void DiscardHand(RacerDuel *self) {
    s32 i;

    self->discardCount = 0;
    for (i = 0; i < self->handCount; i++) {
        if (self->handState[i] == 0) {
            self->handState[i] = 5;
            self->handFlags[i] |= 0x10000;
            self->handTimer[i] = s_handCardStateTimes[5];
            self->discardCount++;
        }
    }
    if (self->handCount > 0) {
        VIEW(self)->deckFlags = 1;
    }
}

/* Ends all effects with a running time. Returns 1 when there was one. */
static inline s32 RemoveTimedEffects(RacerDuel *self) {
    s32 removed = 0;
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type != 0 && self->effects[i].time > 0) {
            RacerDuel_RemoveEffect(self, i);
            removed = 1;
        }
    }
    return removed;
}

/* Carries out one card effect. type is the number of the effect, value and valueKind give its strength (see
 * RacerDuel_CalcEffectValue), time is its length in frames; time -3 means for one card, -4 until the next hit.
 * mode chooses who is meant: 0 the own side, 1 the target, 2 all others. For a magic card, self is the racer who
 * is hit and source the one who played it; for a trap, source is its owner. Returns 1 when the effect did
 * something.
 * Not finished: in case 29 two instructions stand in the wrong order. */
s32 RacerDuel_ExecuteEffect(RacerDuel *self, s16 type, s16 value, s16 valueKind, s16 mode, s16 time, s16 source, s16 target) {
    s32 raised[8];  /* racers whose status went up */
    s32 count;
    s32 lowered[8]; /* racers whose status went down */
    s32 result = 0;
    s32 raisedCount = 0;
    s32 loweredCount = 0;
    s32 i;
    Racer *racer;
    s32 amount;
    s32 racerCount;
    s16 racerNo;
    s32 id;

    /* Nobody is affected yet; RacerDuel_IsAffected reads this list afterwards. */
    for (i = 0; i < 8; i++) {
        self->affected[i] = 0;
    }
    /* In most cases the steps are the same: work out the value, choose the racer by mode, note who is affected and
     * let Racer_ApplyStatus start the lasting effect. Only an effect on the own side gets the id of the card
     * (effectId), others get 0. */
    switch (type) {
    /* Damage to the field monster of this racer (0) or of the target (1). */
    case 1: {
        s32 damage;
        s32 hit;
        damage = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);

        if (damage < 0) {
            damage = 0;
        }
        if (mode == 0) {
            hit = DamageOwnMonster(self, damage);

            if (damage > 0 && hit) {
                result = 1;
                self->affected[self->racerIndex] = 1;
                VIEW(self)->magicHit = 2;
            }
        } else if (mode == 1) {
            hit = Racer_DamageMonster(RaceManager_GetRacer(self->raceManager, target), damage);

            if (damage > 0 && hit) {
                result = 1;
                self->affected[target] = 1;
                VIEW(self)->magicHit = 2;
            }
        }
        self->lastValue = damage;
        break;
    }
    /* The field monster gets life back: negative damage. */
    case 2: {
        s32 amount = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);

        if (mode == 0) {
            DamageOwnMonster(self, -amount);
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            Racer_DamageMonster(RaceManager_GetRacer(self->raceManager, target), -amount);
            self->affected[target] = 1;
        }
        self->lastValue = amount;
        result = 1;
        break;
    }
    /* Takes life points: 0 from the source, 1 from the target, 2 from all racers but the source. */
    case 3: {
        s32 damage;
        s32 i;
        Racer *racer;
        damage = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);

        if (damage < 0) {
            damage = 0;
        }
        if (damage > 0) {
            if (mode == 0) {
                Racer_AddLifeNeg(RaceManager_GetRacer(self->raceManager, source), damage);
                self->affected[source] = 1;
            } else if (mode == 1) {
                Racer_AddLifeNeg(RaceManager_GetRacer(self->raceManager, target), damage);
                self->affected[target] = 1;
            } else if (mode == 2) {
                racerCount = self->raceManager->racerCount;

                for (i = 0; i < racerCount; i++) {
                    if (i != source) {
                        racer = RaceManager_GetRacer(self->raceManager, i);

                        if (Racer_CanBeTargeted(racer)) {
                            Racer_AddLifeNeg(racer, damage);
                            self->affected[i] = 1;
                        }
                    }
                }
            }
            result = 1;
            VIEW(self)->magicHit = 1;
        }
        self->lastValue = damage;
        break;
    }
    /* Gives life points to this racer (0) or to the target (1). */
    case 4: {
        amount = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);

        if (mode == 0) {
            RacerDuel_AddLifePoints(self, amount);
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            Racer_AddLifeNeg(RaceManager_GetRacer(self->raceManager, target), -amount);
            self->affected[target] = 1;
        }
        self->lastValue = amount;
        result = 1;
        break;
    }
    /* This racer and the source swap their life points. */
    case 5: {
        Racer *racer = RaceManager_GetRacer(self->raceManager, source);
        s16 life;
        life = Racer_GetLifePoints(racer);

        Racer_SetLifePoints(racer, self->lifePoints, 1);
        self->lifePoints = life;
        self->lifeChanged = 1;
        self->affected[self->racerIndex] = 1;
        self->affected[source] = 1;
        result = 1;
        break;
    }
    /* Synchro monsters that cost at least a certain amount (+0x238) are cheaper to summon. */
    case 6:
        if (mode == 0) {
            self->effect6Value = value;
            Racer_ApplyStatus(self->racer, self->effectId, type, value, valueKind, time);
            result = 1;
            self->affected[self->racerIndex] = 1;
        }
        break;
    /* Monsters cost less to summon (A) and to attack with (B). */
    case 7:
        if (mode == 0) {
            self->costModifierA += value;
            self->costModifierB += value;
            Racer_ApplyStatus(self->racer, self->effectId, type, value, valueKind, time);
            result = 1;
            self->affected[self->racerIndex] = 1;
        }
        break;
    /* More D counters for this racer (0) or the target (1). */
    case 8: {
        s16 amount;
        amount = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);

        if (mode == 0) {
            AddDCounter(self, amount);
            result = 1;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            Racer_AddDCounter(RaceManager_GetRacer(self->raceManager, target), amount, -1);
            result = 1;
            self->affected[target] = 1;
        }
        break;
    }
    /* Fewer D counters: 0 the source, 1 the target, 2 all racers but the source. gain - gain * 2 is -gain. */
    case 9: {
        s32 gain = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        s16 amount = gain - gain * 2;
        s32 i;

        if (mode == 0) {
            Racer_AddDCounter(RaceManager_GetRacer(self->raceManager, source), amount, VIEW(self)->currentMagic);
            result = 1;
            self->affected[source] = 1;
        } else if (mode == 1) {
            Racer_AddDCounter(RaceManager_GetRacer(self->raceManager, target), amount, VIEW(self)->currentMagic);
            result = 1;
            self->affected[target] = 1;
        } else if (mode == 2) {
            racerCount = self->raceManager->racerCount;

            for (i = 0; i < racerCount; i++) {
                if (i != source) {
                    Racer *racer = RaceManager_GetRacer(self->raceManager, i);

                    if (Racer_CanBeTargeted(racer)) {
                        Racer_AddDCounter(racer, amount, -1);
                        result = 1;
                        self->affected[i] = 1;
                    }
                }
            }
        }
        break;
    }
    /* The D-Gauge fills faster, by twice the value. */
    case 10: {
        s16 change = RacerDuel_CalcEffectValue(self, value, valueKind, source, target) * 2;
        Racer *racer;
        s32 id;
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, change, valueKind, time);
        raised[raisedCount++] = racer->index;
        break;
    }
    /* The D-Gauge fills more slowly, by twice the value. */
    case 11: {
        s16 change = -RacerDuel_CalcEffectValue(self, value, valueKind, source, target) * 2;
        s32 id = 0;
        Racer *racer;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, change, valueKind, time);
        lowered[loweredCount++] = racer->index;
        break;
    }
    /* Boost; the value is its level plus 1. */
    case 12: {
        Racer *racer;
        s32 id;
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, value, valueKind, time);
        raised[raisedCount++] = racer->index;
        break;
    }
    /* Slows the bike down as after a loss of 3000 life points. */
    case 13: {
        Racer *racer;

        if (mode == 0) {
            racer = self->racer;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplySlowdown(racer, 3000);
        break;
    }
    /* The brakes do not work. */
    case 14: {
        Racer *racer;
        s32 id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, 0, valueKind, time);
        break;
    }
    /* Flag 0x200000: set cards cannot be destroyed. */
    case 15:
        self->flags |= 0x200000;
        result = 1;
        self->affected[self->racerIndex] = 1;
        AddEffect(self, self->effectId, type, value, valueKind, time);
        break;
    /* Destroys random set traps: 0 the source, 1 the target, 2 all racers but the source. */
    case 16: {
        count = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);

        if (mode == 0) {
            if (Racer_DestroyRandomTrap(RaceManager_GetRacer(self->raceManager, source), count, VIEW(self)->applyingMagic)) {
                result = 1;
                self->affected[source] = 1;
            }
        } else if (mode == 1) {
            if (Racer_DestroyRandomTrap(RaceManager_GetRacer(self->raceManager, target), count, VIEW(self)->applyingMagic)) {
                result = 1;
                self->affected[target] = 1;
            }
        } else if (mode == 2) {
            racerCount = self->raceManager->racerCount;

            for (i = 0; i < racerCount; i++) {
                if (i != source) {
                    Racer *racer;
                    racer = RaceManager_GetRacer(self->raceManager, i);

                    if (Racer_CanBeTargeted(racer) && Racer_DestroyRandomTrap(racer, count, VIEW(self)->applyingMagic)) {
                        result = 1;
                        self->affected[i] = 1;
                    }
                }
            }
        } else {
            if (Racer_DestroyRandomTrap(RaceManager_GetRacer(self->raceManager, target), count, VIEW(self)->applyingMagic)) {
                result = 1;
                self->affected[target] = 1;
            }
        }
        break;
    }
    /* Takes every card 23 left in the deck into the hand, until it is full (6). lastCount is their number. The place
     * in the deck is filled with the next card. */
    case 17:
        VIEW(self)->lastCount = 0;
        if (mode == 0) {
            s32 i;

            for (i = self->deckPos; i < self->deckCount; i++) {
                if (self->handCount >= 6) {
                    break;
                }
                if (self->deck[i] == 23) {
                    RacerDuel_AddHandCard(self, self->deck[i], 0);
                    result = 1;
                    self->affected[self->racerIndex] = 1;
                    self->deck[i] = self->deck[self->deckPos];
                    self->deck[self->deckPos] = 23;
                    self->deckPos++;
                    VIEW(self)->lastCount++;
                }
            }
        }
        break;
    /* The same for card 10, but only the first one. */
    case 18:
        VIEW(self)->lastCount = 0;
        if (mode == 0) {
            s32 i;

            for (i = self->deckPos; i < self->deckCount; i++) {
                if (self->handCount >= 6) {
                    break;
                }
                if (self->deck[i] == 10) {
                    RacerDuel_AddHandCard(self, self->deck[i], 0);
                    result = 1;
                    self->affected[self->racerIndex] = 1;
                    self->deck[i] = self->deck[self->deckPos];
                    self->deck[self->deckPos] = 10;
                    self->deckPos++;
                    VIEW(self)->lastCount++;
                    break;
                }
            }
        }
        break;
    /* Draws cards. A negative value looks for a certain card in the deck instead. */
    case 19: {
        s32 count = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        Racer *racer = self->racer;
        s32 i;
        s16 racerNo = self->racerIndex;

        if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            racerNo = target;
        }
        if (count < 0) {
            s32 kind;
            s32 filter;

            /* -1 a Dragon, -2 a monster of type 1, -3 a monster, -4 a magic card, -5 a trap, -6 a Synchro
             * monster. kind is the field of the card that is compared: 0 kind of card, 1 kind of monster,
             * 2 type of monster. */
            switch (count) {
            case -1:
                kind = 2;
                filter = 0;
                break;
            case -2:
                kind = 2;
                filter = 1;
                break;
            case -3:
                kind = 0;
                filter = 0;
                break;
            case -4:
                kind = 0;
                filter = 1;
                break;
            case -5:
                kind = 0;
                filter = 2;
                break;
            case -6:
                kind = 1;
                filter = 3;
                break;
            }
            if (Racer_SearchDeck(racer, kind, filter)) {
                result = 1;
            }
        } else {
            for (i = 0; i < count; i++) {
                if (Racer_DrawCard(racer, 0, 0, 0)) {
                    result = 1;
                    self->affected[racerNo] = 1;
                }
            }
        }
        break;
    }
    /* The field monster goes back to the deck. The test looks at the monster of this racer even if the target is
     * meant. */
    case 20: {
        Racer *racer = self->racer;
        s16 racerNo = self->racerIndex;

        if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            racerNo = target;
        }
        if (self->fieldMonster >= 0) {
            result = 1;
            self->affected[racerNo] = 1;
        }
        Racer_ReturnMonsterToDeck(racer);
        break;
    }
    /* Barrier: the field monster cannot attack. The same test as in case 20. */
    case 21: {
        Racer *racer = self->racer;
        s32 id = self->effectId;
        s16 racerNo = self->racerIndex;

        if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            racerNo = target;
            id = 0;
        }
        if (self->fieldMonster >= 0) {
            result = 1;
            self->affected[racerNo] = 1;
        }
        Racer_ApplyStatus(racer, id, type, 0, valueKind, time);
        break;
    }
    /* Summons a random monster from the hand: value 0 any, -1 a Dragon, -6 a Synchro monster. */
    case 22:
        if (RacerDuel_SummonFromHand(self, value)) {
            result = 1;
            self->affected[self->racerIndex] = 1;
        }
        break;
    /* Attacks cost nothing. */
    case 23: {
        Racer *racer = self->racer;
        s32 id = self->effectId;
        s16 racerNo = self->racerIndex;

        if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            racerNo = target;
            id = 0;
        }
        result = 1;
        self->affected[racerNo] = 1;
        Racer_ApplyStatus(racer, id, type, 0, valueKind, time);
        break;
    }
    /* Flag 0x100000: the next hit is stopped. Time -4 = until the next hit. */
    case 24:
        self->flags |= 0x100000;
        result = 1;
        self->affected[self->racerIndex] = 1;
        AddEffect(self, self->effectId, type, value, valueKind, -4);
        break;
    /* The same as 24, but the monster can do it only once (flag 0x1D8). */
    case 25:
        if (RaceMonster_IsFlag1D8Clear(self->monster)) {
            self->flags |= 0x100000;
            result = 1;
            self->affected[self->racerIndex] = 1;
            AddEffect(self, self->effectId, type, value, valueKind, -4);
            RaceMonster_SetFlag1D8(self->monster);
        }
        break;
    /* More attack for the field monster, if there is one. */
    case 26: {
        s16 change = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        s32 id = 0;
        s16 racerNo = self->racerIndex;
        Racer *racer;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            racerNo = target;
        }
        if (Racer_GetDuel(racer)->fieldMonster >= 0) {
            self->affected[racerNo] = 1;
            result = 1;
            Racer_ApplyStatus(racer, id, type, change, valueKind, time);
            raised[raisedCount++] = racer->index;
        }
        break;
    }
    /* Less attack for the field monster. */
    case 27: {
        s16 change = -RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        s16 racerNo = self->racerIndex;
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            racerNo = target;
        }
        if (Racer_GetDuel(racer)->fieldMonster >= 0) {
            self->affected[racerNo] = 1;
            result = 1;
            Racer_ApplyStatus(racer, id, type, change, valueKind, time);
            lowered[loweredCount++] = racer->index;
        }
        break;
    }
    /* More defense for the field monster. */
    case 28: {
        s16 change;
        Racer *racer;
        change = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        id = 0;
        racerNo = self->racerIndex;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            racerNo = target;
        }
        if (Racer_GetDuel(racer)->fieldMonster >= 0) {
            self->affected[racerNo] = 1;
            result = 1;
            Racer_ApplyStatus(racer, id, type, change, valueKind, time);
            raised[raisedCount++] = racer->index;
        }
        break;
    }
    /* Less defense for the field monster. */
    case 29: {
        s16 change;
        Racer *racer;

        change = -RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        racerNo = self->racerIndex;
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            racerNo = target;
        }
        if (Racer_GetDuel(racer)->fieldMonster >= 0) {
            self->affected[racerNo] = 1;
            result = 1;
            Racer_ApplyStatus(racer, id, type, change, valueKind, time);
            lowered[loweredCount++] = racer->index;
        }
        break;
    }
    /* Higher top speed. */
    case 30: {
        s16 change;
        Racer *racer;
        s32 id;
        change = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, change, valueKind, time);
        raised[raisedCount++] = racer->index;
        break;
    }
    /* Lower top speed. */
    case 31: {
        s16 change = -RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        Racer *racer;
        s32 id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, change, valueKind, time);
        lowered[loweredCount++] = racer->index;
        break;
    }
    /* Better handling. */
    case 32: {
        s16 change = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        Racer *racer;
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, change, valueKind, time);
        raised[raisedCount++] = racer->index;
        break;
    }
    /* Worse handling. */
    case 33: {
        s16 change;
        Racer *racer;
        s32 id;
        change = -RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, change, valueKind, time);
        lowered[loweredCount++] = racer->index;
        break;
    }
    /* Better acceleration. */
    case 34: {
        s16 change = RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        Racer *racer;
        s32 id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, change, valueKind, time);
        raised[raisedCount++] = racer->index;
        break;
    }
    /* Worse acceleration. */
    case 35: {
        s16 change = -RacerDuel_CalcEffectValue(self, value, valueKind, source, target);
        Racer *racer;
        s32 id;
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, change, valueKind, time);
        lowered[loweredCount++] = racer->index;
        break;
    }
    /* Black fog around this racer (flag 0x10000000, message 5). Several can overlap, so they are counted. */
    case 36: {
        s32 id = self->effectId;

        self->flags |= 0x10000000;
        self->effect36Count++;
        ShowMessage(self, 5);
        Racer_ApplyStatus(self->racer, id, type, 0, valueKind, time);
        result = 1;
        self->affected[self->racerIndex] = 1;
        break;
    }
    /* Discards random monster cards (kind 0) of the source (0) or the target. */
    case 37: {
        s16 racerNo;
        Racer *racer;
        racerNo = target;

        if (mode == 0) {
            racerNo = source;
        }
        racer = RaceManager_GetRacer(self->raceManager, racerNo);
        if (Racer_DiscardRandomHand(racer, 0, RacerDuel_CalcEffectValue(self, value, valueKind, source, target))) {
            result = 1;
            self->affected[racerNo] = 1;
        }
        break;
    }
    /* Discards random magic cards (kind 1). */
    case 38: {
        s16 racerNo = target;
        Racer *racer;
        s32 i;

        if (mode == 0) {
            racerNo = source;
        }
        racer = RaceManager_GetRacer(self->raceManager, racerNo);
        if (Racer_DiscardRandomHand(racer, 1, RacerDuel_CalcEffectValue(self, value, valueKind, source, target))) {
            result = 1;
            self->affected[racerNo] = 1;
        }
        break;
    }
    /* Puts the whole hand back into the deck; as many new cards are drawn later. */
    case 39:
        if (mode == 0) {
            DiscardHand(self);
            result = 1;
            self->affected[self->racerIndex] = 1;
        }
        break;
    /* The hand cannot be used. */
    case 40: {
        s32 id;
        Racer *racer;
        id = 0;

        if (mode == 0) {
            racer = self->racer;
            id = self->effectId;
            self->affected[self->racerIndex] = 1;
        } else if (mode == 1) {
            racer = RaceManager_GetRacer(self->raceManager, target);
            self->affected[target] = 1;
        }
        result = 1;
        Racer_ApplyStatus(racer, id, type, 0, valueKind, time);
        break;
    }
    /* Discards random cards of any kind (3). */
    case 41: {
        s16 racerNo = target;
        Racer *racer;

        if (mode == 0) {
            racerNo = source;
        }
        racer = RaceManager_GetRacer(self->raceManager, racerNo);
        if (Racer_DiscardRandomHand(racer, 3, RacerDuel_CalcEffectValue(self, value, valueKind, source, target))) {
            result = 1;
            self->affected[racerNo] = 1;
        }
        break;
    }
    /* Ends all effects of this racer that run on a timer. */
    case 42:
        result = RemoveTimedEffects(self);
        if (result) {
            self->affected[self->racerIndex] = 1;
        }
        break;
    /* Flag 0x40000: a magic card also works on the racer who played it. Time -3 = only for this one card. */
    case 43:
        self->flags |= 0x40000;
        result = 1;
        self->affected[self->racerIndex] = 1;
        AddEffect(self, self->effectId, type, value, valueKind, -3);
        break;
    /* Flag 0x400000: a magic card is negated. Time -3 = only for this one card. */
    case 44:
        self->flags |= 0x400000;
        result = 1;
        self->affected[self->racerIndex] = 1;
        AddEffect(self, self->effectId, type, value, valueKind, -3);
        break;
    /* Flag 0x2000000: this racer cannot be hit. */
    case 45:
        self->flags |= 0x2000000;
        result = 1;
        self->affected[self->racerIndex] = 1;
        AddEffect(self, self->effectId, type, value, valueKind, time);
        break;
    /* Destroys the own field monster. */
    case 47:
        if (self->fieldMonster >= 0) {
            result = 1;
            self->affected[self->racerIndex] = 1;
        }
        RaceMonster_RequestDestroy(self->monster);
        break;
    /* Changes the number of points needed for a Destiny Draw. */
    case 48:
        self->effect48Value = value;
        result = 1;
        self->affected[self->racerIndex] = 1;
        AddEffect(self, self->effectId, type, value, valueKind, time);
        break;
    /* Extra cards for each draw. */
    case 49:
        self->effect49Value = value;
        result = 1;
        self->affected[self->racerIndex] = 1;
        AddEffect(self, self->effectId, type, value, valueKind, time);
        break;
    /* Nothing to do. */
    case 46:
        break;
    }
    /* Tell the display whose status went up (9) and whose went down (10). */
    {
        s32 i;

        for (i = 0; i < raisedCount; i++) {
            RaceManager_SetHudStatusFlag14C(self->raceManager, raised[i], 9);
        }
    }
    {
        s32 i;

        for (i = 0; i < loweredCount; i++) {
            RaceManager_SetHudStatusFlag14C(self->raceManager, lowered[i], 10);
        }
    }
    return result;
}
#endif

/* 800376DC size 0x18 proven: increments 13C */
s32 RacerDuel_NewEffectId(RacerDuel *self) {
    s32 temp_r4;

    temp_r4 = self->nextEffectId;
    self->effectId = temp_r4;
    self->nextEffectId = temp_r4 + 1;
    return temp_r4;
}

/* 800376F4 size 0x80 proven: scans 20 slots */
/* Ends all running effects that were started under this id, which means by the same card. */
void RacerDuel_RemoveEffectsById(RacerDuel *self, u32 effectId) {
    RacerDuel *walk;
    s32 slot;

    slot = 0;
    /* The pointer moves on by 0xC bytes per round, so effects[0] is always the next of the 20 effects. */
    walk = self;
    do {
        if (((s16) walk->effects[0].type != 0) && (effectId == (u32) walk->effects[0].id)) {
            RacerDuel_RemoveEffect(self, slot);
        }
        slot += 1;
        walk = (RacerDuel *)((s8 *)walk + 0xC);
    } while (slot < 0x14);
}

/* 80037774 size 0x24 tested: byte 27D[index], set for racers changed by an effect | live: index 3 set by hand: only 3 returned 1 */
u8 RacerDuel_IsAffected(RacerDuel *self, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= 8)) {
        return 0U;
    }
    return self->affected[arg1];
}

/* 80037798 size 0x48 proven: appends to log arrays, limit 10 */
void RacerDuel_AddLog(RacerDuel *self, s16 arg1, s16 arg2, s32 arg3) {
    s16 temp_r0;

    temp_r0 = self->logCount;
    if (temp_r0 < 0xA) {
        self->logCards[temp_r0] = arg1;
        self->logSources[self->logCount] = arg2;
        self->logTypes[self->logCount] = arg3;
        self->logCount += 1;
    }
}

/* 800377E0 size 0x3C proven: queues into 3F0[4], shown by UpdateMessageHud */
/* Asks for a message on the player's display. It is put in the first of four free places; with all four in use
 * it is lost. */
void RacerDuel_ShowMessage(RacerDuel *self, s32 message) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->showMessages[i] == -1) {
            self->showMessages[i] = message;
            break;
        }
    }
}

/* 8003781C size 0x3C proven: queues into 400[4] */
/* Asks for a message to be removed from the player's display. It is put in the first of four free places; with
 * all four in use it is lost. */
void RacerDuel_HideMessage(RacerDuel *self, s32 message) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->hideMessages[i] == -1) {
            self->hideMessages[i] = message;
            break;
        }
    }
}

/* 80037858 size 0x90 proven: records the card, no field monster, dCounter 0 */
/* Called when the field monster of this racer has been destroyed. The card goes to the used cards, the field is
 * empty again, and all counters are lost. */
void RacerDuel_OnMonsterDestroyed(RacerDuel *self) {
    s16 card = self->fieldMonster;

    if (self->usedCount >= 0 && self->usedCount < 25) {
        self->usedCards[self->usedCount++] = card;
    }
    self->fieldMonster = -1;
    self->statMonstersLost++;
    self->dCounter = 0;
    /* unk290 is set while a magic card that this racer played himself works on him; then the line is not spoken. */
    if (self->raceManager->soundEnabled && self->racer->soundEnabled && !self->unk290[0]) {
        RaceVoice_Request(self->telop, self->racerIndex, 13, 0);
    }
}

/* 800378E8 size 0x1C tested: life points 4000 after being down | live: LP 700 to 4000, down flags cleared */
void RacerDuel_Revive(RacerDuel *self) {
    self->lifePoints = 0xFA0;
    self->flags &= ~0x1007;
}

/* 80037904 size 0x10 tested: flags 0x1007 when down | live: flags 1007 set, hand unusable */
void RacerDuel_SetDownFlags(RacerDuel *self) {
    self->flags |= 0x1007;
}

/* 80037914 size 0x20 proven: deckPos >= deckCount */
s32 RacerDuel_HasDeckCards(RacerDuel *self) {
    return self->deckPos < self->deckCount;
}

/* 80037934 size 0x90 tested: cursor, busy flags, state and playable bit | live: 1 normally, 0 when down and with effect 40 (hand dark) */
/* Returns 1 when the card at the hand cursor can be played now. */
s32 RacerDuel_CanUseSelected(RacerDuel *self) {
    s32 slot = self->handCursor;

    if (slot < 0 || slot >= 6) {
        return 0;
    }
    /* Flag 1: the field monster is busy. Flag 0x1000000: the hand cannot be used (effect 40). */
    if ((self->flags & 1) || (self->flags & 0x1000000)) {
        return 0;
    }
    /* Another card has been chosen already. */
    if (self->busyCard >= 0) {
        return 0;
    }
    if (slot >= 0) {
        /* The card is moving in or out. */
        if (self->handState[slot] != 0) {
            return 0;
        }
        /* Bit 0 = this card cannot be played (cost or condition). */
        if (self->handFlags[slot] & 1) {
            return 0;
        }
    }
    return 1;
}

/* 800379C4 size 0x78 tested: same for a given slot | live: 1 normally, 0 when down and with effect 40 (hand dark) */
/* Returns 1 when the hand card at this place can be played now. A negative slot tests only the general
 * conditions. */
s32 RacerDuel_CanUseHandCard(RacerDuel *self, s32 slot) {
    /* Flag 1: the field monster is busy. Flag 0x1000000: the hand cannot be used (effect 40). */
    if ((self->flags & 1) || (self->flags & 0x1000000)) {
        return 0;
    }
    if (self->busyCard >= 0) {
        return 0;
    }
    if (slot >= 0) {
        if (self->handState[slot] != 0) {
            return 0;
        }
        /* Bit 0 = this card cannot be played (cost or condition). */
        if (self->handFlags[slot] & 1) {
            return 0;
        }
    }
    return 1;
}

/* 80037A3C size 0x1C proven: handCount >= 6 */
/* Returns 1 when the hand holds six cards. */
s32 RacerDuel_IsHandFull(RacerDuel *self) {
    return self->handCount >= 6;
}

/* 80037A58 size 0x10 tested: inverted flag 4 | live: 0 without monster or with Nightmare's Steelcage, 1 with a ready monster ("Attack ON" shown) */
s32 RacerDuel_CanAttack(RacerDuel *self) {
    return (((u32) self->flags >> 2U) & 1) ^ 1;
}

/* 80037A68 size 0x10 proven: fieldMonster >= 0 */
s32 RacerDuel_HasFieldMonster(RacerDuel *self) {
    return ((u32) self->fieldMonster >> 0x1FU) ^ 1;
}

/* 80037A78 size 0xC tested: flag set by effect 45 | live: only the effect of that number (45 invincible, 36 fog, 14 no brakes, 26/27 ATK up/down) makes it 1 */
s32 RacerDuel_HasEffect45(RacerDuel *self) {
    return ((u32) self->flags >> 0x19U) & 1;
}

/* 80037A84 size 0xC tested: flag set by effect 36 | live: only the effect of that number (45 invincible, 36 fog, 14 no brakes, 26/27 ATK up/down) makes it 1 */
s32 RacerDuel_HasEffect36(RacerDuel *self) {
    return ((u32) self->flags >> 0x1CU) & 1;
}

/* 80037A90 size 0x4C tested: any active effect of one id group | live: good effects (10 26 30) / bad effects (11 14 21 27 31 33 36) only */
/* Returns 1 when at least one helpful effect is running on this racer. */
s32 RacerDuel_HasGoodEffect(RacerDuel *self) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < 20; i++) {
        switch (self->effects[i].type) {
        case 10: /* gauge rate up */
        case 26: /* monster values up */
        case 28:
        case 30: /* speed level up */
        case 32: /* handling level up */
        case 34: /* acceleration level up */
            result = 1;
            break;
        }
    }
    return result;
}

/* 80037ADC size 0x4C tested: any active effect of the other id group | live: good effects (10 26 30) / bad effects (11 14 21 27 31 33 36) only */
/* Returns 1 when at least one harmful effect is running on this racer. */
s32 RacerDuel_HasBadEffect(RacerDuel *self) {
    s32 result = 0;
    s32 i;

    for (i = 0; i < 20; i++) {
        switch (self->effects[i].type) {
        case 11: /* gauge rate down */
        case 14: /* brake input ignored */
        /* 21: the monster cannot attack. */
        case 21:
        case 27: /* monster values down */
        case 29:
        case 31: /* speed level down */
        case 33: /* handling level down */
        case 35: /* acceleration level down */
        /* 36: black fog. */
        case 36:
            result = 1;
            break;
        }
    }
    return result;
}

/* 80037B28 size 0x28 tested: fields 236 or 23A not zero | live: 1 only with effects 6 and 7 (cost changes) */
s32 RacerDuel_HasCostModifier(RacerDuel *self) {
    if (((s16) self->effect6Value != 0) || ((s16) self->costModifierA != 0)) {
        return 1;
    }
    return 0;
}

/* 80037B50 size 0xC0 tested: active effect 14 (racer flag 0x40000) | live: only the effect of that number (45 invincible, 36 fog, 14 no brakes, 26/27 ATK up/down) makes it 1 */
/* Returns 1 while effect 14 is running: the brakes do not work. */
s32 RacerDuel_HasEffect14(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 14 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}

/* 80037C10 size 0xC0 tested: active effect 30 (speed level +) | live: effect 30 / 31 only (top speed level 5 / 3) */
/* Returns 1 while an effect raises the speed level. */
s32 RacerDuel_HasSpeedUp(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 30 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}

/* 80037CD0 size 0xC0 tested: active effect 31 (speed level -) | live: effect 30 / 31 only (top speed level 5 / 3) */
/* Returns 1 while an effect lowers the speed level. */
s32 RacerDuel_HasSpeedDown(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 31 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}

/* 80037D90 size 0xC0 tested: active effect 10 (gauge rate +) | live: effect 10 / 11 only (gauge rate +5 / -5) */
/* Returns 1 while an effect makes the D-Gauge fill faster. */
s32 RacerDuel_HasGaugeRateUp(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 10 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}

/* 80037E50 size 0xC0 tested: active effect 11 (gauge rate -) | live: effect 10 / 11 only (gauge rate +5 / -5) */
/* Returns 1 while an effect makes the D-Gauge fill more slowly. */
s32 RacerDuel_HasGaugeRateDown(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 11 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}

/* 80037F10 size 0xC0 tested: active effect 26 (monster value + through 8006EA00) | live: only the effect of that number (45 invincible, 36 fog, 14 no brakes, 26/27 ATK up/down) makes it 1 */
/* Returns 1 while effect 26 is running: attack of the monster raised. */
s32 RacerDuel_HasEffect26(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 26 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}

/* 80037FD0 size 0xC0 tested: active effect 27 (monster value -) | live: only the effect of that number (45 invincible, 36 fog, 14 no brakes, 26/27 ATK up/down) makes it 1 */
/* Returns 1 while effect 27 is running: attack of the monster lowered. */
s32 RacerDuel_HasEffect27(RacerDuel *self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->effects[i].type == 27 && self->effects[i].time > 0) {
            return 1;
        }
    }
    return 0;
}

/* 80038090 size 0x18 proven: 122 and optional change mark 2F8 */
void RacerDuel_SetLifePoints(RacerDuel *self, s16 arg1, s32 arg2) {
    self->lifePoints = arg1;
    if (arg2 != 0) {
        self->lifeChanged = 1;
    }
}

/* 800380A8 size 0x68 likely: database lookup of the pending card | live: ran only where expected */
s16 RacerDuel_GetPendingMagicType(RacerDuel *self) {
    s16 temp_r4;
    s32 temp_r3;

    temp_r4 = self->pendingCard;
    if (temp_r4 < 0) {
        return -1;
    }
    temp_r3 = CardInfo_GetCard(gCardInfo, (s32) temp_r4);
    if ((temp_r3 == 0) || ((u16) M2C_FIELD(temp_r3, u16 *, 2) != 1)) {
        return -1;
    }
    return M2C_FIELD(CardInfo_GetMagic(gCardInfo, (s32) M2C_FIELD(temp_r3, u16 *, 4)), s16 *, 4);
}

/* 80038110 size 0x2C proven: 88[index] */
s16 RacerDuel_GetHandCard(RacerDuel *self, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= (s16) self->handCount)) {
        return -1;
    }
    return self->hand[arg1];
}

/* 8003813C size 0x64 proven: 0 monster, 1 magic, 2 trap */
u16 RacerDuel_GetHandCardType(RacerDuel *self, s32 arg1) {
    s32 temp_r3;

    if ((arg1 < 0) || (arg1 >= (s16) self->handCount)) {
        return 3U;
    }
    temp_r3 = CardInfo_GetCard(gCardInfo, (s32) self->hand[arg1]);
    if (temp_r3 != 0) {
        return M2C_FIELD(temp_r3, u16 *, 2);
    }
    return 3U;
}

/* 800381A0 size 0x2C proven: CC[index] */
s16 RacerDuel_GetSetCard(RacerDuel *self, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= (s16) self->setCount)) {
        return -1;
    }
    return self->setCards[arg1];
}

/* 800381CC size 0x24 proven: 0 without a field monster */
s16 RacerDuel_GetMonsterAttack(RacerDuel *self) {
    if ((s16) self->fieldMonster >= 0) {
        return (s16) M2C_FIELD(self->monster, s32 *, 0x1A4);
    }
    return 0;
}

/* 800381F0 size 0xC proven: negates and calls AddLifePoints */
void RacerDuel_AddLifeNeg(RacerDuel *self, s16 arg1) {
    RacerDuel_AddLifePoints(self, (s32) (s16) -arg1);
}

/* 800381FC size 0x84 proven: field monster damage plus sound */
/* Damages the field monster. Returns 1 when there was a monster to hit. */
s32 RacerDuel_DamageMonster(RacerDuel *self, s32 damage) {
    s32 result = 0;

    if (self->fieldMonster >= 0) {
        if (RaceMonster_ReduceLife(self->monster, damage)) {
            if (self->raceManager->soundEnabled && self->racer->soundEnabled) {
                /* Voice kind 11: monster damaged. */
                RaceVoice_Request(self->telop, self->racerIndex, 11, 0);
            }
        }
        result = 1;
    }
    return result;
}
