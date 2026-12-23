/* game/story/menu_profiledatactrl_part2.c  0x800A90F4-0x800A9190. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void MenuData_Draw(void *arg0);
void ProfileDataCtrl_Draw(void *arg0);
s32 ProfileDataCtrl_Input(void *arg0);
s32 ProfileDataCtrl_Update(void *arg0);
void ProfileDataView_Draw(void *arg0, s32 arg1);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
extern s32 *g_sceneManager;

/* 800A90F4 size 0x48 tested: state machine over Input, called from the task Main; class name invented | live: off returning 1: keys ignored */
s32 ProfileDataCtrl_Update(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = ProfileDataCtrl_Input(arg0);
        break;
    }
    return var_r4;
}

/* 800A913C size 0x54 tested: forwards to the view while active; class name invented | live: off: black */
void ProfileDataCtrl_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, void **, 0));
    ProfileDataView_Draw(M2C_FIELD(arg0, void **, 4), SceneManager_GetLayer(g_sceneManager, 0x12));
}
