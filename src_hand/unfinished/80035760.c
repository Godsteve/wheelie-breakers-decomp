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
