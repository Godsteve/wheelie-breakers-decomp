/* game/menu/menu_card_set__800D04D8.c: CCardSet_ctorDeck. Belongs to game/menu/menu_card_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D04D8 size 0x198 tested: builds from save deck record (+360) and stock (+234) | live: off: 3300 words of the card set keep 4C */
#include "wb/menu.h"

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
typedef struct Deck {
    /* 0x00 */ s16 no;
    /* 0x02 */ s16 cards[25];
    /* 0x34 */ s16 count;
} Deck;

typedef struct SaveCards {
    /* 0x000 */ u8 unk0[0x234];
    /* 0x234 */ s16 stock[CARD_COUNT];
    /* 0x330 */ u8 unk330[0x30];
    /* 0x360 */ Deck deck;
} SaveCards;

void CCardSet_Init(CardSet *self, void *cardInfo, s32 *deckIds, s32 *stockCounts, s32 deckMax);

/* Constructor of a card set from the saved cards: copies the deck and the number of copies in the trunk into
 * plain lists and gives them to CCardSet_Init. deckMax is the highest number of cards in the deck. */
CardSet *CCardSet_ctorDeck(CardSet *self, void *cardInfo, SaveCards *save, s32 deckMax) {
    s32 stockCounts[CARD_COUNT];
    s32 deckIds[35];
    Deck *deck;
    s16 *stock;
    s32 i;

    /* card ids of the deck; places without a card stay -1 */
    memset(deckIds, -1, sizeof(deckIds));
    deck = &save->deck;
    for (i = 0; i < deck->count; i++) {
        if (i < deck->count && deck->cards[i] >= 0) {
            deckIds[i] = deck->cards[i];
        }
    }
    /* copies in the trunk, one number for each card id; values out of range stay -1 */
    memset(stockCounts, -1, sizeof(stockCounts));
    stock = save->stock;
    for (i = 0; i < CARD_COUNT; i++) {
        if (stock[i] >= 0 && stock[i] < CARD_COUNT) {
            stockCounts[i] = stock[i];
        }
    }
    CCardSet_Init(self, cardInfo, deckIds, stockCounts, deckMax);
    return self;
}
