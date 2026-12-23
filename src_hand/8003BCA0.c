extern s16 s_setCardStateTimes[];
void RaceManager_SetHudSetCardFlag(RaceManager *self, s32 racerNo, s32 slot, s32 flag);

/* starts the close animation of a set card; reason 0 used, 1 destroyed, 2 returned */
void RacerDuel_RemoveSetCard(RacerDuel *self, s32 slot, s32 reason) {
    if (slot < 0 || slot >= 3) {
        return;
    }
    self->setFlags[slot] |= 0x10000;
    switch (reason) {
    case 0:
        self->setState[slot] = 2;
        self->setTimer[slot] = s_setCardStateTimes[2];
        break;
    case 1:
        if (self->flags & 0x200000) {
            self->setState[slot] = 5;
            self->setTimer[slot] = s_setCardStateTimes[5];
        } else {
            self->setState[slot] = 4;
            self->setTimer[slot] = s_setCardStateTimes[4];
            RaceManager_SetHudSetCardFlag(self->raceManager, self->racerIndex, slot, 1);
        }
        break;
    case 2:
        if (self->flags & 0x200000) {
            self->setState[slot] = 5;
            self->setTimer[slot] = s_setCardStateTimes[5];
        } else {
            self->setState[slot] = 3;
            self->setTimer[slot] = s_setCardStateTimes[3];
            RaceManager_SetHudSetCardFlag(self->raceManager, self->racerIndex, slot, 1);
        }
        break;
    }
}
