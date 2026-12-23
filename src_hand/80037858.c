s32 RaceVoice_Request(void *telop, s16 racerIndex, s16 voice, u8 front);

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
