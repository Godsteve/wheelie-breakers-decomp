/* game/menu/menu_card_info_window_part4.c  0x800D0484-0x800D04A8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void __sinit_card_info_window(void);
extern Vec3f lbl_802A6C88;

/* 800D0484 size 0x24 guess: static init of a vector, no callers | live: ran only where expected */
/* Start-up code of this source file: fills a constant position offset (-20, 0, -80), used to place the NEW mark
 * of the Card Details page. */
void __sinit_card_info_window(void) {
    lbl_802A6C88.x = -20.0f;
    lbl_802A6C88.y = 0.0f;
    lbl_802A6C88.z = -80.0f;
}
