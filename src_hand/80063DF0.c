f32 __fabsf(f32 x);

/* Calculates the engine rpm that belongs to the turning speed of the wheel (radians per second) in the current
 * gear. */
void BikeEngine_SetWheelSpeed(BikeEngine *self, f32 angularSpeed) {
    f32 ratio;
    s32 gear = self->gear;

    /* Entry 0 of the gear ratios is the reverse gear. */
    if (self->reverse) {
        gear = 0;
    }
    ratio = __fabsf(self->gearRatio[gear]);
    /* 60 / (2 * pi) changes radians per second into turns per minute. */
    self->wheelRpm = 60.0f * angularSpeed / 6.2831855f * ratio;
}
