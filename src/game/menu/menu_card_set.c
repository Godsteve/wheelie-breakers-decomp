/* game/menu/menu_card_set.c  0x800D04A8-0x800D04D8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CCardSet_Init();
s32 CCardSet_ctorArrays(s32 arg0);

/* 800D04A8 size 0x30 tested: 0x33f8 object, forwards deck list and stock counts to Init | live: off: 3300 words of the card set keep 4C */
s32 CCardSet_ctorArrays(s32 arg0) {
    CCardSet_Init();
    return arg0;
}
