/* game/story/menu_profileselectctrl__800A7004.c: ProfileSelectCtrl_Setup. Belongs to game/story/menu_profileselectctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800A7004 size 0xCC tested: creates and loads the view; class name invented | live: off: no view is created, black screen */
#include "wb/story.h"

extern void *gGameData;
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1300[1];
extern s32 lbl_803B1304[1];
extern s32 lbl_803B1F70[1];
typedef struct ProfileSelectCtrl {
    void *menuBase; /* 0x00 */
    void *view;     /* 0x04 */
    s32 state;      /* 0x08 */
    s32 unkC;       /* 0x0C */
    s32 cursor;     /* 0x10 */
    u8 unk14;       /* 0x14 */
    u8 unk15[3];
    void *title;    /* 0x18 */
    u8 unk1C;       /* 0x1C */
} ProfileSelectCtrl;
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
void *ProfileSelectView_ctor(void *self);
void ProfileSelectView_Load(void *self, void *menuBase);
void ProfileSelectView_Start(void *self);

/* Sets up the profile choice page: title text, page and the cursor position from last time. */
void ProfileSelectCtrl_Setup(ProfileSelectCtrl *self, void *menuBase) {
    void *view;

    self->menuBase = menuBase;
    self->unk1C = 1;
    if (gTextData != NULL) {
        s32 i;

        for (i = 0; i < 1; i++) {
            self->title = TextData_GetText(gTextData, lbl_803B1300[i], lbl_803B1F70[i], lbl_803B1304[i]);
        }
    }
    /* Title and help line are emptied first. */
    MenuData_SetTitle(self->menuBase, NULL);
    MenuData_SetHelpText(self->menuBase, NULL);
    view = operator_new(0x16C, 0);
    if (view != NULL) {
        view = ProfileSelectView_ctor(view);
    }
    self->view = view;
    ProfileSelectView_Load(self->view, self->menuBase);
    ProfileSelectView_Start(self->view);
    /* The last position is kept in the game data. */
    self->cursor = M2C_FIELD(gGameData, s32 *, 0x3544);
    self->unk14 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unkC = 0;
    self->state = 1;
}
