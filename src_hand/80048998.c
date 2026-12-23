/* Carries out the card buttons of one frame. Only one command per frame, in this order: use a card, attack,
 * throw away, move the cursor. */
void CRacePlayerCtrl_ApplyCardCommands(CRacePlayerCtrl *self, void *duel, InputRecord *input) {
    /* Cards can be used only while unk1C is 0. */
    switch (*(s32 *)self->unk1C) {
    case 0:
        break;
    default:
        return;
    }
    /* 0x40 use the card at the cursor, 4 attack. */
    if (input->buttons & 0x40) {
        if (RacerDuel_CanUseSelected(duel)) {
            RacerDuel_UseSelectedCard(duel);
        }
    } else if (input->buttons & 4) {
        if (RacerDuel_CanAttack(duel)) {
            RacerDuel_RequestAttack(duel);
        }
    /* 0x80 throw the card away; needs a full hand. */
    } else if (input->buttons & 0x80) {
        if (RacerDuel_IsHandFull(duel)) {
            RacerDuel_DiscardSelected(duel);
        }
    } else if (input->buttons & 0x10) {
        /* 0x10 cursor left, 0x20 cursor right. */
        RacerDuel_MoveHandCursor(duel, 1);
    } else if (input->buttons & 0x20) {
        RacerDuel_MoveHandCursor(duel, 0);
    }
}
