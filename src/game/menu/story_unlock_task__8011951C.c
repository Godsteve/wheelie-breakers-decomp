/* game/menu/story_unlock_task__8011951C.c: CUnLockMenu_Start. Belongs to game/menu/story_unlock_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011951C size 0xCC proven: title 12.0.1225, creates view */
#include "wb/menu.h"

void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *textData, s32 file, s32 group, s32 name);
void MenuData_SetTitle(void *menuData, const char *title);
void MenuData_SetHelpText(void *menuData, const char *text);
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B17D0[1];
extern s32 lbl_803B2048[1];
extern s32 lbl_803B17D4[1];
void *CUnLockView_ctor(void *view, s32 group);
void CUnLockView_Create(void *view, void *menuCommon);
void CUnLockView_Reset(void *view);

typedef struct CUnLockMenu {
    MenuObject base;
    s32 unk24;
    s32 group;
} CUnLockMenu;

/* Opens the unlock message menu once its files are loaded: sets the title and builds the window for the
 * messages of its group. */
void CUnLockMenu_Start(CUnLockMenu *self, void *menuCommon) {
    void *view;
    void *textData;
    s32 i;

    self->base.menuCommon = menuCommon;
    self->base.visible = 1;
    /* the title text */
    textData = gTextData;
    if (textData != NULL) {
        for (i = 0; i < 1; i++) {
            (&self->base.title)[i] = TextData_GetText(textData, lbl_803B17D0[i], lbl_803B2048[i], lbl_803B17D4[i]);
        }
    }
    MenuData_SetTitle(self->base.menuCommon, self->base.title);
    MenuData_SetHelpText(self->base.menuCommon, NULL);
    /* the message window */
    view = operator_new(0x70, 0);
    if (view != NULL) {
        view = CUnLockView_ctor(view, self->group);
    }
    self->base.view = view;
    CUnLockView_Create(view, self->base.menuCommon);
    CUnLockView_Reset(self->base.view);
    self->base.result = 0;
    self->unk24 = 0;
    self->base.unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->base.unk10 = 0;
    /* state 1: read the buttons */
    self->base.state = 1;
}
