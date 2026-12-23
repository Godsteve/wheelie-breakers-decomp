void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);

/* Chooses the picture of a hand card. Every hand card has 25 animations; number 6 holds the card pictures, one
 * frame per card. */
void RaceCardHud_SetHandCard(RaceCardHud *self, s32 slot, s32 card) {
    Anm_SetFrame(self->handAnm[0][slot * 25 + 6], card);
}
