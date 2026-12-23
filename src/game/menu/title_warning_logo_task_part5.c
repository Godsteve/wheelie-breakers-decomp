/* game/menu/title_warning_logo_task_part5.c  0x8011EFB0-0x8011F17C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CLwTask_ctor(CLwTask *self, s32 arg1);
void *CLwTask_dtor(void *arg0, s32 arg1);
s32 CWarningLogoFile_GetData(s32 arg0, s32 arg1);
s32 CWarningLogoFile_IsLoaded(s32 *arg0);
void CWarningLogoFile_Load(void *arg0);
void CWarningLogoFile_Update(void *arg0);
s32 CWarningLogoFile_ctor(void *arg0);
void *CWarningLogoFile_dtor(void *self, s32 mode);
s32 CWarningLogoTask_Init(void *arg0);
MenuTask *CWarningLogoTask_ctor(MenuTask *self, s32 priority);
MenuTask *CWarningLogoTask_dtor(MenuTask *self, s32 mode);
s32 CWarningLogo_ctor(void *arg0);
void *CWarningLogo_dtor(void *self, s32 mode);
s32 File_GetData(void *arg0);
s32 File_IsLoaded(void *arg0);
void __dl__FPv(s32 arg0);
extern void *__vt__CWarningLogoTask[];
s32 operator_new(s32 arg0, s32 arg1);

/* 8011EFB0 size 0x4C proven: state 1 to 2 when ready */
void CWarningLogoFile_Update(void *arg0) {
    if (((s32) M2C_FIELD(arg0, s32 *, 0) == 1) && (File_IsLoaded(M2C_FIELD(arg0, void **, 4)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0) = 2;
    }
}

/* 8011EFFC size 0x14 proven: state == 2 */
s32 CWarningLogoFile_IsLoaded(s32 *arg0) {
    return (*arg0 - 2) == 0;
}

/* 8011F010 size 0x10 proven: File_GetPtr */
s32 CWarningLogoFile_GetData(s32 arg0, s32 arg1) {
    return File_GetData(M2C_FIELD((arg0 + (arg1 * 4)), void **, 4));
}

/* 8011F020 size 0x48 proven: writes RTTI vtable of CWarningLogoTask */
/* Sets up the task of the screen that says that an extension controller is required. */
MenuTask *CWarningLogoTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CWarningLogoTask;
    self->menu = NULL;
    self->menuCommon = NULL;
    return self;
}

/* 8011F068 size 0xA4 proven: vtable slot +08 of RTTI class CWarningLogoTask */
/* Frees the warning task with its picture and its file. The task itself is freed only when mode is above 0. */
MenuTask *CWarningLogoTask_dtor(MenuTask *self, s32 mode) {
    if (self != NULL) {
        self->base.vtable = __vt__CWarningLogoTask;
        if (self->menu != NULL) {
            CWarningLogo_dtor(self->menu, 1);
            self->menu = NULL;
        }
        if (self->menuCommon != NULL) {
            CWarningLogoFile_dtor(self->menuCommon, 1);
            self->menuCommon = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 8011F10C size 0x70 proven: vtable slot +30 of RTTI class CWarningLogoTask */
s32 CWarningLogoTask_Init(void *arg0) {
    s32 var_r3;
    s32 var_r3_2;

    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    var_r3 = operator_new(0x2C, 0);
    if (var_r3 != 0) {
        var_r3 = CWarningLogo_ctor((void *) var_r3);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = var_r3;
    var_r3_2 = operator_new(8, 0);
    if (var_r3_2 != 0) {
        var_r3_2 = CWarningLogoFile_ctor((void *) var_r3_2);
    }
    M2C_FIELD(arg0, s32 *, 0x20) = var_r3_2;
    CWarningLogoFile_Load((void *) var_r3_2);
    return 0;
}
