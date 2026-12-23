/* game/menu/menu_card_set_part3.c  0x800D0C28-0x800D0C6C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardSet_CountCategories(CCardSet *self);
void CCardSet_SetFilter(CCardSet *self, u8 arg1);
void CCardSet_SetSource(CCardSet *self, u8 arg1);

/* 800D0C28 size 0x44 tested: selects deck/stock list (+33f4) and refilters | live: off: left/right does not change between deck and trunk */
void CCardSet_SetSource(CCardSet *self, u8 arg1) {
    if (arg1 < 2U) {
        self->source = arg1;
        CCardSet_SetFilter(self, self->filter);
        CCardSet_CountCategories(self);
    }
}
