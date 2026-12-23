void RacerStatusHud2P_SetFieldMonster(void *self, s32 racer, s32 value);

/* Shows the field monster of a racer in the list. Only the version for up to 2 players has this. value is the
 * card. */
void RacerStatusHud_SetFieldMonster(RacerStatusHud *self, s32 racer, s32 value) {
    if (self->impl2P != NULL) {
        RacerStatusHud2P_SetFieldMonster(self->impl2P, racer, value);
    }
}
