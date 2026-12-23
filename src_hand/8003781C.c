/* Asks for a message to be removed from the player's display. It is put in the first of four free places; with
 * all four in use it is lost. */
void RacerDuel_HideMessage(RacerDuel *self, s32 message) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->hideMessages[i] == -1) {
            self->hideMessages[i] = message;
            break;
        }
    }
}
