/* game/menu/tune_dwhell_tune_menu_part2.c  0x800DC250-0x800DC2B0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_DeleteInstance(void);
void *CDwhellTuneMenuView_dtor(void *arg0, s32 arg1);
void CDwhellTuneMenu_Release(void *arg0);

/* 800DC250 size 0x60 proven: vtable slot +14 of RTTI class CDwhellTuneMenu */
void CDwhellTuneMenu_Release(void *arg0) {
    void *temp_r0;

    temp_r0 = M2C_FIELD(arg0, void **, 0x14);
    if (temp_r0 != NULL) {
        CDwhellTuneMenuView_dtor(temp_r0, 1);
        M2C_FIELD(arg0, void **, 0x14) = NULL;
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    CCardInfoWindow_DeleteInstance();
    M2C_FIELD(arg0, s8 *, 6) = 0;
}
