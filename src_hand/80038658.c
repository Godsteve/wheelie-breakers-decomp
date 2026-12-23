typedef struct DuelCounterView { u8 unk0[0x256]; s16 activeCard; s16 counterGain; } DuelCounterView;

/* Adds counters or, with a negative amount, takes them away. The result stays between 0 and 12. */
void RacerDuel_AddDCounter(RacerDuel *self, s32 amount, s32 source) {
    self->dCounter += amount;
    if (self->dCounter >= 12) {
        self->dCounter = 12;
        /* At 12 counters the change of the gauge rate is dropped as well. */
        self->gaugeRate = 0;
    }
    if (self->dCounter < 0) {
        self->dCounter = 0;
    }
    /* Count how often this happened while a card was working. */
    if (((DuelCounterView *)self)->activeCard >= 0 && source >= 0) {
        ((DuelCounterView *)self)->counterGain++;
    }
}
