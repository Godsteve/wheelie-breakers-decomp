/* Returns 1 when the racer is retiring or has retired (retire state 2 or more). */
s32 Racer_IsRetiring(Racer *self) {
    return (u32)self->retireState > 1;
}
