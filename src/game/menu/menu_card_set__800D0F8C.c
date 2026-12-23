/* game/menu/menu_card_set__800D0F8C.c: CCardSet_MoveToDeck. Belongs to game/menu/menu_card_set.c, kept apart because its declarations differ from its neighbours'. */
/* 800D0F8C size 0x1C tested: passes on to CCardSet_StockToDeck | live: off: card stays in the trunk; normal: (0,2) becomes (1,1) */
#include "wb/menu.h"

typedef struct CardSet {
    u8 unk0[0x31DC];
    s32 viewIndex[126]; /* 0x31DC */
} CardSet;
void CCardSet_StockToDeck(CardSet *self, u32 index);

/* Puts a shown card of the stock into the deck. */
void CCardSet_MoveToDeck(CardSet *self, s32 viewNo) {
    if (viewNo != -1) {
        CCardSet_StockToDeck(self, self->viewIndex[viewNo]);
    }
}
