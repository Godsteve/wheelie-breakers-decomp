void RacerStatusHud2P_SetLife(void *self, s32 racer, s32 value);

/* Sets the life points of a racer in the list. Only the version for up to 2 players has this. */
void RacerStatusHud_SetLife(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetLife(self->impl2P, racer, value);
    }
}
