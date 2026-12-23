/* Switches the reverse gear on or off. Switching it on also sets the gear to first. */
void BikeEngine_SetReverse(BikeEngine *self, u8 reverse) {
    self->reverse = reverse;
    if (self->reverse) {
        self->gear = 1;
    }
}
