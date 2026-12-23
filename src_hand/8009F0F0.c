void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_SetRate(Anm *anm, f32 rate);
void Model_RemoveAnim(void *model, void *anmObj);
void Model_SetAnim(void *model, void *anmObj);

/* Lets a character with a special animation vanish: the animation for appearing is played backwards. Returns 0
 * when this character has none. */
s32 CScriptChr_StartVanish(CScriptChr *self) {
    if (self->chrData->hasSpecialAnm != 0) {
        Model_RemoveAnim(self->model, Anm_GetObj(self->anm[0]));
        Model_RemoveAnim(self->model, Anm_GetObj(self->faceVisAnm[self->face]));
        /* Speed -1, starting at the last frame. */
        Anm_SetRate(self->indinAnm[0], -1.0f);
        Anm_SetFrame(self->indinAnm[0], self->indinAnm[0]->maxFrame);
        Anm_SetRate(self->indinAnm[1], -1.0f);
        Anm_SetFrame(self->indinAnm[1], self->indinAnm[1]->maxFrame);
        Model_SetAnim(self->model, Anm_GetObj(self->indinAnm[0]));
        Model_SetAnim(self->model, Anm_GetObj(self->indinAnm[1]));
        self->specialPlaying = 1;
    } else {
        return 0;
    }
    return 1;
}
