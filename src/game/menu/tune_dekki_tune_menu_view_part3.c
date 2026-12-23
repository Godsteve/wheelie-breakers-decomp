/* game/menu/tune_dekki_tune_menu_view_part3.c  0x800D5A58-0x800D5A64. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDekkiTuneMenuView_SetButtonState(s32 arg0, s32 arg1, s32 arg2);
void CDekkiTuneMenuView_SetCurrentState(void *arg0, s32 arg1);

/* 800D5A58 size 0xC proven: SetButtonState(cursor) */
void CDekkiTuneMenuView_SetCurrentState(void *arg0, s32 arg1) {
    CDekkiTuneMenuView_SetButtonState((s32) arg0, M2C_FIELD(arg0, s32 *, 0x100), arg1);
}
