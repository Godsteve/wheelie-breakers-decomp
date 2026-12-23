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
