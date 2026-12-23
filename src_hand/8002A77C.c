#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
Racer *RaceManager_GetRacer(RaceManager *self, s32 index);
Racer *RaceManager_GetRacerByRank(RaceManager *self, s32 rank);
s32 RacerDuel_CanBeTargeted(RacerDuel *self);

static inline s32 CanBeTargeted(Racer *racer) {
    if (racer->flags & 0x100) {
        return 0;
    }
    return RacerDuel_CanBeTargeted(racer->duel);
}

/* fills targets with the indices of the racers that a card affects, unused entries with -1 */
void Racer_CollectTargets(Racer *self, s16 targets[8], u32 range) {
    s32 count = 0;
    s32 racerCount;
    s32 i;
    Racer *racer;

    switch (range) {
    case 0:
        targets[count++] = self->index;
        break;
    case 1:
        racerCount = self->raceManager->racerCount;
        for (i = 0; i < racerCount; i++) {
            racer = RaceManager_GetRacer(self->raceManager, i);
            if (CanBeTargeted(racer)) {
                targets[count++] = racer->index;
            }
        }
        break;
    case 2:
        for (i = self->rank - 1; i >= 0; i--) {
            racer = RaceManager_GetRacerByRank(self->raceManager, i);
            if (racer != NULL && CanBeTargeted(racer)) {
                targets[count++] = racer->index;
            }
        }
        break;
    case 3:
        for (i = self->rank - 1; i >= 0; i--) {
            racer = RaceManager_GetRacerByRank(self->raceManager, i);
            if (racer != NULL && CanBeTargeted(racer)) {
                targets[count++] = racer->index;
                break;
            }
        }
        break;
    case 4:
        racerCount = self->raceManager->racerCount;
        for (i = self->rank + 1; i < racerCount; i++) {
            racer = RaceManager_GetRacerByRank(self->raceManager, i);
            if (racer != NULL && CanBeTargeted(racer)) {
                targets[count++] = racer->index;
                break;
            }
        }
        break;
    case 5:
        racerCount = self->raceManager->racerCount;
        for (i = 0; i < racerCount; i++) {
            racer = RaceManager_GetRacer(self->raceManager, i);
            if (CanBeTargeted(racer)) {
                if ((s16)racer->index != self->index) {
                    targets[count++] = racer->index;
                }
            }
        }
        break;
    case 6:
        for (i = self->rank - 1; i >= 0; i--) {
            racer = RaceManager_GetRacerByRank(self->raceManager, i);
            if (racer != NULL && CanBeTargeted(racer)) {
                targets[count++] = racer->index;
                if (count >= 2) {
                    break;
                }
            }
        }
        break;
    case 7:
        targets[count++] = self->index;
        break;
    case 8:
        racer = RaceManager_GetRacerByRank(self->raceManager, 0);
        if (racer != NULL && CanBeTargeted(racer)) {
            targets[count++] = racer->index;
        }
        break;
    }
    for (; count < 8; count++) {
        targets[count] = -1;
    }
}
