/* game/story/menu_storyinterctrl.c  0x800BC808-0x800BCA24. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

M2C_UNK MenuData_Draw(s32);
void MenuData_SetHelpText(void *self, void *text);
void MenuData_SetTitle(void *self, void *text);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void *SceneManager_GetLayer(void *self, s32 layer);
void StoryInterCtrl_Draw(void *arg0);
s32 StoryInterCtrl_Input(void *self);
void StoryInterCtrl_Setup(MenuCtrl *self, void *menuBase);
s32 StoryInterCtrl_Update(void *self);
s32 StoryInterCtrl_ctor(void *arg0);
void *StoryInterCtrl_dtor(void *arg0, s32 arg1);
M2C_UNK StoryInterView_Draw(s32, s32, u8);
void StoryInterView_Load(void *self, void *menuBase);
void StoryInterView_Start(void *self);
void *StoryInterView_ctor(void *self);
void *StoryInterView_dtor(void *arg0, s32 arg1);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void __dl__FPv(s32 arg0);
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1428[1];
extern s32 lbl_803B142C[1];
extern s32 lbl_803B1FB8[1];
void *operator_new(u32 size, s32 heap);

/* 800BC808 size 0x24 tested: clears fields, called by CStoryInterTask_Init; class name invented | live: off: the fields of the new object keep the fill value 4C */
s32 StoryInterCtrl_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    return (s32) arg0;
}

/* 800BC82C size 0x88 tested: deletes the view, then itself; class name invented | live: off: the object is not taken apart when the screen is left (members and memory stay) */
void *StoryInterCtrl_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            StoryInterView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3_2 != NULL) {
            MenuDialogOk_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 800BC8B4 size 0xD0 tested: creates and loads the view; class name invented | live: off: the view is never made */
/* Prepares the intermission menu of the story once the files are loaded: sets the title and creates the view,
 * unless there still is one. */
void StoryInterCtrl_Setup(MenuCtrl *self, void *menuBase) {
    void *view;

    self->menuBase = menuBase;
    self->unk20 = 1;
    if (gTextData != NULL) {
        s32 i;

        for (i = 0; i < 1; i++) {
            self->title = TextData_GetText(gTextData, lbl_803B1428[i], lbl_803B1FB8[i], lbl_803B142C[i]);
        }
    }
    /* The help line is filled in by the view. */
    MenuData_SetTitle(self->menuBase, self->title);
    MenuData_SetHelpText(self->menuBase, NULL);
    /* Only made once. */
    if (self->view == NULL) {
        view = operator_new(0x2B4, 0);
        if (view != NULL) {
            view = StoryInterView_ctor(view);
        }
        self->view = view;
        StoryInterView_Load(self->view, self->menuBase);
        StoryInterView_Start(self->view);
    }
    self->cursor = 0;
    self->unk18[0] = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unk10 = 0;
    /* From now on input is taken. */
    self->state = 1;
}

/* 800BC984 size 0x48 tested: state machine over Input, called from the task Main; class name invented | live: off: d-pad and buttons ignored */
/* Runs the controller for one frame. Returns 0 when the screen is to close, else 1. Input is only read in state
 * 1. */
s32 StoryInterCtrl_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 0xC)) {
    case 2:
        break;
    case 1:
        result = StoryInterCtrl_Input(self);
        break;
    }
    return result;
}

/* 800BC9CC size 0x58 tested: forwards to the view while active; class name invented | live: off: the part of the screen that it draws is gone */
#define SceneManager_GetLayer ((s32 (*)(s32, M2C_UNK))SceneManager_GetLayer)
#define g_sceneManager (*(s32 *)&g_sceneManager)
void StoryInterCtrl_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    StoryInterView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
#undef SceneManager_GetLayer
#undef g_sceneManager
