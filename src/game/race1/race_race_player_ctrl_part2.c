/* game/race1/race_race_player_ctrl_part2.c  0x80048998-0x80048A6C. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void CRacePlayerCtrl_ApplyCardCommands(CRacePlayerCtrl *self, void *duel, InputRecord *input);
s32 RacerDuel_CanAttack(void *arg0);
s32 RacerDuel_CanUseSelected(void *arg0);
void RacerDuel_DiscardSelected(void *arg0);
s32 RacerDuel_IsHandFull(void *arg0);
void RacerDuel_MoveHandCursor(void *arg0, s32 arg1);
void RacerDuel_RequestAttack(void *arg0);
void RacerDuel_UseSelectedCard(void *arg0);

/* 80048998 size 0xD4 tested: turns buttons into card actions | live: off: x gives no attack, driving still works */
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
