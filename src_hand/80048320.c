/* Marks a set trap of a racer for the display. flag is a bit number, 0 or 1. */
void RaceManager_SetHudSetCardFlag(RaceManager *self, s32 racerNo, s32 slot, s32 flag) {
    if (flag >= 0 && flag < 2) {
        self->hudSetCard[racerNo][slot] |= 1 << flag;
    }
}
