/* game/race2/race_hud_race_card_hud_part4.c  0x80083B2C-0x80083D3C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"


/* 80083B2C size 0x210 tested: copies one hand slot's display to another | live: off: the first hand slot stays empty after a card was used */
#pragma push
#pragma use_lmw_stmw off
void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
extern s32 lbl_803B1244; /* frames of the slide, 10 */

#pragma dont_inline off
#pragma inline_depth(8)
/* rewinds the four animations of the frame around a hand card */
static inline void CardHud_RewindOverlay(RaceCardHud *self, u32 card) {
    if (self->handAnm[0][card * 25 + 21] != NULL) {
        Anm_SetFrame(self->handAnm[0][card * 25 + 21], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 22], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 23], 0.0f);
        Anm_SetFrame(self->handAnm[0][card * 25 + 24], 0.0f);
    }
}

/* moves the card of the next slot into slot 'card'; 'from' is the slot whose loop animation goes on, or -1 */
void RaceCardHud_ShiftHandCard(RaceCardHud *self, s32 card, s32 from) {
    s32 index;

    if (from >= 0) {
        switch (self->handAnmIndex[from]) {
        case 9:
        case 11:
            self->handAnmIndex[card] = self->handAnmIndex[from];
            break;
        case 10:
        default:
            self->handAnmIndex[card] = 1;
            break;
        }
    } else {
        self->handAnmIndex[card] = 1;
    }
    self->handState[card] = 14;
    CardHud_RewindOverlay(self, card);
    self->handPos[card].x = self->handBasePos[card + 1].x;
    self->handPos[card].y = self->handBasePos[card + 1].y;
    self->handPos[card].z = self->handBasePos[card + 1].z;
    self->handTimer[card] = lbl_803B1244;
    index = card * 25 + 5;
    if (self->handAnm[0][index] != NULL) {
        Anm_SetFrame(self->handAnm[0][index], self->handAnm[0][index]->maxFrame - 1);
        Model_SetAnim(self->handModel[card], Anm_GetObj(self->handAnm[0][index]));
    }
    index = card * 25 + self->handAnmIndex[card];
    if (self->handAnm[0][index] != NULL) {
        Anm_SetFrame(self->handAnm[0][index], self->handAnm[0][index]->maxFrame - 1);
        Model_SetAnim(self->handModel[card], Anm_GetObj(self->handAnm[0][index]));
    }
}
#pragma pop
