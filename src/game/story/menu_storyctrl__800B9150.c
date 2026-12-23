/* game/story/menu_storyctrl__800B9150.c: StoryCtrl_Setup. Belongs to game/story/menu_storyctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800B9150 size 0xC8 tested: creates and loads the view; class name invented | live: off: the view is never made */
#include "wb/story.h"

extern void *gGameData;
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B13F0[1];
extern s32 lbl_803B13F4[1];
extern s32 lbl_803B1FB0[1];
typedef struct StoryMenuCtrl {
    void *menuBase; /* 0x00 */
    void *loader;   /* 0x04 */
    void *view;     /* 0x08 */
    s32 state;      /* 0x0C */
    s32 cursor;     /* 0x10 */
    u8 unk14;       /* 0x14 */
    u8 unk15[3];
    void *title;    /* 0x18 */
    u8 flag1C;      /* 0x1C */
} StoryMenuCtrl;
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
void *StoryView_ctor(void *self);
void StoryView_Load(void *self, void *menuBase, void *loader);
void StoryView_Start(void *self);

/* Prepares the story menu once the files are loaded: sets the title, creates the view and starts with the
 * cursor where it was last time. loader holds the character files. */
void StoryCtrl_Setup(StoryMenuCtrl *self, void *menuBase, void *loader) {
    void *view;

    self->menuBase = menuBase;
    self->flag1C = 0;
    self->loader = loader;
    if (gTextData != NULL) {
        s32 i;

        for (i = 0; i < 1; i++) {
            self->title = TextData_GetText(gTextData, lbl_803B13F0[i], lbl_803B1FB0[i], lbl_803B13F4[i]);
        }
    }
    /* The help line is filled in by the view. */
    MenuData_SetTitle(self->menuBase, self->title);
    MenuData_SetHelpText(self->menuBase, NULL);
    view = operator_new(0x4D4, 0);
    if (view != NULL) {
        view = StoryView_ctor(view);
    }
    self->view = view;
    StoryView_Load(self->view, self->menuBase, self->loader);
    StoryView_Start(self->view);
    /* The last cursor is kept in the game data. */
    self->cursor = M2C_FIELD(gGameData, s32 *, 0x354C);
    self->unk14 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    /* From now on input is taken. */
    self->state = 1;
}
