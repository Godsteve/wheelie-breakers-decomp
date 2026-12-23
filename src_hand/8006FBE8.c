void AnmBlend_SetWeight(void *self, s32 slot, f32 weight);

/* cross-fades from the previous to the current motion within five frames */
void RaceMonster_UpdateAnimBlend(RaceMonster *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->blendFrames > 0) {
            f32 weight = 1.0f - (f32)(6 - self->blendFrames) / 5.0f;

            AnmBlend_SetWeight(self->bodyBlend[i], self->prevAnim, weight);
            if (self->cardBlend[i] != NULL) {
                AnmBlend_SetWeight(self->cardBlend[i], self->prevAnim, weight);
            }
            AnmBlend_SetWeight(self->bodyBlend[i], self->anim, 1.0f - weight);
        } else {
            if (self->prevAnim >= 0) {
                AnmBlend_SetWeight(self->bodyBlend[i], self->prevAnim, 0.0f);
                if (self->cardBlend[i] != NULL) {
                    AnmBlend_SetWeight(self->cardBlend[i], self->prevAnim, 0.0f);
                }
            }
            if (self->anim >= 0) {
                AnmBlend_SetWeight(self->bodyBlend[i], self->anim, 1.0f);
                if (self->cardBlend[i] != NULL) {
                    AnmBlend_SetWeight(self->cardBlend[i], self->anim, 1.0f);
                }
            }
        }
    }
}
