extern void *gTextData;
extern void *g_sceneManager;
void *operator_new(u32 size, s32 heap);
void *TextData_GetText(void *self, s32 file, s32 group, s32 index);
void MenuData_SetTitle(void *self, void *text);
void MenuData_SetHelpText(void *self, void *text);
void *SceneManager_GetLayer(void *self, s32 layer);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);
extern s32 lbl_803B1450[1];
extern s32 lbl_803B1454[1];
extern s32 lbl_803B1458[1];
void *StoryTitleView_ctor(void *self);
void StoryTitleView_Load(void *self, void *menuBase);
void StoryTitleView_Start(void *self);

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
