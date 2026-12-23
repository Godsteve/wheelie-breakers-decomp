void RacerStatusHud2P_SetFace(void *self, s32 racer, s32 value);

/* Sets the face picture of a racer in the list. Only the version for up to 2 players has this. */
void RacerStatusHud_SetFace(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetFace(self->impl2P, racer, value);
    }
}
