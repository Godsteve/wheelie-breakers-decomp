/* game/menu/title_konami_logo_task_part3.c  0x800E6A04-0x800E6A8C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CKonamiLogoView_Draw(s32 *arg0, s32 arg1);
void CKonamiLogo_Draw(void *arg0);
s32 CKonamiLogo_Exec(void *arg0);
s32 CKonamiLogo_ExecMain(void *arg0);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
extern s32 *g_sceneManager;

/* 800E6A04 size 0x48 tested: returns 0 when finished | live: off at boot: white screen, no logo, no next task; on again: the KONAMI logo fades in and out and the opening loads */
s32 CKonamiLogo_Exec(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 8);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = CKonamiLogo_ExecMain(arg0);
        break;
    }
    return var_r4;
}

/* 800E6A4C size 0x40 proven: view draw with camera 1 */
void CKonamiLogo_Draw(void *arg0) {
    CKonamiLogoView_Draw(M2C_FIELD(arg0, s32 **, 4), SceneManager_GetLayer(g_sceneManager, 1));
}
