/* game/menu/menu_card_set__800D0E44.c: CCardSet_DeckToStock. Belongs to game/menu/menu_card_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D0E44 size 0x148 tested: deck list entry removed, stock count up, max 5 | live: off: card stays in the deck; normal: (2,0) becomes (1,1) */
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
static inline void SortIds(s32 *ids, s32 count) {
    for (s32 i = 0; i < count - 1; i++) {
        for (s32 j = i + 1; j < count; j++) {
            if (ids[i] > ids[j]) {
                s32 id = ids[i];

                ids[i] = ids[j];
                ids[j] = id;
            }
        }
    }
}

static inline s32 CardSet_GetStockNum(CardSet *self, s32 cardId) {
    if (cardId >= CARD_COUNT) {
        return 0;
    }
    return self->entries[cardId].inStock;
}

static inline void CardSet_RemoveDeckCard(CardSet *self, s32 index) {
    for (s32 i = index; i < self->deckCount; i++) {
        s32 next = i + 1;

        if (next == self->deckCount) {
            self->deckList[i] = -1;
        }
        self->deckList[i] = self->deckList[next];
    }
    self->deckCount--;
}

/* Takes a card out of the deck and puts it back into the stock. */
void CCardSet_DeckToStock(CardSet *self, u32 index) {
    if (index >= self->deckCount) {
        return;
    }
    s32 card = self->deckList[index];
    if (card >= CARD_COUNT) {
        return;
    }
    if (CardSet_GetStockNum(self, card) >= 5) {
        return;
    }
    CardSet_RemoveDeckCard(self, index);
    if (self->entries[card].inStock <= 0) {
        self->stockList[self->stockCount] = card;
        self->stockCount++;
    }
    SortIds(self->stockList, self->stockCount);
    self->entries[card].inDeck--;
    self->entries[card].inStock++;
    CCardSet_SetFilter(self, self->filter);
}
}
#pragma cplusplus reset
