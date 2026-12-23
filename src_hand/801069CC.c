void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

/* Shows the rank of a racer in the display for three or four views; the rank picks the frame of the animation.
 * Wrong racer numbers are ignored. */
void RacerStatusHud4P_SetRank(RacerStatusHud4P *self, s32 racer, s32 rank) {
    if (racer < 0 || racer >= self->racerCount) {
        return;
    }
    Anm_SetFrame(self->rankAnims[racer], (f32)rank);
    Model_SetAnim(self->rankModels[racer], Anm_GetObj(self->rankAnims[racer]));
}
