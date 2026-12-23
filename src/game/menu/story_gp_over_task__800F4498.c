/* game/menu/story_gp_over_task__800F4498.c: CGPOverTask_Init. Belongs to game/menu/story_gp_over_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F4498 size 0x10C proven: vtable slot +30 of RTTI class CGPOverTask */
#include "wb/menu.h"

extern s32 lbl_80274188[][6]; /* layout for each grand prix, picked at random */
extern void *gGameData;
extern void *gMenuData;
extern void *gTextData;
extern void *gFontMgr;
s32 rand(void);
s32 GameData_GetGrandPrix(void *self);
void *operator_new(u32 size, s32 heap);
void *CGPOverMenu_ctor(void *self, s32 layoutType);
void MenuData_Create(void);
void MenuData_LoadWithBgm(void *self);
s32 TextData_Create(void);
void TextData_Load(void *self);
void FontMgr_LoadFont(void *self, s32 font);
void *CGameOverFile_ctor(void *self, s32 layoutType);
void CGameOverFile_Load(void *self);

typedef struct GPOverTask {
    /* 0x0 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ s32 step;
    /* 0x1C */ void *menu;
    /* 0x20 */ void *menuCommon;
    /* 0x24 */ void *file;  /* CGameOverFile */
} GPOverTask;

/* Prepares the window after a lost Grand Prix race. Picks one of six characters for this cup at random, creates
 * the menu and starts loading the menu files, texts, fonts and the pictures of that character. Always returns
 * 0. */
s32 CGPOverTask_Init(GPOverTask *self) {
    s32 grandPrix = GameData_GetGrandPrix(gGameData);
    /* the table has six characters per cup, numbered from 1 */
    const s32 pick = rand() % 6;
    const s32 layoutType = lbl_80274188[grandPrix][pick] - 1;
    void *menu;
    void *file;

    self->step = 0;
    menu = operator_new(0x24, 0);
    if (menu != NULL) {
        menu = CGPOverMenu_ctor(menu, layoutType);
    }
    self->menu = menu;
    /* load the common menu files if they are not there yet */
    if (gMenuData == NULL) {
        MenuData_Create();
        MenuData_LoadWithBgm(gMenuData);
    }
    self->menuCommon = gMenuData;
    TextData_Create();
    TextData_Load(gTextData);
    FontMgr_LoadFont(gFontMgr, 1);
    FontMgr_LoadFont(gFontMgr, 2);
    /* window picture and the picture of the chosen character */
    file = operator_new(0x10, 0);
    if (file != NULL) {
        file = CGameOverFile_ctor(file, layoutType);
    }
    self->file = file;
    CGameOverFile_Load(self->file);
    return 0;
}
