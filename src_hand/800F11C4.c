extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1648[1];
extern s32 lbl_803B2000[1];
extern s32 lbl_803B164C[1];
void MenuData_SetTitle(void *menuCommon, const char *title);
void MenuData_SetHelpText(void *menuCommon, const char *text);
void *operator_new(u32 size, s32 heap);
void *CGPInterView_ctor(void *view);

/* Starts the menu between two Grand Prix races: sets the title, removes the help line and creates the view. */
void CGPInterMenu_Start(MenuObject *self, void *menuCommon) {
    void *view;
    s32 i;

    self->menuCommon = menuCommon;
    self->visible = 1;
    if (gTextData != NULL) {
        /* the loop is written for several texts, but there is only one */
        for (i = 0; i < 1; i++) {
            self->title = (const char *) TextData_GetText((void *) gTextData, lbl_803B1648[i], lbl_803B2000[i], lbl_803B164C[i]);
        }
    }
    MenuData_SetTitle(self->menuCommon, self->title);
    MenuData_SetHelpText(self->menuCommon, NULL);
    view = operator_new(0x2A4, 0);
    if (view != NULL) {
        view = CGPInterView_ctor(view);
    }
    self->view = view;
    CGPInterView_Create(self->view, self->menuCommon);
    CGPInterView_Reset(self->view);
    self->result = 0;
    self->unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->unk10 = 0;
    /* 1 = the player can choose */
    self->state = 1;
}
