void Racer_UpdateFadeAlpha(Racer *racer);

/* Updates the transparency of all racers who are retiring. */
void RaceManager_UpdateFade(RaceManager *self) {
    s32 i;

    for (i = 0; i < self->racerCount; i++) {
        Racer_UpdateFadeAlpha(self->racers[i]);
    }
}
