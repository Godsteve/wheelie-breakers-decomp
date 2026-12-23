/* game/story/menu_optionctrl.c  0x800ABEB4-0x800AC39C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void MenuData_Draw(void *self);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void OptionCtrl_Draw(OptionCtrl *self);
s32 OptionCtrl_Input(void *self);
s32 OptionCtrl_Update(void *self);
OptionCtrl *OptionCtrl_ctor(OptionCtrl *self);
void *OptionCtrl_dtor(OptionCtrl *self, s32 arg1);
void *OptionDataView_dtor(void *arg0, s32 arg1);
void OptionDestinyDrawView_Draw(void *view, void *layer);
void *OptionDestinyDrawView_dtor(void *arg0, s32 arg1);
void OptionDsLinkView_Draw(void *view, void *layer);
s32 *OptionDsLinkView_dtor(s32 *arg0, s32 arg1);
void OptionEditView_Draw(void *view, void *layer);
void *OptionEditView_dtor(void *arg0, s32 arg1);
void OptionSoundView_Draw(void *view, void *layer);
void *OptionSoundView_dtor(void *arg0, s32 arg1);
void OptionSummonCameraView_Draw(void *view, void *layer);
void *OptionSummonCameraView_dtor(void *arg0, s32 arg1);
void OptionTopView_Draw(void *view, void *layer, s32 active);
void *OptionTopView_dtor(void *arg0, s32 arg1);
void *SceneManager_GetLayer(void *self, s32 layer);
void __dl__FPv(s32 arg0);
extern void *g_sceneManager;

/* 800ABEB4 size 0x24 tested: clears fields, called by COptionTask_Init; class name invented | live: created once per screen, fields set in fresh memory */
OptionCtrl *OptionCtrl_ctor(OptionCtrl *self) {
    self->menuBase = NULL;
    self->soundView = NULL;
    M2C_FIELD(self, s32 *, 0x1C) = 0;
    self->state = 0;
    self->cursor = 0;
    self->unk30[0] = 0;
    self->unk30[1] = 0;
    return self;
}

