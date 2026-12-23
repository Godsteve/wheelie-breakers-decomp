extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1428[1];
extern s32 lbl_803B142C[1];
extern s32 lbl_803B1FB8[1];
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
void *StoryInterView_ctor(void *self);
void StoryInterView_Load(void *self, void *menuBase);
void StoryInterView_Start(void *self);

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
