void RacerStatusHud2P_SetStatusIcon(void *self, s32 row, s32 player, s32 icon);

/* Shows a status icon for the racer. Only the version for up to 2 players has this. */
void RacerStatusHud_SetRacerStatusIcon(RacerStatusHud *self, s32 player, s32 icon) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetStatusIcon(self->impl2P, 0, player, icon);
    }
}
