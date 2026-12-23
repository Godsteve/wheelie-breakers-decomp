/* game/story/menu_profileselectctrl_part2.c  0x800A70D0-0x800A7170. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

M2C_UNK MenuData_Draw(s32);
void ProfileSelectCtrl_Draw(void *arg0);
s32 ProfileSelectCtrl_Input(void *self);
s32 ProfileSelectCtrl_Update(void *self);
M2C_UNK ProfileSelectView_Draw(s32, s32, u8);
s32 SceneManager_GetLayer(s32, M2C_UNK);
extern s32 g_sceneManager;

/* 800A70D0 size 0x48 tested: state machine over Input, called from the task Main; class name invented | live: off returning 1: keys ignored */
/* Runs the profile choice page for one frame. Returns 0 when a button has been chosen, otherwise 1. */
s32 ProfileSelectCtrl_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 0x8)) {
    case 2:
        break;
    case 1:
        result = ProfileSelectCtrl_Input(self);
        break;
    }
    return result;
}

/* 800A7118 size 0x58 tested: forwards to the view while active; class name invented | live: off: black */
void ProfileSelectCtrl_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    ProfileSelectView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x1C));
}
