/* game/menu/matchup_match_up_entry_part5.c  0x80112F98-0x80112FB8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void __sinit_match_up_entry(void);
extern Vec3f lbl_802A7D20;

/* 80112F98 size 0x20 tested: static init, no callers | live: one call from __init_cpp at boot */
/* Sets the distance between the message window and the controller number when the program starts. */
void __sinit_match_up_entry(void) {
    lbl_802A7D20.x = 0.0f;
    lbl_802A7D20.y = 0.0f;
    lbl_802A7D20.z = -180.0f;
}
