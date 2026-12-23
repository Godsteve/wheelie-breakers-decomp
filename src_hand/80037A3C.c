/* Returns 1 when the hand holds six cards. */
s32 RacerDuel_IsHandFull(RacerDuel *self) {
    return self->handCount >= 6;
}
