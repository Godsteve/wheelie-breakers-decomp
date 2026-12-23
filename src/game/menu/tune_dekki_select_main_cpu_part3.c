/* game/menu/tune_dekki_select_main_cpu_part3.c  0x800F7728-0x800F7794. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_Draw(void *arg0);
void CDekkiRecipeList_Draw(CDekkiRecipeList *self);
void CDekkiSelectMainCpu_Draw(void *arg0);
void MenuData_Draw(void *arg0);
s32 SceneManager_GetLayer(s32 *arg0, s32 arg1);
extern void *gCardInfoWindow;
extern void *gMenuData;
extern s32 *g_sceneManager;

/* 800F7728 size 0x6C proven: vtable slot +10 of RTTI class CDekkiSelectMainCpu */
void CDekkiSelectMainCpu_Draw(void *arg0) {
    s32 temp_r0;

    SceneManager_GetLayer(g_sceneManager, 0x12);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    switch (temp_r0) {                              /* irregular */
    case 0:
        CDekkiRecipeList_Draw(M2C_FIELD(arg0, CDekkiRecipeList **, 4));
        break;
    case 1:
        CCardInfoWindow_Draw(gCardInfoWindow);
        break;
    }
    MenuData_Draw(gMenuData);
}
