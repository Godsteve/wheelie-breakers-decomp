/* game/menu/tune_keybord_dwhell_task_part2.c  0x80117F44-0x80117FE4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CKeyboardWindow_Draw(s32, s32, u8);
void CKeybordDwhellMenu_Draw(void *arg0);
s32 CKeybordDwhellMenu_Exec(void *arg0);
s32 CKeybordDwhellMenu_ExecInput(void *arg0);
M2C_UNK MenuData_Draw(s32);
s32 SceneManager_GetLayer(s32, M2C_UNK);
extern s32 g_sceneManager;

/* 80117F44 size 0x48 tested: returns 0 when finished | live: off: no key works in the Duel Runner Entry keyboard */
s32 CKeybordDwhellMenu_Exec(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 8);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = CKeybordDwhellMenu_ExecInput(arg0);
        break;
    }
    return var_r4;
}

/* 80117F8C size 0x58 tested: camera setup and draw | live: off: the keyboard screen is black */
void CKeybordDwhellMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    CKeyboardWindow_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
