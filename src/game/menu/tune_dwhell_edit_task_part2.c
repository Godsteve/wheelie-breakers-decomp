/* game/menu/tune_dwhell_edit_task_part2.c  0x801167B4-0x8011685C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CDWhellEditMenu_Draw(void *arg0);
s32 CDWhellEditMenu_Exec(MenuObject *self);
s32 CDWhellEditMenu_ExecInput(MenuObject *self);
M2C_UNK CDWhellEditView_Draw(s32, s32, u8);
M2C_UNK CRidePreview_Draw(s32);
M2C_UNK MenuData_Draw(s32);
s32 SceneManager_GetLayer(s32, M2C_UNK);
extern s32 g_sceneManager;

/* 801167B4 size 0x48 tested: returns 0 when finished | live: off: the list does not react to keys */
/* Runs one frame of the menu. State 1 reads the buttons; other states do nothing. Returns 0 when the menu is
 * finished, else 1. */
s32 CDWhellEditMenu_Exec(MenuObject *self) {
    s32 result = 1;

    switch (self->state) {
    case 1:
        result = CDWhellEditMenu_ExecInput(self);
        break;
    case 2:
        break;
    }
    return result;
}

/* 801167FC size 0x60 tested: camera setup and draw | live: off: the design screen is black */
void CDWhellEditMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    CDWhellEditView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
    CRidePreview_Draw(M2C_FIELD(arg0, s32 *, 0x24));
}
