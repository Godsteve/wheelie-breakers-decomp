/* game/menu/tune_player_edit_task_part2.c  0x80114FB4-0x8011505C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CPlayerEditMenu_Draw(void *arg0);
s32 CPlayerEditMenu_Exec(MenuObject *self);
s32 CPlayerEditMenu_ExecInput(MenuObject *self);
M2C_UNK CPlayerEditView_Draw(s32, s32, u8);
M2C_UNK CRidePreview_Draw(s32);
M2C_UNK MenuData_Draw(s32);
s32 SceneManager_GetLayer(s32, M2C_UNK);
extern s32 g_sceneManager;

/* 80114FB4 size 0x48 tested: returns 0 when finished | live: off: the list does not react to keys */
/* Runs one frame of the "Character Design" menu. Returns 1 while it stays open and 0 when the player has
 * chosen. Only state 1 does something. */
s32 CPlayerEditMenu_Exec(MenuObject *self) {
    s32 result = 1;

    switch (self->state) {
    case 1:
        result = CPlayerEditMenu_ExecInput(self);
        break;
    case 2:
        break;
    }
    return result;
}

/* 80114FFC size 0x60 tested: camera setup and draw | live: off: the design screen is black */
void CPlayerEditMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    CPlayerEditView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
    CRidePreview_Draw(M2C_FIELD(arg0, s32 *, 0x24));
}
