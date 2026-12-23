void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Anm_Restart(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);

#pragma dont_inline off
#pragma inline_depth(8)
/* plays one of the five animations of a notice card from the start */
static inline void CardHud_PlayNoticeAnm(RaceCardHud *self, s32 slot, s32 anm) {
    s32 index = slot * 5 + anm;

    if (self->noticeAnm[index] != NULL) {
        Anm_Restart(self->noticeAnm[index]);
        Model_SetAnim((&self->noticeModel)[slot], Anm_GetObj(self->noticeAnm[index]));
    }
}

/* Sets the state of the notice card: 1 plays animations 0 and 1, 2 plays animations 2 and 3, everything else
 * hides it. */
void RaceCardHud_SetNoticeState(RaceCardHud *self, s32 slot, s32 state) {
    switch (state) {
    case 1:
        (&self->noticeState)[slot] = 1;
        CardHud_PlayNoticeAnm(self, slot, 0);
        CardHud_PlayNoticeAnm(self, slot, 1);
        break;
    case 2:
        (&self->noticeState)[slot] = 2;
        CardHud_PlayNoticeAnm(self, slot, 2);
        CardHud_PlayNoticeAnm(self, slot, 3);
        break;
    default:
        (&self->noticeState)[slot] = 0;
        break;
    }
}
