/* game/menu/cardshop_card_shop_list__800C97D4.c: CCardShopList_Init. Belongs to game/menu/cardshop_card_shop_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800C97D4 size 0x1B8 tested: reads save words +884 (on sale) and +9dc (new) for 126 cards, builds card set | live: off: card set pointer and arrays not made */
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
typedef struct ShopList {
    CCardSet *cardSet;          /* 0x0 */
    s32 *inShop;                /* 0x4 one word per card */
    u8 *isNew;                  /* 0x8 one byte per card */
} ShopList;
typedef struct SaveSlot {
    u8 unk0[0x884];
    u32 shopCards[4];           /* 0x884 one bit per card that is for sale */
    u8 unk894[0x148];
    u32 newCards[4];            /* 0x9DC one bit per card that was not looked at yet */
} SaveSlot;
extern void *gGameData;
SaveSlot *GameData_GetActiveSlot(void *self);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
CCardSet *CCardSet_ctorArrays(void *self, void *cardInfo, s32 *deckCounts, s32 *stockCounts, s32 deckMax);
void CCardSet_SetSource(CCardSet *self, u8 source);
void CCardSet_SetFilter(CCardSet *self, u8 filter);

/* Prepares the list of the shop: reads from the save slot which cards are on sale and which are new, and makes
 * a card set that contains the cards on sale. */
void CCardShopList_Init(ShopList *self, void *cardInfo) {
    SaveSlot *slot;
    u32 bit;
    u8 word;
    s32 i;
    void *cardSet;

    self->cardSet = NULL;
    slot = GameData_GetActiveSlot(gGameData);
    bit = 1;
    word = 0;
    self->inShop = (s32 *)operator_new_array(CARD_COUNT * sizeof(s32), 1);
    self->isNew = (u8 *)operator_new_array(CARD_COUNT, 1);
    memset(self->inShop, 0, CARD_COUNT * sizeof(s32));
    memset(self->isNew, 0, CARD_COUNT);
    for (i = 0; i < CARD_COUNT; i++) {
        /* One bit per card in both tables. */
        if (bit & slot->shopCards[word]) {
            self->inShop[i] = 1;
        }
        if (bit & slot->newCards[word]) {
            self->isNew[i] = 1;
        }
        bit <<= 1;
        /* The bit has run out of the word: go on with the next word. */
        if (bit == 0) {
            bit = 1;
            word++;
        }
    }
    cardSet = operator_new(sizeof(CardSet), 1);
    if (cardSet != NULL) {
        /* No deck, only the cards on sale count as stock. */
        cardSet = CCardSet_ctorArrays(cardSet, cardInfo, NULL, self->inShop, 25);
    }
    self->cardSet = (CCardSet *)cardSet;
    /* List the stock (1), with all kinds of cards (0). */
    CCardSet_SetSource(self->cardSet, 1);
    CCardSet_SetFilter(self->cardSet, 0);
}
