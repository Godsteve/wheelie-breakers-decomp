extern s16 s_handCardStateTimes[];
void RaceManager_SetHudHandFlag(RaceManager *manager, s32 racerIndex, s32 slot, s32 enable);

/* Starts taking a card out of the hand. reason: 0 played, 1 thrown away, 2 destroyed by an effect, 3 set as a
 * trap. The card really leaves when its timer has run out. */
void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason) {
    self->handFlags[slot] |= 0x10000;
    switch (reason) {
    /* Every reason has its own state and timer. Flag 0x4000 = a card is leaving the hand. */
    case 0:
        self->handState[slot] = 2;
        self->handTimer[slot] = s_handCardStateTimes[2];
        self->handFlags[slot] &= ~0x20000;
        self->flags |= 0x4000;
        break;
    case 1:
        self->handState[slot] = 3;
        self->handTimer[slot] = s_handCardStateTimes[3];
        self->handFlags[slot] &= ~0x20000;
        self->flags |= 0x4000;
        break;
    case 2:
        self->handState[slot] = 4;
        self->handTimer[slot] = s_handCardStateTimes[4];
        self->handFlags[slot] &= ~0x20000;
        self->flags |= 0x4000;
        RaceManager_SetHudHandFlag(self->raceManager, self->racerIndex, slot, 1);
        break;
    case 3:
        self->handState[slot] = 6;
        self->handTimer[slot] = s_handCardStateTimes[6];
        self->handFlags[slot] &= ~0x20000;
        self->flags |= 0x4000;
        break;
    }
}
