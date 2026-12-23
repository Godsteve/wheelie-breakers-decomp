/* game/menu/matchup_match_up_race_settings.c  0x800F9320-0x800F93D8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpRaceSettings_Load(void);
void CMatchUpRaceSettings_Release(void *arg0);
s32 CMatchUpRaceSettings_ctor(void *arg0);
s32 CMatchUpRaceSettings_dtor(s32 arg0, s32 arg1);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_Load(s32 *arg0);
s32 TextData_Create(void);
void __dl__FPv(s32 arg0);
extern void *gFontMgr;
extern s32 *gMenuData;

/* 800F9320 size 0x10 proven: clears */
s32 CMatchUpRaceSettings_ctor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x19C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1A0) = 0;
    return (s32) arg0;
}

/* 800F9330 size 0x54 proven: Release then delete */
s32 CMatchUpRaceSettings_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        CMatchUpRaceSettings_Release((void *) arg0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 800F9384 size 0x54 proven: font, menu and text loads */
void CMatchUpRaceSettings_Load(void) {
    void *temp_r31;

    temp_r31 = gFontMgr;
    FontMgr_LoadFont(temp_r31, 1);
    FontMgr_LoadFont(temp_r31, 2);
    MenuData_Create();
    MenuData_Load(gMenuData);
    TextData_Create();
    TextData_Create();
}
