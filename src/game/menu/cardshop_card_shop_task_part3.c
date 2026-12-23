/* game/menu/cardshop_card_shop_task_part3.c  0x800CBA20-0x800CBA48. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CCardShopTask_Draw(void *arg0);
void CCardShop_Draw(CCardShop *self);

/* 800CBA20 size 0x28 proven: vtable slot +68 of RTTI class CCardShopTask */
s32 CCardShopTask_Draw(void *arg0) {
    CCardShop_Draw(M2C_FIELD(arg0, CCardShop **, 0x18));
    return 0;
}
