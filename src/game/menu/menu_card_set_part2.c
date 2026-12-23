/* game/menu/menu_card_set_part2.c  0x800D0670-0x800D06B0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CCardSet_dtor(CCardSet *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800D0670 size 0x40 proven: delete only */
s32 CCardSet_dtor(CCardSet *self, s32 arg1) {
    if ((self != NULL) && (arg1 > 0)) {
        __dl__FPv((s32) self);
    }
    return (s32) self;
}
