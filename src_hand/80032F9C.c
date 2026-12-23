/* Fills the D-Gauge. More than 1000 points give one counter, and 12 counters are the most a racer can have. */
void RacerDuel_AddDGauge(RacerDuel *self, s32 amount) {
    s16 gain;

    if (self->dCounter >= 12) {
        self->dGauge = 0;
        return;
    }
    /* Card effects can change the rate, but at least 1 point is always added. */
    gain = amount + self->gaugeRate;
    if (gain <= 0) {
        gain = 1;
    }
    self->dGauge += gain;
    /* Above 1000: one more counter, and the gauge starts from 0. Points above 1000 are lost. */
    if (self->dGauge > 1000) {
        self->dCounter++;
        if (self->dCounter > 12) {
            self->dCounter = 12;
        }
        self->dGauge = 0;
    }
}
