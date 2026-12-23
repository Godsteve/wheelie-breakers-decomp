/* game/menu/title_warning_logo_task_part2.c  0x8011E9F4-0x8011EA7C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CWarningLogoView_dtor(void *self, s32 mode);
s32 CWarningLogo_ctor(void *arg0);
MenuObject *CWarningLogo_dtor(MenuObject *self, s32 mode);
void __dl__FPv(s32 arg0);

/* 8011E9F4 size 0x14 proven: clears */
s32 CWarningLogo_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    return (s32) arg0;
}

/* 8011EA08 size 0x74 proven: frees view */
/* Frees the warning picture screen and its view. The object itself is freed only when mode is above 0. */
MenuObject *CWarningLogo_dtor(MenuObject *self, s32 mode) {
    s32 i;

    if (self != NULL) {
        /* there is only one view */
        for (i = 0; i < 1; i++) {
            if (self->view != NULL) {
                CWarningLogoView_dtor(self->view, 1);
                self->view = NULL;
            }
        }
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
