/* game/menu/story_gp_over_task__800F4104.c: CGPOverMenu_Start. Belongs to game/menu/story_gp_over_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800F4104 size 0xD0 tested: title and view creation | live: one call when loading is done, before the first Exec; it makes the view and the picture appears */
#include "wb/menu.h"

s32 TextData_GetText(void *arg0, s32 arg1, s32 arg2, s32 arg3);
typedef struct GPOverMenu {
    /* 0x0 */ void *menuCommon;
    /* 0x4 */ void *view;
    /* 0x8 */ s32 state;
    /* 0xC */ s32 unkC;
    /* 0x10 */ s32 result; /* cursor returned by the view */
    /* 0x14 */ u8 unk14;
    /* 0x18 */ const char *title;
    /* 0x1C */ u8 visible;
    /* 0x20 */ s32 layoutType;
} GPOverMenu;

extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B16A0[1];
extern s32 lbl_803B2020[1];
extern s32 lbl_803B16A4[1];
void MenuData_SetTitle(void *menuCommon, const char *title);
void MenuData_SetHelpText(void *menuCommon, const char *text);
void *operator_new(u32 size, s32 heap);
void *CGPOverView_ctor(void *view, s32 layoutType);

/* Opens the window after a lost Grand Prix race: looks up its title text, clears title and help text of the
 * menu frame, creates the view and shows it. menuCommon is the common menu data, gameOverFile holds the window
 * and character pictures. */
void CGPOverMenu_Start(GPOverMenu *self, void *menuCommon, void *gameOverFile) {
    void *view;
    s32 i;

    self->menuCommon = menuCommon;
    self->visible = 1;
    /* title text; the table has one entry */
    if (gTextData != NULL) {
        for (i = 0; i < 1; i++) {
            self->title = (const char *) TextData_GetText((void *) gTextData, lbl_803B16A0[i], lbl_803B2020[i], lbl_803B16A4[i]);
        }
    }
    /* no title and no help line in the menu frame */
    MenuData_SetTitle(self->menuCommon, NULL);
    MenuData_SetHelpText(self->menuCommon, NULL);
    /* make the view and load its pictures */
    view = operator_new(0xEC, 0);
    if (view != NULL) {
        view = CGPOverView_ctor(view, self->layoutType);
    }
    self->view = view;
    CGPOverView_Create(self->view, self->menuCommon, gameOverFile);
    CGPOverView_Reset(self->view);
    /* start values of the menu */
    self->result = 0;
    self->unk14 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->unkC = 0;
    self->state = 1;
}
