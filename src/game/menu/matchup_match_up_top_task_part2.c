/* game/menu/matchup_match_up_top_task_part2.c  0x8011B9A0-0x8011BA40. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpTopMenu_Draw(void *arg0);
s32 CMatchUpTopMenu_Exec(MenuObject *self);
s32 CMatchUpTopMenu_ExecInput(MenuObject *self);
M2C_UNK CMatchUpTopView_Draw(s32, s32, u8);
M2C_UNK MenuData_Draw(s32);
s32 SceneManager_GetLayer(s32, M2C_UNK);
extern s32 g_sceneManager;

/* 8011B9A0 size 0x48 tested: returns 0 when finished | live: off: no key moves the cursor in the Matchup Mode menu */
/* Runs one frame of the menu. State 1 reads the buttons; other states do nothing. Returns 0 when the menu is
 * finished, else 1. */
s32 CMatchUpTopMenu_Exec(MenuObject *self) {
    s32 result = 1;

    switch (self->state) {
    case 1:
        result = CMatchUpTopMenu_ExecInput(self);
        break;
    case 2:
        break;
    }
    return result;
}

/* 8011B9E8 size 0x58 tested: camera setup and draw | live: off: the whole Matchup Mode menu is black */
void CMatchUpTopMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    CMatchUpTopView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
