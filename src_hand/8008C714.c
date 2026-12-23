void RacerStatusHud2P_SetResultLabel(void *self, s32 racer, s32 value);

/* Shows the finish label of a racer in the list: -1 nothing, 0 RETIRE, 1 and 2 Finish. Only the version for up
 * to 2 players has this. */
void RacerStatusHud_SetResultLabel(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetResultLabel(self->impl2P, racer, value);
    }
}
