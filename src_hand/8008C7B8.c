void RacerStatusHud2P_SetUsedCard(void *self, s32 racer, s32 value);

/* Shows the card a racer has just used. Only the version for up to 2 players has this. value is the card. */
void RacerStatusHud_SetUsedCard(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetUsedCard(self->impl2P, racer, value);
    }
}
