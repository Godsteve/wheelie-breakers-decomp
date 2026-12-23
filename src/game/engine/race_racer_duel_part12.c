/* game/engine/race_racer_duel_part12.c  0x8003BA70-0x8003BDE0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void RaceManager_SetHudHandFlag(RaceManager *manager, s32 racerIndex, s32 slot, s32 enable);
void RaceManager_SetHudSetCardFlag(RaceManager *self, s32 racerNo, s32 slot, s32 flag);
void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason);
void RacerDuel_RemoveSetCard(RacerDuel *self, s32 slot, s32 reason);
extern s16 s_handCardStateTimes[];
extern s16 s_setCardStateTimes[];

/* 8003BA70 size 0xF4 proven: appends card with state 1 */
extern s16 s_handCardStateTimes[];
typedef struct DuelHistoryView { u8 unk0[0x474]; s32 drawnCount; s16 drawnCards[10]; } DuelHistoryView;

/* Puts a card at the end of the hand; it becomes usable when its arrival (state 1) is over. With instant set it
 * is marked with 0x200000 and not shown as a newly drawn card. */
void RacerDuel_AddHandCard(RacerDuel *self, s16 card, s32 instant) {
    if (self->handCount >= 0 && self->handCount < 6) {
        self->hand[self->handCount] = card;
        /* Bit 0: cannot be played yet. Bit 0x10000: the state has just changed. */
        self->handFlags[self->handCount] = 0x10001;
        self->handState[self->handCount] = 1;
        self->handTimer[self->handCount] = s_handCardStateTimes[1];
        if (instant) {
            self->handFlags[self->handCount] |= 0x200000;
        /* Remember up to ten new cards, so that they can be shown. */
        } else if (self->hudEnabled || !self->raceManager->unkFC) {
            DuelHistoryView *history = (DuelHistoryView *)self;

            if (history->drawnCount < 10) {
                history->drawnCards[history->drawnCount++] = card;
            }
        }
        self->handCount++;
        (*(s16 *)self->unkC8)--;
        if (*(s16 *)self->unkC8 < 0) {
            *(s16 *)self->unkC8 = 0;
        }
    }
}

/* 8003BB64 size 0x13C proven: state and timer by removal type */
/* Starts taking a card out of the hand. reason: 0 played, 1 thrown away, 2 destroyed by an effect, 3 set as a
 * trap. The card really leaves when its timer has run out. */
void RacerDuel_RemoveHandCard(RacerDuel *self, s32 slot, s32 reason) {
    self->handFlags[slot] |= 0x10000;
    switch (reason) {
    /* Every reason has its own state and timer. Flag 0x4000 = a card is leaving the hand. */
    case 0:
        self->handState[slot] = 2;
        self->handTimer[slot] = s_handCardStateTimes[2];
        self->handFlags[slot] &= ~0x20000;
        self->flags |= 0x4000;
        break;
    case 1:
        self->handState[slot] = 3;
        self->handTimer[slot] = s_handCardStateTimes[3];
        self->handFlags[slot] &= ~0x20000;
        self->flags |= 0x4000;
        break;
    case 2:
        self->handState[slot] = 4;
        self->handTimer[slot] = s_handCardStateTimes[4];
        self->handFlags[slot] &= ~0x20000;
        self->flags |= 0x4000;
        RaceManager_SetHudHandFlag(self->raceManager, self->racerIndex, slot, 1);
        break;
    case 3:
        self->handState[slot] = 6;
        self->handTimer[slot] = s_handCardStateTimes[6];
        self->handFlags[slot] &= ~0x20000;
        self->flags |= 0x4000;
        break;
    }
}

/* 8003BCA0 size 0x140 proven: state and timer by removal type */
/* starts the close animation of a set card; reason 0 used, 1 destroyed, 2 returned */
void RacerDuel_RemoveSetCard(RacerDuel *self, s32 slot, s32 reason) {
    if (slot < 0 || slot >= 3) {
        return;
    }
    self->setFlags[slot] |= 0x10000;
    switch (reason) {
    case 0:
        self->setState[slot] = 2;
        self->setTimer[slot] = s_setCardStateTimes[2];
        break;
    case 1:
        if (self->flags & 0x200000) {
            self->setState[slot] = 5;
            self->setTimer[slot] = s_setCardStateTimes[5];
        } else {
            self->setState[slot] = 4;
            self->setTimer[slot] = s_setCardStateTimes[4];
            RaceManager_SetHudSetCardFlag(self->raceManager, self->racerIndex, slot, 1);
        }
        break;
    case 2:
        if (self->flags & 0x200000) {
            self->setState[slot] = 5;
            self->setTimer[slot] = s_setCardStateTimes[5];
        } else {
            self->setState[slot] = 3;
            self->setTimer[slot] = s_setCardStateTimes[3];
            RaceManager_SetHudSetCardFlag(self->raceManager, self->racerIndex, slot, 1);
        }
        break;
    }
}
