void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *obj);

/* Switches the panel of a racer on or off in the display for three or four views. character below 0 switches it
 * off; otherwise it is not used, and the panel shows the number of the racer. */
void RacerStatusHud4P_SetRacer(RacerStatusHud4P *self, s32 racer, s32 character) {
    if (racer < 0 || racer >= self->racerCount) {
        return;
    }
    if (character < 0) {
        self->panelOn[racer] = 0;
        return;
    }
    self->panelOn[racer] = 1;
    Anm_SetFrame(self->panelAnims[racer], (f32)racer);
    Model_SetAnim(self->panelModels[racer], Anm_GetObj(self->panelAnims[racer]));
}
