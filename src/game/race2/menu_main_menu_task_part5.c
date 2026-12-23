/* game/race2/menu_main_menu_task_part5.c  0x8008B9A8-0x8008BA50. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

M2C_UNK MainMenuDisp_Draw(s32, s32);
void MainMenu_Draw(void *arg0);
s32 MainMenu_Update(void *self);
s32 MainMenu_UpdateSelect(void *self);
M2C_UNK MenuData_Draw(s32);
M2C_UNK MenuData_SetTitle(s32, s32);
s32 SceneManager_GetLayer(s32, M2C_UNK);
extern s32 g_sceneManager;

/* 8008B9A8 size 0x48 proven: state update */
/* Runs the main menu for one frame. Returns 0 when an entry has been chosen, otherwise 1. */
s32 MainMenu_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 8)) {
    case 2:
        break;
    case 1:
        result = MainMenu_UpdateSelect(self);
        break;
    }
    return result;
}

/* 8008B9F0 size 0x60 proven: forwards draw */
void MainMenu_Draw(void *arg0) {
    MenuData_SetTitle(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14));
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    MainMenuDisp_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12));
}
