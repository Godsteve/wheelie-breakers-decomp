void *Anm_GetObj(void *anm);
void Model_SetAnim(Model *model, void *obj);
void Anm_Restart(void *anm);

/* Puts the animations back on the models and starts them from the beginning. */
void Racer_ReattachAnims(Racer *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->anims68[i] != NULL) {
            Model_SetAnim(self->models40[i], Anm_GetObj(self->anims68[i]));
            Anm_Restart(self->anims68[i]);
        }
        if (self->anims[i] != NULL) {
            Model_SetAnim(self->models80[i], Anm_GetObj(self->anims[i]));
            Anm_Restart(self->anims[i]);
        }
    }
    /* +0x474 = 1 makes the bike colour be mixed in and not set directly. */
    self->unk474 = 1;
}
