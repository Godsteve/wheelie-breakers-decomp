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
