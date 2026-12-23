/* game/menu/matchup_match_up_recipe_select_4p.c  0x80109728-0x801097DC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpRecipeSelect4P_Load(void);
void CMatchUpRecipeSelect4P_Release(void *arg0);
s32 CMatchUpRecipeSelect4P_ctor(void *arg0);
s32 CMatchUpRecipeSelect4P_dtor(s32 arg0, s32 arg1);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_Load(s32 *arg0);
s32 TextData_Create(void);
void __dl__FPv(s32 arg0);
extern void *gFontMgr;
extern s32 *gMenuData;

/* 80109728 size 0xC proven: clears */
s32 CMatchUpRecipeSelect4P_ctor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x78C) = 0;
    return (s32) arg0;
}

/* 80109734 size 0x54 proven: Release then delete */
s32 CMatchUpRecipeSelect4P_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CMatchUpRecipeSelect4P_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 80109788 size 0x54 proven: font, menu and text loads */
void CMatchUpRecipeSelect4P_Load(void) {
    void *temp_r31;

    temp_r31 = gFontMgr;
    FontMgr_LoadFont(temp_r31, 1);
    FontMgr_LoadFont(temp_r31, 2);
    MenuData_Create();
    MenuData_Load(gMenuData);
    TextData_Create();
    TextData_Create();
}
