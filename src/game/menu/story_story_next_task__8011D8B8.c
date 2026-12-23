/* game/menu/story_story_next_task__8011D8B8.c: CStoryNextMenu_Start. Belongs to game/menu/story_story_next_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011D8B8 size 0xC8 tested: title and view creation | live: one call when loading is done, before the first Exec; it makes the view and the picture appears */
#include "wb/menu.h"

void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *textData, s32 file, s32 group, s32 name);
void MenuData_SetTitle(void *menuData, const char *title);
void MenuData_SetHelpText(void *menuData, const char *text);
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1838[1];
extern s32 lbl_803B2070[1];
extern s32 lbl_803B183C[1];
void *CStoryNextView_ctor(void *view);
void CStoryNextView_Create(void *view, void *menuCommon);
void CStoryNextView_Reset(void *view);

typedef struct CStoryNextMenu {
    MenuObject base;

} CStoryNextMenu;

/* Opens the story menu that asks what to do after a stage, once its files are loaded. */
void CStoryNextMenu_Start(CStoryNextMenu *self, void *menuCommon) {
    void *view;
    void *textData;
    s32 i;

    self->base.menuCommon = menuCommon;
    self->base.visible = 1;
    /* the title text */
    textData = gTextData;
    if (textData != NULL) {
        for (i = 0; i < 1; i++) {
            (&self->base.title)[i] = TextData_GetText(textData, lbl_803B1838[i], lbl_803B2070[i], lbl_803B183C[i]);
        }
    }
    MenuData_SetTitle(self->base.menuCommon, self->base.title);
    MenuData_SetHelpText(self->base.menuCommon, NULL);
    view = operator_new(0x294, 0);
    if (view != NULL) {
        view = CStoryNextView_ctor(view);
    }
    self->base.view = view;
    CStoryNextView_Create(view, self->base.menuCommon);
    CStoryNextView_Reset(self->base.view);
    /* the cursor starts on item 2, which goes on with the story */
    self->base.result = 2;
    self->base.unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->base.unk10 = 0;
    /* state 1: read the buttons */
    self->base.state = 1;
}
