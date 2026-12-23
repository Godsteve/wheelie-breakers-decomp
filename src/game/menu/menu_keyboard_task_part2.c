/* game/menu/menu_keyboard_task_part2.c  0x800EDF9C-0x800EE03C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

M2C_UNK CKeyboardWindow_Draw(s32, s32, u8);
void CKeybord_Draw(void *arg0);
s32 CKeybord_Exec(CKeybord *self);
s32 CKeybord_ExecInput(CKeybord *self);
M2C_UNK MenuData_Draw(s32);
s32 SceneManager_GetLayer(s32, M2C_UNK);
extern s32 g_sceneManager;

/* 800EDF9C size 0x48 proven: returns 0 when finished */
s32 CKeybord_Exec(CKeybord *self) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(self, s32 *, 8);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = CKeybord_ExecInput(self);
        break;
    }
    return var_r4;
}

/* 800EDFE4 size 0x58 proven: frame and keyboard window */
void CKeybord_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    CKeyboardWindow_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
