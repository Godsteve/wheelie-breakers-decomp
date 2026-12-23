/* game/race2/race_hud_race_card_hud_part3.c  0x800829E0-0x80082B88. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
CardRecord *CardInfo_GetCard(CardInfo *self, s32 card);
void *CardInfo_GetCardName(CardInfo *self, s32 card);
void Model_SetAnim(void *model, void *anmObj);
void RaceCardHud_SetHandCard(RaceCardHud *self, s32 slot, s32 card);
void RaceCardHud_SetNoticeCard(RaceCardHud *self, s32 slot, s32 card);
void RaceCardHud_SetSetCard(RaceCardHud *self, s32 slot, s32 card);
extern CardInfo *gCardInfo;

/* 800829E0 size 0x50 proven: card texture frame for hand slot */
/* Chooses the picture of a hand card. Every hand card has 25 animations; number 6 holds the card pictures, one
 * frame per card. */
void RaceCardHud_SetHandCard(RaceCardHud *self, s32 slot, s32 card) {
    Anm_SetFrame(self->handAnm[0][slot * 25 + 6], card);
}

/* 80082A30 size 0x90 proven: card texture frame for set slot */
/* Chooses the picture of a set card. Every set card has 7 animations; number 6 holds the card pictures, one
 * frame per card. */
void RaceCardHud_SetSetCard(RaceCardHud *self, s32 slot, s32 card) {
    Anm_SetFrame(self->setAnm[0][slot * 7 + 6], card);
    Model_SetAnim(self->setModel[slot], Anm_GetObj(self->setAnm[0][slot * 7 + 6]));
}

/* 80082AC0 size 0xC8 proven: notice card frame and card name text */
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
