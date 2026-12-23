/* game/menu/title_warning_logo_task_part4.c  0x8011EE8C-0x8011EF08. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CWarningLogoFile_ctor(void *arg0);
void *CWarningLogoFile_dtor(void *arg0, s32 arg1);
void *File_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8011EE8C size 0x10 proven: clears */
s32 CWarningLogoFile_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    return (s32) arg0;
}

/* 8011EE9C size 0x6C proven: frees file */
void *CWarningLogoFile_dtor(void *arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            File_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
