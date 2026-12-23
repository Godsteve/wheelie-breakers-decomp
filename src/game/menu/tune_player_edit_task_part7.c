/* game/menu/tune_player_edit_task_part7.c  0x8011658C-0x801165D4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CPlayerEditView_GetIndex(void *arg0);
void __sinit_player_edit(void);
extern Vec3f lbl_802A7D60;

/* 8011658C size 0x28 proven: (top + cursor) modulo count */
s32 CPlayerEditView_GetIndex(void *arg0) {
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0xEFC);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xE4);
    temp_r5 = M2C_FIELD(arg0, s32 *, 0xF00);
    temp_r3 = temp_r4 + temp_r0;
    if (temp_r3 >= temp_r5) {
        return (temp_r4 + temp_r0) % temp_r5;
    }
    return temp_r3;
}

/* 801165B4 size 0x20 tested: static init, no callers | live: one call from __init_cpp at boot */
/* Runs once at program start: sets the offset of the NEW mark in the character design list to 20 pixels left of
 * the row. */
void __sinit_player_edit(void) {
    lbl_802A7D60.x = -20.0f;
    lbl_802A7D60.y = 0.0f;
    lbl_802A7D60.z = 0.0f;
}
