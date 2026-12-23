f32 Anm_GetFrame(Anm *anm);

/* Returns 1 when the backwards animation for vanishing has reached frame 0. Characters without a special
 * animation always give 0. */
s32 CScriptChr_IsVanishEnd(CScriptChr *self) {
    if (self->chrData->hasSpecialAnm != 0 && Anm_GetFrame(self->indinAnm[1]) <= 0.0f) {
        return 1;
    }
    return 0;
}
