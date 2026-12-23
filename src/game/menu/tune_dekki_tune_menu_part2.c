/* game/menu/tune_dekki_tune_menu_part2.c  0x800D6A94-0x800D6B48. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_DeleteInstance(void);
s32 CCardSet_dtor(CCardSet *self, s32 arg1);
void *CDekkiTuneMenuView_dtor(void *arg0, s32 arg1);
void CDekkiTuneMenu_Release(void *arg0);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void *MenuDialogYesNo_dtor(void *arg0, s32 arg1);

/* 800D6A94 size 0xB4 proven: vtable slot +14 of RTTI class CDekkiTuneMenu */
void CDekkiTuneMenu_Release(void *arg0) {
    CCardSet *temp_r3;
    void *temp_r0;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r0 = M2C_FIELD(arg0, void **, 0x18);
    if (temp_r0 != NULL) {
        CDekkiTuneMenuView_dtor(temp_r0, 1);
        M2C_FIELD(arg0, void **, 0x18) = NULL;
    }
    temp_r3 = M2C_FIELD(arg0, CCardSet **, 0x10);
    if (temp_r3 != NULL) {
        CCardSet_dtor(temp_r3, 1);
        M2C_FIELD(arg0, CCardSet **, 0x10) = NULL;
    }
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    CCardInfoWindow_DeleteInstance();
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x3C);
    if (temp_r3_2 != NULL) {
        MenuDialogYesNo_dtor(temp_r3_2, 1);
        M2C_FIELD(arg0, void **, 0x3C) = NULL;
    }
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x44);
    if (temp_r3_3 != NULL) {
        MenuDialogOk_dtor(temp_r3_3, 1);
        M2C_FIELD(arg0, void **, 0x44) = NULL;
    }
    M2C_FIELD(arg0, s8 *, 7) = 0;
}
