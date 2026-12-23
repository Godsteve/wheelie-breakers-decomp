/* game/menu/cardshop_card_shop_task_part2.c  0x800CB92C-0x800CB980. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CCardShopTask_Init(void *arg0);
void CCardShop_Load(CCardShop *self);
CCardShop *CCardShop_ctor(CCardShop *self);
s32 operator_new(s32 arg0, s32 arg1);

/* 800CB92C size 0x54 proven: vtable slot +30 of RTTI class CCardShopTask */
s32 CCardShopTask_Init(void *arg0) {
    s32 var_r3;

    var_r3 = operator_new(0x60, 1);
    if (var_r3 != 0) {
        var_r3 = CCardShop_ctor((CCardShop *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x18) = var_r3;
    CCardShop_Load((CCardShop *) var_r3);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    return 0;
}
