extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B16D8[1];
extern s32 lbl_803B2028[1];
extern s32 lbl_803B16DC[1];
void *operator_new(u32 size, s32 heap);
void *CStoryClearView_ctor(void *view);

/* Opens the screen for the ending picture with Yusei after Story Mode: looks up its title text, creates the
 * view and shows it. menuCommon is the common menu data with the loaded files. */
void CStoryClearMenu_Start(MenuObject *self, void *menuCommon) {
    void *view;
    s32 i;

    self->menuCommon = menuCommon;
    self->visible = 1;
    /* title text; the table has one entry */
    if (gTextData != NULL) {
        for (i = 0; i < 1; i++) {
            self->title = (const char *) TextData_GetText((void *) gTextData, lbl_803B16D8[i], lbl_803B2028[i], lbl_803B16DC[i]);
        }
    }
    /* make the view and load its picture */
    view = operator_new(0x28, 0);
    if (view != NULL) {
        view = CStoryClearView_ctor(view);
    }
    self->view = view;
    CStoryClearView_Create(self->view, self->menuCommon);
    CStoryClearView_Reset(self->view);
    /* start values of the menu */
    self->result = 0;
    self->unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->unk10 = 0;
    self->state = 1;
}
