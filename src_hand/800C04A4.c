extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1490[1];
extern s32 lbl_803B1FC8[1];
extern s32 lbl_803B1494[1];
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
void *GrandprixView_ctor(void *self);
void GrandprixView_Load(void *self, void *menuBase);
void GrandprixView_Start(void *self);

/* Prepares the Grand Prix menu once the files are loaded: sets the title and creates the view, with the cursor
 * on the first cup. */
void GrandprixCtrl_Setup(MenuCtrl *self, void *menuBase) {
    void *view;

    self->deciding = 0;
    self->menuBase = menuBase;
    self->unk20 = 1;
    if (gTextData != NULL) {
        s32 i;

        for (i = 0; i < 1; i++) {
            self->title = TextData_GetText(gTextData, lbl_803B1490[i], lbl_803B1FC8[i], lbl_803B1494[i]);
        }
    }
    /* The help line is filled in by the view. */
    MenuData_SetTitle(self->menuBase, self->title);
    MenuData_SetHelpText(self->menuBase, NULL);
    view = operator_new(0x654, 0);
    if (view != NULL) {
        view = GrandprixView_ctor(view);
    }
    self->view = view;
    GrandprixView_Load(self->view, self->menuBase);
    GrandprixView_Start(self->view);
    self->cursor = 0;
    self->unk18[0] = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unk10 = 0;
    /* From now on input is taken. */
    self->state = 1;
}
