/* game/menu/tune_dwhell_edit_task.c  0x801165D4-0x8011669C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CDWhellEditMenu_ctor(void *arg0);
void *CDWhellEditMenu_dtor(void *arg0, s32 arg1);
void *CDWhellEditView_dtor(void *arg0, s32 arg1);
void *CRidePreview_dtor(void *arg0, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 801165D4 size 0x24 tested: clears members | live: one call each time the screen opens, the object goes to Start, Exec, Draw and the dtor */
s32 CDWhellEditMenu_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    return (s32) arg0;
}

/* 801165F8 size 0xA4 tested: frees members then delete | live: one call when the screen is left, same object, delete flag 1 */
void *CDWhellEditMenu_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            CDWhellEditView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3_2 != NULL) {
            MenuDialogOk_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x24);
        if (temp_r3_3 != NULL) {
            CRidePreview_dtor(temp_r3_3, 1);
            M2C_FIELD(arg0, void **, 0x24) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
