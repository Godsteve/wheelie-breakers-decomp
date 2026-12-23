/* Clears all voice requests, queued lines and handles of the 8 riders and of the announcer. */
void RaceVoice_Reset(RaceVoice *self) {
    s32 rider;
    s32 i;

    for (rider = 0; rider < 8; rider++) {
        self->request[rider] = 0;
        self->handle[rider] = NULL;
        self->requestTicket[rider] = 0;
        self->playTicket[rider] = 0;
        for (i = 0; i < 4; i++) {
            self->nextId[rider][i] = 0;
            self->nextFront[rider][i] = 0;
            self->unk138[rider][i] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        self->naviIds[i] = 0;
    }
    self->naviHandle = NULL;
    self->preparedHandle = NULL;
    self->prepared = 0;
    self->naviRequest = 0;
    self->naviArg0 = 0;
    /* Every request gets a ticket number, starting at 1. */
    self->nextTicket = 1;
    self->frontHandle = NULL;
    self->unk1E9[0] = 1;
    self->unk1E6[0] = 0;
    self->unk1E6[1] = 0;
    self->blockRequests = 0;
    self->random1F4 = 0;
    self->random1F8 = 0;
}
