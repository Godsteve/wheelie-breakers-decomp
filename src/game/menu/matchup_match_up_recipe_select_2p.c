/* game/menu/matchup_match_up_recipe_select_2p.c  0x801071A0-0x80107254. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpRecipeSelect2P_Load(void);
void CMatchUpRecipeSelect2P_Release(void *arg0);
s32 CMatchUpRecipeSelect2P_ctor(void *arg0);
s32 CMatchUpRecipeSelect2P_dtor(s32 arg0, s32 arg1);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_Load(s32 *arg0);
s32 TextData_Create(void);
void __dl__FPv(s32 arg0);
extern void *gFontMgr;
extern s32 *gMenuData;

/* 801071A0 size 0xC proven: clears */
s32 CMatchUpRecipeSelect2P_ctor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x374) = 0;
    return (s32) arg0;
}

/* 801071AC size 0x54 proven: Release then delete */
s32 CMatchUpRecipeSelect2P_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CMatchUpRecipeSelect2P_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 80107200 size 0x54 proven: font, menu and text loads */
void CMatchUpRecipeSelect2P_Load(void) {
    void *temp_r31;

    temp_r31 = gFontMgr;
    FontMgr_LoadFont(temp_r31, 1);
    FontMgr_LoadFont(temp_r31, 2);
    MenuData_Create();
    MenuData_Load(gMenuData);
    TextData_Create();
    TextData_Create();
}
