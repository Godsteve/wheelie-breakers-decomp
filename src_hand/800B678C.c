extern void *gGameData;
extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B13D0[1];
extern s32 lbl_803B13D4[1];
extern s32 lbl_803B1FA8[1];
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
void *TuneUpView_ctor(void *self);
void TuneUpView_Load(void *self, void *menuBase);
void TuneUpView_Start(void *self);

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
