/* Marks a hand card of a racer for the display. flag is a bit number, 0 or 1. */
void RaceManager_SetHudHandFlag(RaceManager *self, s32 racerNo, s32 slot, s32 flag) {
    if (flag >= 0 && flag < 2) {
        self->hudHand[racerNo][slot] |= 1 << flag;
    }
}
