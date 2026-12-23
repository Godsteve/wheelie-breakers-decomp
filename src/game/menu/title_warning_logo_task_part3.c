/* game/menu/title_warning_logo_task_part3.c  0x8011EB40-0x8011EBC8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CWarningLogoView_Draw(s32 *arg0, s32 arg1);
void CWarningLogo_Draw(void *arg0);
s32 CWarningLogo_Exec(void *arg0);
s32 CWarningLogo_ExecMain(void *arg0);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
extern s32 *g_sceneManager;

/* 8011EB40 size 0x48 proven: 0 when finished */
s32 CWarningLogo_Exec(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 8);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = CWarningLogo_ExecMain(arg0);
        break;
    }
    return var_r4;
}

/* 8011EB88 size 0x40 proven: view draw */
void CWarningLogo_Draw(void *arg0) {
    CWarningLogoView_Draw(M2C_FIELD(arg0, s32 **, 4), SceneManager_GetLayer(g_sceneManager, 1));
}
