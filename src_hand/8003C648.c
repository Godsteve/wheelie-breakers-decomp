typedef struct MonsterView { u8 unk0[0x1A4]; s32 attackCount; } MonsterView;
Racer *RaceManager_GetRacer(RaceManager *manager, s32 index);
s16 Racer_GetDCounter(Racer *racer);
s16 Racer_GetLifePoints(Racer *racer);
s16 Racer_GetMonsterAttack(Racer *racer);
s16 RaceMonster_GetCardLevel(void *monster);
RacerDuel *Racer_GetDuel(Racer *racer);

/* Works out the value of a card effect. kind says what value is multiplied with or replaced by; target and
 * source are racer numbers. */
s32 RacerDuel_CalcEffectValue(RacerDuel *self, s32 value, s32 kind, s32 target, s32 source) {
    Racer *racer;
    s32 lifePoints;
    s32 count;

    switch (kind) {
    /* 0 and 2: the value as it is on the card. */
    case 0:
    case 2:
        break;
    /* 1: times the attack count of the own monster. */
    case 1:
        if (self->fieldMonster >= 0) {
            value *= ((MonsterView *)self->monster)->attackCount;
        } else {
            value = 0;
        }
        break;
    /* 3: times the counters of the target. */
    case 3:
        value *= Racer_GetDCounter(RaceManager_GetRacer(self->raceManager, target));
        break;
    /* 4: value percent of the target's life points. */
    case 4:
        lifePoints = Racer_GetLifePoints(RaceManager_GetRacer(self->raceManager, target));
        value = lifePoints * value / 100;
        break;
    /* 5: value percent of the attack of the target's monster. */
    case 5:
        value = value * Racer_GetMonsterAttack(RaceManager_GetRacer(self->raceManager, target)) / 100;
        break;
    /* 6: times the level of the own monster. */
    case 6:
        if (self->fieldMonster >= 0) {
            value *= RaceMonster_GetCardLevel(self->monster);
        } else {
            value = 0;
        }
        break;
    /* 7: value percent of the first value of the event, for example the damage. */
    case 7:
        if (self->eventData != NULL) {
            value = self->eventData[0] * value / 100;
        } else {
            value = 0;
        }
        break;
    /* 8: event value divided by value. */
    case 8:
        value = self->eventValue / value;
        break;
    /* 9: the last value worked out by the source racer. */
    case 9:
        value = Racer_GetDuel(RaceManager_GetRacer(self->raceManager, source))->lastValue;
        break;
    /* 10: times the counters this racer has more than the source racer, at least 0. */
    case 10:
        racer = RaceManager_GetRacer(self->raceManager, source);
        if (racer != NULL) {
            value *= self->dCounter - Racer_GetDCounter(racer);
            if (value < 0) {
                value = 0;
            }
        } else {
            value = 0;
        }
        break;
    /* 11: times the last count. */
    case 11:
        count = self->lastCount;
        count *= value;
        value = count;
        break;
    /* 12: this racer's own last value. */
    case 12:
        value = self->lastValue;
        break;
    }
    return value;
}
