/* game/menu/cardshop_card_shop_list__800C99FC.c: CCardShopList_IsNew. Belongs to game/menu/cardshop_card_shop_list.c, kept apart because its declarations differ from its neighbours'. */
/* 800C99FC size 0x1C tested: returns new-flag byte of card | live: =1: NEW marks on every row */
#include "wb/menu.h"

typedef struct CardShopList {
    CCardSet *cardSet;
    s32 *ids;
    u8 *isNew;      /* 0x8: one flag per card */
} CardShopList;

/* Returns 1 when the card is new in the shop. Card ids of 126 and above are never new. */
s32 CCardShopList_IsNew(CardShopList *self, u8 cardId) {
    if (cardId >= 126) {
        return 0;
    }
    return self->isNew[cardId];
}
