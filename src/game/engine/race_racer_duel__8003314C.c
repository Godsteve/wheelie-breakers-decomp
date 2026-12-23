/* game/engine/race_racer_duel__8003314C.c: RacerDuel_SearchDeck. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003314C size 0x200 proven: takes a card of a type from the deck */
#include "wb/engine.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct CardRecord { u16 number; u16 kind; u16 index; } CardRecord;
typedef struct MonsterRecord { s16 unk0; s16 unk2; s16 kind; u8 unk6[8]; s16 monsterType; s16 attribute; } MonsterRecord;
extern void *gCardInfo;
CardRecord *CardInfo_GetCard(void *cardInfo, s32 card);
MonsterRecord *CardInfo_GetMonster(void *cardInfo, s32 index);
void RacerDuel_AddHandCard(RacerDuel *self, s16 card, s32 instant);

static inline s32 RacerDuel_CardMatches(CardRecord *record, s32 field, const s32 value) {
    s32 found = 0;

    switch (field) {
    case 0:
        if (record->kind == value) {
            found = 1;
        }
        break;
    case 1:
        if (record->kind == 0) {
            s32 fieldValue = CardInfo_GetMonster(gCardInfo, record->index)->kind;

            if (fieldValue == value) {
                found = 1;
            }
        }
        break;
    case 2:
        if (record->kind == 0) {
            s32 fieldValue = CardInfo_GetMonster(gCardInfo, record->index)->monsterType;

            if (fieldValue == value) {
                found = 1;
            }
        }
        break;
    case 3:
        if (record->kind == 0) {
            s32 fieldValue = CardInfo_GetMonster(gCardInfo, record->index)->attribute;

            if (fieldValue == value) {
                found = 1;
            }
        }
        break;
    case 4:
        if (record->number == value) {
            found = 1;
        }
        break;
    }
    return found;
}

/* Takes the first card of the deck that fits a condition (field and value of the card record) into the hand.
 * Returns 1 when a card was taken or is remembered for later; with a full hand and no card leaving it the
 * result is 0. */
s32 RacerDuel_SearchDeck(RacerDuel *self, s32 field, s32 value) {
    s32 result = 0;
    s32 i;

    /* Look only at cards that have not been drawn yet. */
    for (i = self->deckPos; i < self->deckCount; i++) {
        CardRecord *record = CardInfo_GetCard(gCardInfo, self->deck[i]);
        s32 found;

        if (record == NULL) {
            continue;
        }
        found = RacerDuel_CardMatches(record, field, value);
        if (!found) {
            continue;
        }
        if (self->handCount < 6) {
            RacerDuel_AddHandCard(self, self->deck[i], 0);
            result = 1;
            /* Take the card out by swapping it with the next card of the deck. */
            if (i == self->deckPos) {
                self->deckPos++;
            } else {
                s16 card = self->deck[i];

                self->deck[i] = self->deck[self->deckPos];
                self->deck[self->deckPos++] = card;
            }
            break;
        }
        /* The hand is full, but a card is just leaving it: put the found card on top and draw it later. The loop goes on, so a later fitting card can take its place. */
        if (self->flags & 0x4000) {
            if (i != self->deckPos) {
                s16 card = self->deck[self->deckPos];

                self->deck[self->deckPos] = self->deck[i];
                self->deck[i] = card;
            }
            *(s16 *)self->unkC4 = 1;
            result = 1;
        }
    }
    return result;
}
