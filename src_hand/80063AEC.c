#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void BikeEngine_UpdateGear(BikeEngine *self);

static inline f32 Abs(f32 x) {
    return __fabsf(x);
}

/* rpm follows the throttle, then the difference to the wheel gives the torque */
void BikeEngine_Update(BikeEngine *self, f32 throttle) {
    f32 step;
    f32 target;
    f32 delta;
    f32 rpm;
    f32 wheelRpm;
    s32 backwards;

    BikeEngine_UpdateGear(self);
    target = 0.95f * self->maxRpm;
    step = self->maxRpm / 120.0f;
    target = throttle * target;
    delta = target - self->rpm;
    if (delta > step) {
        delta = step;
    } else if (self->clutch) {
        if (delta < -(2.0f * step)) {
            delta = -(2.0f * step);
        }
    } else {
        if (delta < -(40.0f * step)) {
            delta = -(40.0f * step);
        }
    }
    rpm = self->rpm + delta;
    self->rpm = rpm;
    wheelRpm = Abs(self->wheelRpm);
    backwards = 0;
    if (self->wheelRpm < 0.0f) {
        backwards = 1;
    }
    if (self->clutch == 0) {
        delta = wheelRpm - self->rpm;
        if (delta < -(2.0f * step)) {
            self->rpm = self->rpm - 2.0f * step;
        } else {
            self->rpm = wheelRpm;
        }
        if ((backwards || self->reverse) && (!backwards || !self->reverse)) {
            wheelRpm = 0.0f;
        }
        if (wheelRpm < rpm) {
            f32 diff = 100.0f + (rpm - wheelRpm);
            f32 rate = diff / self->maxRpm;
            f32 power = 0.5f + 0.5f * (rpm / self->maxRpm);

            rate *= 1.0f > power ? 1.0f : power;
            if (throttle > 0.9f) {
                rate = 8.0f * (1.0f - wheelRpm / self->maxRpm);
            }
            self->outTorque = self->torque * (rate < 0.0f ? 0.0f : 1.0f < rate ? 1.0f : rate);
        } else if (wheelRpm < self->maxRpm) {
            if (self->rpm < 10.0f) {
                self->outTorque = 0.0f;
            } else {
                f32 rate = 1.0f;
                f32 torque;

                if (self->rpm < self->maxRpm / 4.0f) {
                    rate = self->rpm / (self->maxRpm / 3.6f);
                }
                torque = -1.2f * (1.0f - rpm / self->rpm);
                self->outTorque = torque * self->torque * rate;
                if (backwards && !self->reverse) {
                    self->outTorque *= -1.0f;
                }
            }
        } else if (wheelRpm < 1.0f) {
            self->outTorque = 0.0f;
        } else {
            f32 torque = -4.0f * (1.0f - rpm / wheelRpm);

            torque *= self->torque;
            self->outTorque = torque;
            if (backwards && !self->reverse) {
                self->outTorque *= -1.0f;
            }
        }
    }
}
