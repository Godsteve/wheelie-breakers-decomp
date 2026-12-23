f32 __fabsf(f32 x);

/* Returns a factor, at most 1, that tells how close the rpm at the given wheel turning speed comes to the upper
 * rpm range. It is 1 from 75% of the maximum rpm on. */
f32 BikeEngine_CalcRpmFactor(BikeEngine *self, f32 angularSpeed) {
    f32 factor = 1.0f;
    s32 gear = self->gear;
    f32 rpm;
    f32 low;
    f32 high;
    f32 ratio;

    if (gear == 0) {
        gear = 1;
    }
    ratio = __fabsf(self->gearRatio[gear]);
    /* Radians per second to turns per minute, times the gear ratio. */
    rpm = 60.0f * angularSpeed / 6.2831855f * ratio;
    high = 0.75f * self->maxRpm;
    low = 0.6f * self->maxRpm;
    if (rpm < high) {
        /* Below 60% of the maximum the factor has a fixed low value. */
        if (rpm < low) {
            factor = low / (0.95f * self->maxRpm) - 0.05f;
        } else {
            factor = rpm / (0.95f * self->maxRpm);
        }
    }
    return factor;
}
