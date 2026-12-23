/* game/menu/cardshop_card_shop_part4.c  0x800CA684-0x800CA690. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 ResNode_ctor(s32 *arg0);

/* 800CA684 size 0xC likely: sets one word to 0, passed to construct_new_array for node arrays | live: ran only where expected */
s32 ResNode_ctor(s32 *arg0) {
    *arg0 = 0;
    return (s32) arg0;
}
