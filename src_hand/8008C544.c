void RacerStatusHud2P_Update(void *self);
void RacerStatusHud4P_Update(void *self);

/* Updates the rider list of the race display, whichever version is in use. */
void RacerStatusHud_Update(RacerStatusHud *self) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_Update(self->impl2P);
    }
    if (self->impl4P != NULL) {
        RacerStatusHud4P_Update(self->impl4P);
    }
}
