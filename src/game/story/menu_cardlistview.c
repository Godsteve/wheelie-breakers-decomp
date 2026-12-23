/* game/story/menu_cardlistview.c  0x800C7CC4-0x800C7D48. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

M2C_UNK CardListView_Clear();
void CardListView_Release(void *arg0);
s32 CardListView_ctor(s32 arg0);
s32 CardListView_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800C7CC4 size 0x30 tested: clears the object | live: off: 100 words of the panel keep the fill value 4C, normally 0 */
s32 CardListView_ctor(s32 arg0) {
    CardListView_Clear();
    return arg0;
}

/* 800C7CF4 size 0x54 tested: Release then delete | live: off: panel not taken apart when the shop is left */
s32 CardListView_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CardListView_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
