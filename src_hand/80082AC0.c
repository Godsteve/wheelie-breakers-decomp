void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
extern CardInfo *gCardInfo;
CardRecord *CardInfo_GetCard(CardInfo *self, s32 card);
void *CardInfo_GetCardName(CardInfo *self, s32 card);

/* Chooses picture and name of the card shown as a notice. Animation 4 of 5 holds the card pictures, one frame
 * per card. */
void RaceCardHud_SetNoticeCard(RaceCardHud *self, s32 slot, s32 card) {
    Anm_SetFrame(self->noticeAnm[slot * 5 + 4], card);
    Model_SetAnim((&self->noticeModel)[slot], Anm_GetObj(self->noticeAnm[slot * 5 + 4]));
    /* Only a layout with a text field shows the name. */
    if (self->layout82C != NULL) {
        CardInfo *cardInfo = gCardInfo;
        CardInfo_GetCard(cardInfo, card);
        self->noticeName = CardInfo_GetCardName(cardInfo, card);
    }
}
