/* Returns 1 while the line of a ticket is waiting or being played. */
s32 RaceVoice_IsTicketActive(RaceVoice *self, u32 ticket) {
    s32 active = 0;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (ticket == self->playTicket[i]) {
            active = 1;
            break;
        }
        if (ticket == self->requestTicket[i]) {
            active = 1;
            break;
        }
    }
    return active;
}
