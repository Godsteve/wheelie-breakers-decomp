/* game/story/menu_tuneupctrl.c  0x800B66E0-0x800B6A90. File name and borders are suggestions; see docs/regions/story.md. */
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
void TuneUpCtrl_Draw(void *arg0);
s32 TuneUpCtrl_GetCursor(void *arg0);
s32 TuneUpCtrl_Input(MenuCtrl *self);
u8 TuneUpCtrl_IsDeciding(void *arg0);
void TuneUpCtrl_Setup(MenuCtrl *self, void *menuBase);
s32 TuneUpCtrl_Update(void *self);
s32 TuneUpCtrl_ctor(void *arg0);
void *TuneUpCtrl_dtor(void *arg0, s32 arg1);
M2C_UNK TuneUpView_Draw(s32, s32, u8);
s32 TuneUpView_IsButtonAnimEnd(void *view, s32 button);
void TuneUpView_Load(void *self, void *menuBase);
s32 TuneUpView_MoveCursor(void *view, s32 button);
void TuneUpView_SetButtonState(void *view, s32 button, s32 state);
void TuneUpView_Start(void *self);
void TuneUpView_Update(void *view);
void *TuneUpView_ctor(void *self);
void *TuneUpView_dtor(TuneUpView *self, s32 arg1);
void __dl__FPv(s32 arg0);
extern void *gGameData;
extern void *gSoundManager;
extern void *gTextData;
extern void *g_padManager;
extern void *g_sceneManager;
extern s32 lbl_803B13D0[1];
extern s32 lbl_803B13D4[1];
extern s32 lbl_803B1FA8[1];
extern const f32 lbl_803B2FA8;
void *operator_new(u32 size, s32 heap);

/* 800B66E0 size 0x24 tested: clears fields, called by CTuneUpTask_Init; class name invented | live: created once per screen, fields set in fresh memory */
s32 TuneUpCtrl_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    return (s32) arg0;
}

/* 800B6704 size 0x88 tested: deletes the view, then itself; class name invented | live: deleted once with its owner, same address */
void *TuneUpCtrl_dtor(void *arg0, s32 arg1) {
    TuneUpView *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, TuneUpView **, 4);
        if (temp_r3 != NULL) {
            TuneUpView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, TuneUpView **, 4) = NULL;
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

/* 800B678C size 0xD4 tested: creates and loads the view; class name invented | live: off/on on the tune-up screen */
/* Prepares the tune-up menu once the files are loaded: sets the title, creates the view and starts with the
 * cursor where it was last time. */
void TuneUpCtrl_Setup(MenuCtrl *self, void *menuBase) {
    void *view;

    self->deciding = 0;
    self->menuBase = menuBase;
    self->unk20 = 1;
    if (gTextData != NULL) {
        s32 i;

        for (i = 0; i < 1; i++) {
            self->title = TextData_GetText(gTextData, lbl_803B13D0[i], lbl_803B1FA8[i], lbl_803B13D4[i]);
        }
    }
    /* The help line is filled in by the view. */
    MenuData_SetTitle(self->menuBase, self->title);
    MenuData_SetHelpText(self->menuBase, NULL);
    view = operator_new(sizeof(TuneUpView), 0);
    if (view != NULL) {
        view = TuneUpView_ctor(view);
    }
    self->view = view;
    TuneUpView_Load(self->view, self->menuBase);
    TuneUpView_Start(self->view);
    /* The last cursor is kept in the game data. */
    self->cursor = M2C_FIELD(gGameData, s32 *, 0x3540);
    self->unk18[0] = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unk10 = 0;
    /* From now on input is taken. */
    self->state = 1;
}

/* 800B6860 size 0x48 tested: state machine over Input, called from the task Main; class name invented | live: off/on on the tune-up screen */
#define TuneUpCtrl_Input ((s32 (*)(void *self))TuneUpCtrl_Input)
/* Runs the controller for one frame. Returns 0 when the screen is to close, else 1. Input is only read in state
 * 1. */
s32 TuneUpCtrl_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 0xC)) {
    case 2:
        break;
    case 1:
        result = TuneUpCtrl_Input(self);
        break;
    }
    return result;
}
#undef TuneUpCtrl_Input

/* 800B68A8 size 0x58 tested: forwards to the view while active; class name invented | live: off: this part of the picture vanishes */
#define SceneManager_GetLayer ((s32 (*)(s32, M2C_UNK))SceneManager_GetLayer)
#define g_sceneManager (*(s32 *)&g_sceneManager)
void TuneUpCtrl_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    TuneUpView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}
#undef SceneManager_GetLayer
#undef g_sceneManager

/* 800B6900 size 0x180 tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off/on on the tune-up screen */
/* Reads the controller for the tune-up menu. Up and down move the cursor; after decide the pressed animation is
 * played to its end and then 0 is returned, which means that the choice is final. Otherwise the result is 1. */
s32 TuneUpCtrl_Input(MenuCtrl *self) {
    s32 player = M2C_FIELD(gGameData, s32 *, 0x7B38);
    void *pad = g_padManager;
    s32 running = 1;
    s32 moved = 0;

    /* A choice was made: wait until its button animation is over. */
    if (self->deciding != 0) {
        if (TuneUpView_IsButtonAnimEnd(self->view, self->cursor)) {
            self->deciding = 0;
            running = 0;
            TuneUpView_SetButtonState(self->view, self->cursor, 0);
        }
        return running;
    }
    /* Up and down repeat while held. */
    if (Pad_IsRepeat(pad, player, 8)) {
        self->cursor = TuneUpView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(pad, player, 4)) {
        self->cursor = TuneUpView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsTrig(pad, player, 0x800)) {
        /* Decide. */
        SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        self->deciding = 1;
        TuneUpView_SetButtonState(self->view, self->cursor, 2);
    } else if (Pad_IsTrig(pad, player, 0x400)) {
    }
    /* Cursor sound. */
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
    TuneUpView_Update(self->view);
    return 1;
}

/* 800B6A80 size 0x8 tested: one-field accessor or forwarder used by the task | live: off/on on the tune-up screen */
s32 TuneUpCtrl_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}

/* 800B6A88 size 0x8 tested: one-field accessor or forwarder used by the task | live: off/on on the tune-up screen */
u8 TuneUpCtrl_IsDeciding(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x21);
}
