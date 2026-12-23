void RacerStatusHud2P_SetRacer(void *self, s32 player, s32 racer, s32 icon);

/* Sets which racer a row of the rider list shows. The version for more than 2 players has no icon. */
void RacerStatusHud_SetRacer(RacerStatusHud *self, s32 player, s32 racer, s32 icon) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetRacer(self->impl2P, player, racer, icon);
    }
    if (self->impl4P != NULL) {
        RacerStatusHud4P_SetRacer(self->impl4P, player, racer);
    }
}
