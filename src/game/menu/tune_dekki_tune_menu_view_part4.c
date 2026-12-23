/* game/menu/tune_dekki_tune_menu_view_part4.c  0x800D5CA8-0x800D5CEC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDekkiTuneMenuView_UpdateHelp(void *arg0);
M2C_UNK MenuData_SetHelpText(s32, s32, void *);
void __sinit_dekki_tune_menu(void);
extern s32 gMenuData;
extern Vec3f lbl_802A6CB0;

/* 800D5CA8 size 0x20 proven: Menu_SetHelp for cursor item */
void CDekkiTuneMenuView_UpdateHelp(void *arg0) {
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0x100) + 5) * 4)), s32 *, 0x248), arg0);
}

/* 800D5CC8 size 0x24 guess: static init, no callers | live: ran only where expected */
/* Start-up code of this source file: fills a constant position offset (-140, 0, 17), used to place the NEW mark
 * of the deck tuning menu. */
void __sinit_dekki_tune_menu(void) {
    lbl_802A6CB0.x = -140.0f;
    lbl_802A6CB0.y = 0.0f;
    lbl_802A6CB0.z = 17.0f;
}
