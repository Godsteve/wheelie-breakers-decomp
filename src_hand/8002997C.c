void ModelGroup_SetAlpha(void *group, u8 alpha);

/* Makes the second bike model of a retiring racer more and more transparent. It runs in retire step 2, whose timer counts
 * down from 180 frames. */
void Racer_UpdateFadeAlpha(Racer *self) {
    if (self->retireState == 2 && self->retireTimer >= 0) {
        s32 alpha = (255.0f * (self->retireTimer / 180.0f));

        if (self->effect3C != NULL) {
            ModelGroup_SetAlpha(self->effect3C, alpha);
        }
    }
}
