/* game/menu/matchup_match_up_opponent.c  0x800F4E5C-0x800F4F20. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpOpponentSelect_Load(void);
void CMatchUpOpponentSelect_Release(void *arg0);
s32 CMatchUpOpponentSelect_ctor(void *arg0);
s32 CMatchUpOpponentSelect_dtor(s32 arg0, s32 arg1);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_Load(s32 *arg0);
s32 TextData_Create(void);
void __dl__FPv(s32 arg0);
extern void *gFontMgr;
extern s32 *gMenuData;

/* 800F4E5C size 0x1C proven: clears */
s32 CMatchUpOpponentSelect_ctor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x354) = 0;
    M2C_FIELD(arg0, s8 *, 0x4F8) = 0;
    M2C_FIELD(arg0, s8 *, 0x4F9) = 0;
    M2C_FIELD(arg0, s16 *, 0x4FA) = 0;
    M2C_FIELD(arg0, s32 *, 0x4E8) = 0;
    return (s32) arg0;
}

/* 800F4E78 size 0x54 proven: Release then delete */
s32 CMatchUpOpponentSelect_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CMatchUpOpponentSelect_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 800F4ECC size 0x54 proven: font, menu and text loads */
void CMatchUpOpponentSelect_Load(void) {
    void *temp_r31;

    temp_r31 = gFontMgr;
    FontMgr_LoadFont(temp_r31, 1);
    FontMgr_LoadFont(temp_r31, 2);
    MenuData_Create();
    MenuData_Load(gMenuData);
    TextData_Create();
    TextData_Create();
}
