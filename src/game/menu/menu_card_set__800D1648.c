/* game/menu/menu_card_set__800D1648.c: CCardSet_ClearDeck. Belongs to game/menu/menu_card_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D1648 size 0xD8 proven: moves all deck copies back to stock */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
#define CARD_COUNT 126

typedef struct CardRecord {
    /* 0x0 */ u16 number;
    /* 0x2 */ u16 kind;     /* 0 monster, 1 magic, 2 trap */
    /* 0x4 */ u16 index;
} CardRecord;

typedef struct CardSet {
    /* 0x0000 */ void *cardInfo;
    /* 0x0004 */ CCardSetEntry entries[CARD_COUNT];
    /* 0x05EC */ CCardSetEntry backup[CARD_COUNT];
    /* 0x0BD4 */ s32 unkBD4;
    /* 0x0BD8 */ s32 deckMax;
    /* 0x0BDC */ s32 unkBDC;
    /* 0x0BE0 */ s32 deckCount;
    /* 0x0BE4 */ s32 stockCount;
    /* 0x0BE8 */ s32 backupCounts[3];
    /* 0x0BF4 */ s32 stockList[CARD_COUNT];
    /* 0x0DEC */ s32 deckList[1024];
    /* 0x1DEC */ s32 backupStockList[CARD_COUNT];
    /* 0x1FE4 */ s32 backupDeckList[1024];
    /* 0x2FE4 */ s32 viewIds[CARD_COUNT];
    /* 0x31DC */ s32 viewIndex[CARD_COUNT];     /* place in the source list */
    /* 0x33D4 */ s32 viewCount;
    /* 0x33D8 */ s32 *shownIds;
    /* 0x33DC */ s32 *shownCountA;
    /* 0x33E0 */ s32 *shownCountB;
    /* 0x33E4 */ s32 categoryCount[4];
    /* 0x33F4 */ u8 source;                     /* 0 deck, 1 stock */
    /* 0x33F5 */ u8 filter;
} CardSet; /* size 0x33F8 */

CardRecord *CardInfo_GetCard(void *self, s32 cardId);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void CCardSet_SetFilter(CardSet *self, u8 filter);
void CCardSet_CountCategories(CardSet *self);
/* Moves all cards of the deck back to the stock. */
void CCardSet_ClearDeck(CardSet *self) {
    s32 isNew;
    for (s32 i = 0; i < CARD_COUNT; i++) {
        CCardSetEntry *entry = &self->entries[i];
        if (entry->inDeck > 0) {
            entry->inStock += entry->inDeck;
            entry->inDeck = 0;
            isNew = 1;
            for (s32 j = 0; j < self->stockCount; j++) {
                if (i == self->stockList[j]) {
                    isNew = 0;
                    break;
                }
            }
            if (isNew) {
                self->stockList[self->stockCount] = i;
                self->stockCount++;
            }
        }
    }
    self->deckCount = 0;
    memset(self->deckList, -1, sizeof(self->deckList));
    CCardSet_SetFilter(self, self->filter);
}
}
#pragma cplusplus reset
