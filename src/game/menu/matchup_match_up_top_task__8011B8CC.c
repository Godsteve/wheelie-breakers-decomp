/* game/menu/matchup_match_up_top_task__8011B8CC.c: CMatchUpTopMenu_Start. Belongs to game/menu/matchup_match_up_top_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011B8CC size 0xD4 tested: title and view creation | live: one call when Matchup Mode opens, before the first Exec; sets title and view */
#include "wb/menu.h"

void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *textData, s32 file, s32 group, s32 name);
void MenuData_SetTitle(void *menuData, const char *title);
void MenuData_SetHelpText(void *menuData, const char *text);
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1810[1];
extern s32 lbl_803B2060[1];
extern s32 lbl_803B1814[1];
void *CMatchUpTopView_ctor(void *view);
void CMatchUpTopView_Create(void *view, void *menuCommon);
void CMatchUpTopView_Reset(void *view);
extern u8 *gGameData;
typedef struct CMatchUpTopMenu {
    MenuObject base;

} CMatchUpTopMenu;

/* Opens the match-up top menu, where the number of players is chosen, once its files are loaded. */
void CMatchUpTopMenu_Start(CMatchUpTopMenu *self, void *menuCommon) {
    void *view;
    void *textData;
    s32 i;

    /* nothing decided yet */
    ((u8 *)self)[0x21] = 0;
    self->base.menuCommon = menuCommon;
    self->base.visible = 1;
    /* the title text */
    textData = gTextData;
    if (textData != NULL) {
        for (i = 0; i < 1; i++) {
            (&self->base.title)[i] = TextData_GetText(textData, lbl_803B1810[i], lbl_803B2060[i], lbl_803B1814[i]);
        }
    }
    MenuData_SetTitle(self->base.menuCommon, self->base.title);
    MenuData_SetHelpText(self->base.menuCommon, NULL);
    view = operator_new(0x2E4, 0);
    if (view != NULL) {
        view = CMatchUpTopView_ctor(view);
    }
    self->base.view = view;
    CMatchUpTopView_Create(view, self->base.menuCommon);
    CMatchUpTopView_Reset(self->base.view);
    /* start with the number of players chosen last time */
    self->base.result = *(s32 *)(gGameData + 0x353C);
    self->base.unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->base.unk10 = 0;
    /* state 1: read the buttons */
    self->base.state = 1;
}
