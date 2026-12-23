/* game/menu/cardshop_card_shop_part5.c  0x800CAE40-0x800CAEB4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_Draw(void *arg0);
void CCardShop_Draw(CCardShop *self);
void CCardShop_DrawList(CCardShop *self);
void CYesNoWindow_Draw(void *arg0);
void MenuData_Draw(void *arg0);
extern void *gCardInfoWindow;

/* 800CAE40 size 0x74 tested: state based draw and menu frame | live: off: shop gone */
/* Draws the shop: the list, the card window or the dialog, depending on the state, and always the menu frame. */
void CCardShop_Draw(CCardShop *self) {
    switch (self->state) {
    case 2:
        CCardShop_DrawList(self);
        break;
    case 3:
        CCardInfoWindow_Draw(gCardInfoWindow);
        break;
    case 4:
    case 5:
    case 6:
        CYesNoWindow_Draw(self->dialog);
        break;
    }
    MenuData_Draw(self->menuCommon);
}
