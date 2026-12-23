/* game/menu/save_wii_remote_save_part5.c  0x800E17C4-0x800E17E0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void __sinit_wii_remote_save(void);
extern Vec3f lbl_802A6CD0;

/* 800E17C4 size 0x1C tested: static init of zero vector | live: one call from __init_cpp at boot */
/* Start-up code of this source file: sets a constant position offset of the "write to Wii Remote" screen to
 * zero. */
void __sinit_wii_remote_save(void) {
    lbl_802A6CD0.x = 0.0f;
    lbl_802A6CD0.y = 0.0f;
    lbl_802A6CD0.z = 0.0f;
}
