/* game/menu/menu_card_set_part4.c  0x800D0DC8-0x800D0E44. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CCardSet_GetCategoryCount(CCardSet *self, s32 arg1);
s32 CCardSet_GetDeckCount(CCardSet *self, s32 arg1);
s32 CCardSet_GetStockCount(CCardSet *self, s32 arg1);

/* 800D0DC8 size 0x20 tested: returns entry+4 of card | live: returns the number shown behind the deck mark; =5 shows 5 */
s32 CCardSet_GetDeckCount(CCardSet *self, s32 arg1) {
    if (arg1 >= 0x7E) {
        return 0;
    }
    return self->entries[arg1].inDeck;
}

/* 800D0DE8 size 0x20 tested: returns entry+8 of card | live: returns the number shown behind the trunk mark; =4 shows 4 */
s32 CCardSet_GetStockCount(CCardSet *self, s32 arg1) {
    if (arg1 >= 0x7E) {
        return 0;
    }
    return self->entries[arg1].inStock;
}

/* 800D0E08 size 0x20 proven: returns +33e4[a1] */
s32 CCardSet_GetCategoryCount(CCardSet *self, s32 arg1) {
    if (arg1 >= 4) {
        return 0;
    }
    return self->categoryCount[arg1];
}

/* 800D0E28 size 0x1C tested: passes on to CCardSet_DeckToStock | live: off: card stays in the deck; normal: (2,0) becomes (1,1) */
typedef struct CardSet {
    u8 unk0[0x31DC];
    s32 viewIndex[126]; /* 0x31DC */
} CardSet;
void CCardSet_DeckToStock(CardSet *self, u32 index);

/* Puts a shown card of the deck back into the stock. */
void CCardSet_MoveToStock(CardSet *self, s32 viewNo) {
    if (viewNo != -1) {
        CCardSet_DeckToStock(self, self->viewIndex[viewNo]);
    }
}
