extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1400[1];
extern s32 lbl_803B1404[1];
extern s32 lbl_803B1408[1];
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
void *StorySelectView_ctor(void *self);
void StorySelectView_Load(void *self, void *menuBase);
s32 StorySelectView_Start(void *self);

/* Prepares the stage selection once the files are loaded: sets the title and creates the view. The view finds
 * the present stage and returns the column for the cursor. */
void StorySelectCtrl_Setup(MenuCtrl *self, void *menuBase) {
    void *view;

    self->cursor = 0;
    self->deciding = 0;
    self->menuBase = menuBase;
    self->unk20 = 1;
    if (gTextData != NULL) {
        s32 i;

        for (i = 0; i < 1; i++) {
            self->title = TextData_GetText(gTextData, lbl_803B1400[i], lbl_803B1404[i], lbl_803B1408[i]);
        }
    }
    /* The help line is filled in by the view. */
    MenuData_SetTitle(self->menuBase, self->title);
    MenuData_SetHelpText(self->menuBase, NULL);
    view = operator_new(0x354, 0);
    if (view != NULL) {
        view = StorySelectView_ctor(view);
    }
    self->view = view;
    StorySelectView_Load(self->view, self->menuBase);
    self->cursor = StorySelectView_Start(self->view);
    self->unk18[0] = 0;
    SceneManager_GetLayer(g_sceneManager, 10);
    self->unk10 = 0;
    /* From now on input is taken. */
    self->state = 1;
}
