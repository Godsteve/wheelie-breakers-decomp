void RaceLifeHud_SetState(RaceLifeHud *self, s32 state);
void RaceLifeHud_SetDigits(RaceLifeHud *self, s32 value);

/* Starts counting the life points from start to target. If the display is already open (states 1, 2 and 4), or
 * with 3 or 4 players, it goes on from the number shown now, without the opening. */
void RaceLifeHud_StartChange(RaceLifeHud *self, s32 target, s32 start) {
    if (self->layoutKind != 2 && (self->state == 0 || self->state == 3)) {
        RaceLifeHud_SetState(self, 0);
        self->targetValue = target;
        self->startValue = start;
        self->shownValue = start;
    } else {
        RaceLifeHud_SetState(self, 1);
        self->targetValue = target;
        self->startValue = self->shownValue;
    }
    RaceLifeHud_SetDigits(self, self->startValue);
    /* Flag 0: counting done; 1 to 3: which sounds have been played. */
    self->flag134[0] = 1;
    self->flag134[1] = 0;
    self->flag134[2] = 0;
    self->flag134[3] = 0;
    self->prevFrame = 0.0f;
}
