/* game/story/menu_storyctrl_part2.c  0x800B9218-0x800B92B4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void MenuData_Draw(void *arg0);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
void StoryCtrl_Draw(void *arg0);
s32 StoryCtrl_Input(void *self);
s32 StoryCtrl_Update(void *self);
void StoryView_Draw(void *arg0, s32 arg1);
extern s32 *g_sceneManager;

/* 800B9218 size 0x48 tested: state machine over Input, called from the task Main; class name invented | live: off: d-pad and buttons ignored */
/* Runs the controller for one frame. Returns 0 when the screen is to close, else 1. Input is only read in state
 * 1. */
s32 StoryCtrl_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 0xC)) {
    case 2:
        break;
    case 1:
        result = StoryCtrl_Input(self);
        break;
    }
    return result;
}

/* 800B9260 size 0x54 tested: forwards to the view while active; class name invented | live: off: the part of the screen that it draws is gone */
void StoryCtrl_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, void **, 0));
    StoryView_Draw(M2C_FIELD(arg0, void **, 8), SceneManager_GetLayer(g_sceneManager, 0x12));
}
