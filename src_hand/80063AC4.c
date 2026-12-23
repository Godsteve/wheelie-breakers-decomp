/* Sets the engine back to its start state: first gear, no rpm, no torque, clutch and reverse off. */
void BikeEngine_Reset(BikeEngine *self) {
    self->wheelRpm = 0.0f;
    self->rpm = 0.0f;
    self->outTorque = 0.0f;
    self->gear = 1;
    self->clutch = self->reverse = 0;
}
