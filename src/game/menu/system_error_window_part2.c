/* game/menu/system_error_window_part2.c  0x8011D238-0x8011D258. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CErrorWindow_SetButtonCount(CErrorWindow *self, s32 arg1);
void CErrorWindow_SetButtonText(CErrorWindow *self, s32 arg1, s32 arg2);
void CErrorWindow_SetMessage(CErrorWindow *self, s32 arg1);

/* 8011D238 size 0x8 proven: +88 */
void CErrorWindow_SetButtonCount(CErrorWindow *self, s32 arg1) {
    self->buttonCount = arg1;
}

/* 8011D240 size 0x10 proven: +8c[a1] */
void CErrorWindow_SetButtonText(CErrorWindow *self, s32 arg1, s32 arg2) {
    M2C_FIELD(&self->models[arg1], s32 *, 0x8C) = arg2;
}

/* 8011D250 size 0x8 proven: +94 */
void CErrorWindow_SetMessage(CErrorWindow *self, s32 arg1) {
    self->message = (s8 *) arg1;
}
