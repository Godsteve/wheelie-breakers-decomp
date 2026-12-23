/* game/story/menu_storytitlectrl.c  0x800BE6D0-0x800BE8F8. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void MenuData_SetHelpText(void *self, void *text);
void MenuData_SetTitle(void *self, void *text);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void *SceneManager_GetLayer(void *self, s32 layer);
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
void StoryTitleCtrl_Draw(void *arg0);
s32 StoryTitleCtrl_Input(void *arg0);
void StoryTitleCtrl_Setup(MenuCtrl *self, void *menuBase);
s32 StoryTitleCtrl_Update(void *arg0);
s32 StoryTitleCtrl_ctor(void *arg0);
void *StoryTitleCtrl_dtor(void *arg0, s32 arg1);
M2C_UNK StoryTitleView_Draw(s32, s32, u8);
void StoryTitleView_Load(void *self, void *menuBase);
void StoryTitleView_Start(void *self);
void *StoryTitleView_ctor(void *self);
void *StoryTitleView_dtor(void *arg0, s32 arg1);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void __dl__FPv(s32 arg0);
extern void *gSoundManager;
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1450[1];
extern s32 lbl_803B1454[1];
extern s32 lbl_803B1458[1];
extern const f32 lbl_803B2FA8;
void *operator_new(u32 size, s32 heap);

/* 800BE6D0 size 0x24 tested: clears fields, called by CStoryTitleTask_Init; class name invented | live: off: the fields of the new object keep the fill value 4C */
s32 StoryTitleCtrl_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    return (s32) arg0;
}

/* 800BE6F4 size 0x88 tested: deletes the view, then itself; class name invented | live: off: the object is not taken apart when the screen is left (members and memory stay) */
void *StoryTitleCtrl_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            StoryTitleView_dtor(temp_r3, 1);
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

/* 800BE77C size 0xE4 tested: creates and loads the view; class name invented | live: off: the view is never made */
/* Prepares the title screen of a stage once the files are loaded: no title bar text and no help line, a new
 * view, and the music that belongs to the screen. */
void StoryTitleCtrl_Setup(MenuCtrl *self, void *menuBase) {
    void *view;
    s32 i;

    self->menuBase = menuBase;
    self->unk20 = 1;
    if (gTextData != NULL) {
        for (i = 0; i < 1; i++) {
            self->title = TextData_GetText(gTextData, lbl_803B1450[i], lbl_803B1454[i], lbl_803B1458[i]);
        }
    }
    MenuData_SetTitle(self->menuBase, NULL);
    MenuData_SetHelpText(self->menuBase, NULL);
    /* The view shows the title picture. */
    view = operator_new(0x228, 0);
    if (view != NULL) {
        view = StoryTitleView_ctor(view);
    }
    self->view = view;
    StoryTitleView_Load(self->view, self->menuBase);
    StoryTitleView_Start(self->view);
    self->cursor = 0;
    self->unk18[0] = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unk10 = 0;
    /* From now on input is taken. */
    self->state = 1;
    SoundManager_Play(gSoundManager, 7, self + 1, 0, 0, lbl_803B2FA8, 1.0f); /* the handle follows MenuCtrl */
}

/* 800BE860 size 0x48 tested: state machine over Input, called from the task Main; class name invented | live: off: d-pad and buttons ignored */
s32 StoryTitleCtrl_Update(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = StoryTitleCtrl_Input(arg0);
        break;
    }
    return var_r4;
}

/* 800BE8A8 size 0x50 tested: forwards to the view while active; class name invented | live: off: the part of the screen that it draws is gone */
#define SceneManager_GetLayer ((s32 (*)(s32, M2C_UNK))SceneManager_GetLayer)
#define g_sceneManager (*(s32 *)&g_sceneManager)
void StoryTitleCtrl_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    StoryTitleView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
#undef SceneManager_GetLayer
#undef g_sceneManager
