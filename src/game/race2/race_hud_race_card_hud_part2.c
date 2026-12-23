/* game/race2/race_hud_race_card_hud_part2.c  0x80081FA0-0x8008206C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void RaceCardHud_Reset(void);
void RaceCardHud_Start(RaceCardHud *self);

/* 80081FA0 size 0x4 guess: empty; called from HUD container Reset | live: ran only where expected */
void RaceCardHud_Reset(void) {

}

/* 80081FA4 size 0xC8 tested: called from HUD container Start | live: restart from pause with field +0x478 = 0 and function off (9 other functions off too): stays 0 and no hand cards on screen; on: 1 and cards shown */
/* Puts the card display into its start state: visible, hand cards at their normal places, no notice and no card
 * text. */
void RaceCardHud_Start(RaceCardHud *self) {
    s32 i;

    self->visible = 1;
    for (i = 0; i < 6; i++) {
        self->handState[i] = 0;
        self->handAnmIndex[i] = 1;
        self->handOverlayOn[i] = 0;
        self->handPos[i].x = self->handBasePos[i].x;
        self->handPos[i].y = self->handBasePos[i].y;
        self->handPos[i].z = self->handBasePos[i].z;
    }
    for (i = 0; i < 3; i++) {
        self->setState[i] = 0;
        self->unk51C[i] = 1;
    }
    self->noticeState = 0;
    self->textState = 0;
    self->textCard = -1;
}