/* 800ABED8 size 0x130 tested: deletes the view, then itself; class name invented | live: deleted once with its owner, same address */
void *OptionCtrl_dtor(OptionCtrl *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;

    if (self != NULL) {
        temp_r3 = self->soundView;
        if (temp_r3 != NULL) {
            OptionSoundView_dtor(temp_r3, 1);
            self->soundView = NULL;
        }
        temp_r3_2 = self->topView;
        if (temp_r3_2 != NULL) {
            OptionTopView_dtor(temp_r3_2, 1);
            self->topView = NULL;
        }
        temp_r3_3 = M2C_FIELD(self, void **, 0x1C);
        if (temp_r3_3 != NULL) {
            MenuDialogOk_dtor(temp_r3_3, 1);
            M2C_FIELD(self, void **, 0x1C) = NULL;
        }
        temp_r3_4 = self->destinyView;
        if (temp_r3_4 != NULL) {
            OptionDestinyDrawView_dtor(temp_r3_4, 1);
            self->destinyView = NULL;
        }
        temp_r3_5 = self->dataView;
        if (temp_r3_5 != NULL) {
            OptionDataView_dtor(temp_r3_5, 1);
            self->dataView = NULL;
        }
        temp_r3_6 = self->editView;
        if (temp_r3_6 != NULL) {
            OptionEditView_dtor(temp_r3_6, 1);
            self->editView = NULL;
        }
        temp_r3_7 = self->dsLinkView;
        if (temp_r3_7 != NULL) {
            OptionDsLinkView_dtor((s32 *) temp_r3_7, 1);
            self->dsLinkView = NULL;
        }
        temp_r3_8 = self->cameraView;
        if (temp_r3_8 != NULL) {
            OptionSummonCameraView_dtor(temp_r3_8, 1);
            self->cameraView = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800AC008 size 0x1E0 tested: creates and loads the view; class name invented | live: off/on on the options screen */
extern void *gTextData;
extern void *g_sceneManager;
extern const s32 lbl_8026AE38[]; /* title: text file */
extern const s32 lbl_802A69E0[]; /* title: group */
extern const s32 lbl_8026AE60[]; /* title: index */

typedef struct OptionCtrlSetup {
    void *menuBase; /* 0x000 */
    void *topView; /* 0x004 */
    void *soundView; /* 0x008 */
    void *destinyDrawView; /* 0x00C */
    void *dataView; /* 0x010 */
    void *editView; /* 0x014 */
    void *dsLinkView; /* 0x018 */
    u8 unk1C[0x4];
    void *summonCameraView; /* 0x020 */
    s32 state; /* 0x024 */
    s32 page; /* 0x028 */
    s32 cursor; /* 0x02C */
    u8 unk30; /* 0x030 */
    u8 unk31[0x3];
    void *titles[1]; /* 0x034 */
    u8 topActive; /* 0x038 */
    u8 unk39[0x3];
    s32 unk3C; /* 0x03C */
} OptionCtrlSetup;

#pragma cplusplus on
extern "C" {
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
void *OptionTopView_ctor(void *self);
void OptionTopView_Load(void *self, void *menuBase);
void OptionTopView_Start(void *self);
void *OptionSoundView_ctor(void *self);
void OptionSoundView_Load(void *self, void *menuBase);
void OptionSoundView_Start(void *self);
void *OptionDestinyDrawView_ctor(void *self);
void OptionDestinyDrawView_Load(void *self, void *menuBase);
void OptionDestinyDrawView_Start(void *self);
void *OptionDataView_ctor(void *self);
void OptionDataView_Load(void *self, void *menuBase);
void OptionDataView_Start(void *self);
void *OptionSummonCameraView_ctor(void *self);
void OptionSummonCameraView_Create(void *self, void *menuBase);
void OptionSummonCameraView_Reset(void *self);
void *OptionEditView_ctor(void *self);
void OptionEditView_Load(void *self, void *menuBase);
void OptionEditView_Start(void *self);
void *OptionDsLinkView_ctor(void *self);
void OptionDsLinkView_Load(void *self, void *menuBase);
void OptionDsLinkView_Start(void *self);

/* Prepares the options screen once the files are loaded: sets the title and creates, loads and starts the views
 * of all pages. */
void OptionCtrl_Setup(OptionCtrlSetup *self, void *menuBase) {
    void *view;

    self->menuBase = menuBase;
    /* The list of pages has the focus, not a page itself. */
    self->topActive = 1;
    void *textData = gTextData;
    if (textData != NULL) {
        for (s32 i = 0; i < 1; i++) {
            self->titles[i] = TextData_GetText(textData, lbl_8026AE38[i], lbl_802A69E0[i], lbl_8026AE60[i]);
        }
    }
    MenuData_SetTitle(self->menuBase, self->titles[0]);
    MenuData_SetHelpText(self->menuBase, NULL);

    /* The list of the option pages. */
    view = operator_new(0x298, 0);
    if (view != NULL) {
        view = OptionTopView_ctor(view);
    }
    self->topView = view;
    OptionTopView_Load(self->topView, self->menuBase);
    OptionTopView_Start(self->topView);

    /* Page 1: sound volume. */
    view = operator_new(0x23c, 0);
    if (view != NULL) {
        view = OptionSoundView_ctor(view);
    }
    self->soundView = view;
    OptionSoundView_Load(self->soundView, self->menuBase);
    OptionSoundView_Start(self->soundView);

    view = operator_new(0x16c, 0);
    if (view != NULL) {
        /* Page 3: Destiny Draw on or off. */
        view = OptionDestinyDrawView_ctor(view);
    }
    self->destinyDrawView = view;
    OptionDestinyDrawView_Load(self->destinyDrawView, self->menuBase);
    OptionDestinyDrawView_Start(self->destinyDrawView);

    view = operator_new(0x3b4, 0);
    if (view != NULL) {
        /* The data page. It is created but never drawn. */
        view = OptionDataView_ctor(view);
    }
    self->dataView = view;
    OptionDataView_Load(self->dataView, self->menuBase);
    OptionDataView_Start(self->dataView);

    view = operator_new(0x16c, 0);
    if (view != NULL) {
        /* Page 4: summoning camera on or off. */
        view = OptionSummonCameraView_ctor(view);
    }
    self->summonCameraView = view;
    OptionSummonCameraView_Create(self->summonCameraView, self->menuBase);
    OptionSummonCameraView_Reset(self->summonCameraView);

    view = operator_new(0x274, 0);
    if (view != NULL) {
        /* Page 2: editing the profile. */
        view = OptionEditView_ctor(view);
    }
    self->editView = view;
    OptionEditView_Load(self->editView, self->menuBase);
    OptionEditView_Start(self->editView);

    view = operator_new(0x15c, 0);
    if (view != NULL) {
        /* Page 5: connection with a DS. */
        view = OptionDsLinkView_ctor(view);
    }
    self->dsLinkView = view;
    OptionDsLinkView_Load(self->dsLinkView, self->menuBase);
    OptionDsLinkView_Start(self->dsLinkView);

    self->cursor = 0;
    self->unk30 = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    /* Start on the list; state 1 means that input is taken. */
    self->page = 0;
    self->state = 1;
    self->unk3C = 0;
}
}
#pragma cplusplus reset

/* 800AC1E8 size 0x48 tested: state machine over Input, called from the task Main; class name invented | live: off returning 1: keys ignored */
/* Runs the options screen for one frame. Returns 0 when the screen is to close, else 1. Only state 1 does
 * something: it reads the input. */
s32 OptionCtrl_Update(void *self) {
    s32 result = 1;

    switch (M2C_FIELD(self, s32 *, 0x24)) {
    case 2:
        break;
    case 1:
        result = OptionCtrl_Input(self);
        break;
    }
    return result;
}

/* 800AC230 size 0x16C tested: forwards to the view while active; class name invented | live: off: this part of the picture vanishes */
/* Draws the menu frame, the list of option pages and one page. While the list has the focus (page 0), the page
 * under the cursor is shown as a preview. */
void OptionCtrl_Draw(OptionCtrl *self) {
    void *layer;

    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(self->menuBase);
    layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    OptionTopView_Draw(self->topView, layer, self->topActive);
    if (self->page == 0) {
        /* Pages are counted from 1, the cursor from 0. */
        switch (self->cursor + 1) {
        case 1:
            OptionSoundView_Draw(self->soundView, layer);
            break;
        case 2:
            OptionEditView_Draw(self->editView, layer);
            break;
        case 3:
            OptionDestinyDrawView_Draw(self->destinyView, layer);
            break;
        case 4:
            OptionSummonCameraView_Draw(self->cameraView, layer);
            break;
        case 5:
            OptionDsLinkView_Draw(self->dsLinkView, layer);
            break;
        }
    } else {
        /* A page has been entered: draw that one. */
        switch (self->page) {
        case 1:
            OptionSoundView_Draw(self->soundView, layer);
            break;
        case 2:
            OptionEditView_Draw(self->editView, layer);
            break;
        case 3:
            OptionDestinyDrawView_Draw(self->destinyView, layer);
            break;
        case 4:
            OptionSummonCameraView_Draw(self->cameraView, layer);
            break;
        case 5:
            OptionDsLinkView_Draw(self->dsLinkView, layer);
            break;
        }
    }
}
