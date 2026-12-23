void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);

/* Chooses the picture of a set card. Every set card has 7 animations; number 6 holds the card pictures, one
 * frame per card. */
void RaceCardHud_SetSetCard(RaceCardHud *self, s32 slot, s32 card) {
    Anm_SetFrame(self->setAnm[0][slot * 7 + 6], card);
    Model_SetAnim(self->setModel[slot], Anm_GetObj(self->setAnm[0][slot * 7 + 6]));
}
