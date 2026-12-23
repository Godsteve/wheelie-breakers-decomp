/* game/menu/menu_card_set__800D13FC.c: CCardSet_AddStock. Belongs to game/menu/menu_card_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D13FC size 0xF4 proven: stock += n, clamped to 5, list insert and sort */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
static inline s32 CardSet_GetStockNum(CardSet *self, s32 cardId) {
    if (cardId >= CARD_COUNT) {
        return 0;
    }
    return self->entries[cardId].inStock;
}

static inline void SortIds(s32 *ids, s32 count) {
    s32 i;
    s32 j;

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (ids[i] > ids[j]) {
                s32 id = ids[i];

                ids[i] = ids[j];
                ids[j] = id;
            }
        }
    }
}

void CCardSet_SetFilter(CardSet *self, u8 filter);

/* Adds copies of a card to the trunk, with at most 5 copies of each card. If the card was not in the trunk list
 * yet, it is added, and the list is sorted and filtered again. */
void CCardSet_AddStock(CardSet *self, s32 cardId, s32 count) {
    s32 i;

    /* already full */
    if (CardSet_GetStockNum(self, cardId) >= 5) {
        return;
    }
    self->entries[cardId].inStock += count;
    if (self->entries[cardId].inStock >= 5) {
        self->entries[cardId].inStock = 5;
    }
    /* nothing more to do when the card is already in the list */
    for (i = 0; i < self->stockCount; i++) {
        if (cardId == self->stockList[i]) {
            return;
        }
    }
    /* new card: put it in the list and sort */
    self->stockList[self->stockCount] = cardId;
    self->stockCount++;
    SortIds(self->stockList, self->stockCount);
    CCardSet_SetFilter(self, self->filter);
}
