/* game/menu/menu_card_set__800D06B0.c: CCardSet_Init. Belongs to game/menu/menu_card_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D06B0 size 0x474 tested: 126 entries {id, in deck, in stock}, lists and backup copy | live: off: 3300 words of the card set keep 4C */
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
/* the number of cards in stock, copies counted */
static inline s32 CardSet_GetStockTotal(CardSet *self) {
    s32 total = 0;

    for (s32 i = 0; i < self->stockCount; i++) {
        total += self->entries[self->stockList[i]].inStock;
    }
    return total;
}

/* Fills the set from a list of deck cards and the number of cards in stock. */
void CCardSet_Init(CardSet *self, void *cardInfo, s32 *deckCards, s32 *stockCounts, s32 deckMax) {
    self->cardInfo = cardInfo;
    self->deckMax = deckMax;
    memset(self->entries, 0, sizeof(self->entries));
    memset(self->viewIds, -1, sizeof(self->viewIds));
    memset(self->viewIndex, -1, sizeof(self->viewIndex));
    memset(self->categoryCount, 0, sizeof(self->categoryCount));
    self->viewCount = 0;

    if (deckCards != NULL) {
        for (s32 i = 0; i < deckMax; i++) {
            s32 card = deckCards[i];

            if (card != -1) {
                CCardSetEntry *entry = &self->entries[card];

                entry->inDeck++;
                entry->id = card;
            }
        }
    }
    if (stockCounts != NULL) {
        for (s32 i = 0; i < CARD_COUNT; i++) {
            if (stockCounts[i] > 0) {
                CCardSetEntry *entry = &self->entries[i];

                entry->inStock = stockCounts[i];
                entry->id = i;
            }
        }
    }
    self->deckCount = 0;
    memset(self->deckList, -1, sizeof(self->deckList));
    if (deckCards != NULL) {
        for (s32 i = 0; i < deckMax; i++) {
            if (deckCards[i] >= 0) {
                self->deckList[self->deckCount] = deckCards[self->deckCount];
                self->deckCount++;
            }
        }
    }
    self->backupCounts[2] = self->deckCount;
    memcpy(self->backupDeckList, self->deckList, sizeof(self->deckList));
    self->stockCount = 0;
    memset(self->stockList, -1, sizeof(self->stockList));
    for (s32 i = 0; i < CARD_COUNT; i++) {
        CCardSetEntry *entry = &self->entries[i];

        if (entry->inStock > 0) {
            self->stockList[self->stockCount] = entry->id;
            self->stockCount++;
        }
    }
    s32 total = CardSet_GetStockTotal(self);
    self->unkBDC = total;
    self->backupCounts[1] = total;
    self->backupCounts[0] = self->stockCount;
    memcpy(self->backupStockList, self->stockList, sizeof(self->stockList));
    memcpy(self->backup, self->entries, sizeof(self->entries));
    self->filter = 0;
    self->source = 1;
    CCardSet_SetFilter(self, 0);
    CCardSet_CountCategories(self);
}
}
#pragma cplusplus reset
