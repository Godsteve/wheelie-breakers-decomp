/* game/menu/matchup_match_up_runner_select.c  0x80108618-0x801086CC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpRunnerSelect_Load(void);
void CMatchUpRunnerSelect_Release(void *arg0);
s32 CMatchUpRunnerSelect_ctor(void *arg0);
s32 CMatchUpRunnerSelect_dtor(s32 arg0, s32 arg1);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_Load(s32 *arg0);
s32 TextData_Create(void);
void __dl__FPv(s32 arg0);
extern void *gFontMgr;
extern s32 *gMenuData;

/* 80108618 size 0xC proven: clears */
s32 CMatchUpRunnerSelect_ctor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x3B4) = 0;
    return (s32) arg0;
}

/* 80108624 size 0x54 proven: Release then delete */
s32 CMatchUpRunnerSelect_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CMatchUpRunnerSelect_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 80108678 size 0x54 proven: font, menu and text loads */
void CMatchUpRunnerSelect_Load(void) {
    void *temp_r31;

    temp_r31 = gFontMgr;
    FontMgr_LoadFont(temp_r31, 1);
    FontMgr_LoadFont(temp_r31, 2);
    MenuData_Create();
    MenuData_Load(gMenuData);
    TextData_Create();
    TextData_Create();
}
