/* Asks for a voice line of a rider. Returns a ticket number that can be checked later, or 0 when the request
 * was refused. front makes the line more important. */
s32 RaceVoice_Request(RaceVoice *self, s16 rider, s16 kind, u8 front) {
    s32 interrupt;

    if (self->disabled != 0 || self->blockRequests != 0) {
        return 0;
    }
    interrupt = 0;
    if (front != 0) {
        /* Only these kinds are accepted while a line of the rider is playing, and only if front is set. RaceVoice_Update starts them when that line is over. */
        switch (kind) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 19:
            interrupt = 1;
            /* Not when a request of the same kind is already waiting. */
            if (self->handle[rider] != NULL && kind == self->request[rider]) {
                interrupt = 0;
            }
            break;
        }
    }
    /* Otherwise the rider has to be silent. */
    if (!interrupt) {
        if (self->handle[rider] != NULL) {
            return 0;
        }
        if (self->nextId[rider][0] != 0) {
            return 0;
        }
    }
    self->request[rider] = kind;
    self->requestFront[rider] = front;
    self->requestTicket[rider] = self->nextTicket++;
    return self->requestTicket[rider];
}
