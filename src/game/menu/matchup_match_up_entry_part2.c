/* game/menu/matchup_match_up_entry_part2.c  0x80110174-0x801101C4. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CMatchUpEntry_Load(void);
void FontMgr_LoadFont(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_Load(s32 *arg0);
s32 TextData_Create(void);
extern void *gFontMgr;
extern s32 *gMenuData;

/* 80110174 size 0x50 proven: font, menu and text loads */
void CMatchUpEntry_Load(void) {
    void *temp_r31;

    temp_r31 = gFontMgr;
    FontMgr_LoadFont(temp_r31, 1);
    FontMgr_LoadFont(temp_r31, 2);
    MenuData_Create();
    MenuData_Load(gMenuData);
    TextData_Create();
}
