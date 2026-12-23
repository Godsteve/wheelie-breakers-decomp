void *Anm_GetObj(Anm *anm);
void Anm_Restart(Anm *anm);
void Model_RemoveAnim(void *model, void *anmObj);
void Model_SetAnim(void *model, void *anmObj);

/* Plays the special animation with which some characters appear. Returns 0 when this character has none. */
s32 CScriptChr_StartAppear(CScriptChr *self) {
    if (self->chrData->hasSpecialAnm != 0) {
        /* Take the normal and the face animation off the model first. */
        Model_RemoveAnim(self->model, Anm_GetObj(self->anm[0]));
        Model_RemoveAnim(self->model, Anm_GetObj(self->faceVisAnm[self->face]));
        Anm_Restart(self->indinAnm[0]);
        Anm_Restart(self->indinAnm[1]);
        Model_SetAnim(self->model, Anm_GetObj(self->indinAnm[0]));
        Model_SetAnim(self->model, Anm_GetObj(self->indinAnm[1]));
        self->specialPlaying = 1;
    } else {
        return 0;
    }
    return 1;
}
