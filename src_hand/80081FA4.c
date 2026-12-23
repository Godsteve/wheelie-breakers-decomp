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
