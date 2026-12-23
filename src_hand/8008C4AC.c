void RacerStatusHud2P_Reset(void *self);
void RacerStatusHud4P_Reset(void *self);

/* Resets the rider list of the race display. Only one of the two versions exists: impl2P for up to 2 players,
 * impl4P for more. */
void RacerStatusHud_Reset(RacerStatusHud *self) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_Reset(self->impl2P);
    }
    if (self->impl4P != NULL) {
        RacerStatusHud4P_Reset(self->impl4P);
    }
}
