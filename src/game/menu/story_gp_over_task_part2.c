/* game/menu/story_gp_over_task_part2.c  0x800F41D4-0x800F426C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CGPOverMenu_Draw(void *arg0);
s32 CGPOverMenu_Exec(void *arg0);
s32 CGPOverMenu_ExecInput(void *arg0);
M2C_UNK CGPOverView_Draw(s32, s32, u8);
s32 SceneManager_GetLayer(s32, M2C_UNK);
extern s32 g_sceneManager;

/* 800F41D4 size 0x48 tested: returns 0 when finished | live: off (returns 1): OK does nothing, the screen stays; on: OK leaves it */
s32 CGPOverMenu_Exec(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 8);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = CGPOverMenu_ExecInput(arg0);
        break;
    }
    return var_r4;
}

/* 800F421C size 0x50 tested: camera setup and draw | live: off: black screen */
void CGPOverMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    CGPOverView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x1C));
}
