/* game/story/menu_tutorialmenuctrl.c  0x800BF1B4-0x800BF4D8. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

M2C_UNK MenuData_Draw(s32);
void MenuData_SetHelpText(void *self, void *text);
void MenuData_SetTitle(void *self, void *text);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
s32 Pad_IsRepeat(void *manager, s32 player, s32 button);
s32 Pad_IsTrig(void *manager, s32 player, s32 button);
void *SceneManager_GetLayer(void *self, s32 layer);
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void TutorialMenuCtrl_Draw(void *arg0);
s32 TutorialMenuCtrl_GetCursor(void *arg0);
s32 TutorialMenuCtrl_Input(MenuCtrl *self);
void TutorialMenuCtrl_Setup(MenuCtrl *self, void *menuBase);
s32 TutorialMenuCtrl_Update(void *arg0);
s32 TutorialMenuCtrl_ctor(void *arg0);
void *TutorialMenuCtrl_dtor(void *arg0, s32 arg1);
M2C_UNK TutorialMenuView_Draw(s32, s32, u8);
void TutorialMenuView_Load(void *self, void *menuBase);
s32 TutorialMenuView_MoveCursor(void *view, s32 direction);
void TutorialMenuView_Start(void *self);
void TutorialMenuView_Update(void *view);
void *TutorialMenuView_ctor(void *self);
void *TutorialMenuView_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *gSoundManager;
extern void *gTextData;
extern void *g_padManager;
extern void *g_sceneManager;
extern s32 lbl_803B1470[1];
extern s32 lbl_803B1474[1];
extern s32 lbl_803B1FC0[1];
extern const f32 lbl_803B2FA8;
void *operator_new(u32 size, s32 heap);

/* 800BF1B4 size 0x20 tested: clears fields, called by CTutorialMenuTask_Init; class name invented | live: off: the fields of the new object keep the fill value 4C */
s32 TutorialMenuCtrl_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    return (s32) arg0;
}

/* 800BF1D4 size 0x88 tested: deletes the view, then itself; class name invented | live: off: the object is not taken apart when the screen is left (members and memory stay) */
void *TutorialMenuCtrl_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            TutorialMenuView_dtor(temp_r3, 1);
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

/* 800BF25C size 0xC4 tested: creates and loads the view; class name invented | live: off: the view is never made */
/* Prepares the tutorial menu once the files are loaded: sets the title and creates the view, with the cursor on
 * the first button. */
void TutorialMenuCtrl_Setup(MenuCtrl *self, void *menuBase) {
    void *view;

    
    self->menuBase = menuBase;
    self->unk20 = 1;
    if (gTextData != NULL) {
        s32 i;

        for (i = 0; i < 1; i++) {
            self->title = TextData_GetText(gTextData, lbl_803B1470[i], lbl_803B1FC0[i], lbl_803B1474[i]);
        }
    }
    /* The help line is filled in by the view. */
    MenuData_SetTitle(self->menuBase, self->title);
    MenuData_SetHelpText(self->menuBase, NULL);
    view = operator_new(0x1A8, 0);
    if (view != NULL) {
        view = TutorialMenuView_ctor(view);
    }
    self->view = view;
    TutorialMenuView_Load(self->view, self->menuBase);
    TutorialMenuView_Start(self->view);
    self->cursor = 0;
    self->unk18[0] = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unk10 = 0;
    /* From now on input is taken. */
    self->state = 1;
}

/* 800BF320 size 0x48 tested: state machine over Input, called from the task Main; class name invented | live: off: d-pad and buttons ignored */
#define TutorialMenuCtrl_Input ((s32 (*)(void *arg0))TutorialMenuCtrl_Input)
s32 TutorialMenuCtrl_Update(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    var_r4 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r4 = TutorialMenuCtrl_Input(arg0);
        break;
    }
    return var_r4;
}
#undef TutorialMenuCtrl_Input

/* 800BF368 size 0x58 tested: forwards to the view while active; class name invented | live: off: the part of the screen that it draws is gone */
#define SceneManager_GetLayer ((s32 (*)(s32, M2C_UNK))SceneManager_GetLayer)
#define g_sceneManager (*(s32 *)&g_sceneManager)
void TutorialMenuCtrl_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    TutorialMenuView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
#undef SceneManager_GetLayer
#undef g_sceneManager

/* 800BF3C0 size 0x110 tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off: d-pad and buttons ignored */
/* Reads the first controller for the tutorial menu. Returns 0 as soon as the player decides, else 1. */
s32 TutorialMenuCtrl_Input(MenuCtrl *self) {
    s32 result = 1;
    s32 moved = 0;
    void *pad = g_padManager;

    /* Up and down move the cursor. */
    if (Pad_IsRepeat(pad, 0, 8)) {
        self->cursor = TutorialMenuView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(pad, 0, 4)) {
        self->cursor = TutorialMenuView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsTrig(pad, 0, 0x800)) {
        /* Decide. Cancel is handled by the task. */
        result = 0;
    } else if (Pad_IsTrig(pad, 0, 0x400)) {
    }
    /* Cursor sound. */
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
    TutorialMenuView_Update(self->view);
    return result;
}

/* 800BF4D0 size 0x8 tested: one-field accessor or forwarder used by the task | live: forced value opens the item of that number */
s32 TutorialMenuCtrl_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}
