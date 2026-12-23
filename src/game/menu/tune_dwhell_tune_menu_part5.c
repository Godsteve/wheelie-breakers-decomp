/* game/menu/tune_dwhell_tune_menu_part5.c  0x800DCDEC-0x800DCE28. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDwhellTuneMenuView_NopDCDEC(void);
void CDwhellTuneMenuView_SetF8(void *arg0, u32 arg1);
void CDwhellTuneMenuView_UpdateHelp(void *arg0);
M2C_UNK MenuData_SetHelpText(s32, s32, void *);
extern s32 gMenuData;

/* 800DCDEC size 0x4 guess: empty function | live: ran only where expected */
void CDwhellTuneMenuView_NopDCDEC(void) {

}

/* 800DCDF0 size 0x18 guess: stores 1 or 2 in +f8 | live: ran only where expected */
void CDwhellTuneMenuView_SetF8(void *arg0, u32 arg1) {
    if ((arg1 <= 2U) && ((s32) arg1 != 0)) {
        M2C_FIELD(arg0, u32 *, 0xF8) = arg1;
    }
}

/* 800DCE08 size 0x20 proven: Menu_SetHelp(help text of cursor) */
void CDwhellTuneMenuView_UpdateHelp(void *arg0) {
    MenuData_SetHelpText(gMenuData, M2C_FIELD((arg0 + ((M2C_FIELD(arg0, s32 *, 0x60) + 2) * 4)), s32 *, 0xE8), arg0);
}
