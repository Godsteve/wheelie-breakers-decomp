/* game/menu/title_warning_logo_task.c  0x8011E8A0-0x8011E980. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CWarningLogoFile_GetData(s32 arg0, s32 arg1);
void CWarningLogoView_Create(s32 *arg0, s32 arg1, s32 arg2);
void CWarningLogoView_Reset(void);
void CWarningLogoView_ctor(void);
s32 *CWarningLogoView_dtor(s32 *arg0, s32 arg1);
void Model_SetAlpha(void *arg0, s8 arg1);
void *Model_ctorFile(void *arg0, s32 arg1, s32 arg2);
void *Model_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 8011E8A0 size 0x4 proven: empty */
void CWarningLogoView_ctor(void) {

}

/* 8011E8A4 size 0x6C proven: frees model */
s32 *CWarningLogoView_dtor(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg0 != NULL) {
        temp_r3 = *arg0;
        if (temp_r3 != 0) {
            Model_dtor((void *) temp_r3, 1);
            *arg0 = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 8011E910 size 0x6C proven: model from file */
void CWarningLogoView_Create(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_r31;
    s32 var_r3;

    temp_r31 = CWarningLogoFile_GetData(arg1, arg2);
    var_r3 = operator_new(0x34, 0);
    if (var_r3 != 0) {
        var_r3 = Model_ctorFile((void *) var_r3, temp_r31, 0);
    }
    *arg0 = var_r3;
    Model_SetAlpha((void *) var_r3, 0);
}

/* 8011E97C size 0x4 guess: empty | live: ran only where expected */
void CWarningLogoView_Reset(void) {

}
