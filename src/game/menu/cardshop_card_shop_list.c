/* game/menu/cardshop_card_shop_list.c  0x800C9708-0x800C97D4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CCardSet_dtor(CCardSet *self, s32 arg1);
M2C_UNK CCardShopList_Init();
s32 CCardShopList_ctor(s32 arg0);
void *CCardShopList_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
void operator_delete_array(s32 arg0);

/* 800C9708 size 0x30 tested: 0xc byte object, calls Init | live: off: card set pointer and arrays not made */
s32 CCardShopList_ctor(s32 arg0) {
    CCardShopList_Init();
    return arg0;
}

/* 800C9738 size 0x9C tested: frees card set and two flag arrays | live: off: object not taken apart */
void *CCardShopList_dtor(void *arg0, s32 arg1) {
    CCardSet *temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, CCardSet **, 0);
        if (temp_r3 != NULL) {
            CCardSet_dtor(temp_r3, 1);
            M2C_FIELD(arg0, CCardSet **, 0) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_r3_2 != 0) {
            operator_delete_array(temp_r3_2);
            M2C_FIELD(arg0, s32 *, 4) = 0;
        }
        temp_r3_3 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_r3_3 != 0) {
            operator_delete_array(temp_r3_3);
            M2C_FIELD(arg0, s32 *, 8) = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
