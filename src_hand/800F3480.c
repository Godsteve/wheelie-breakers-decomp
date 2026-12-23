extern void *gTextData;
extern void *g_sceneManager;
extern s32 lbl_803B1688[1];
extern s32 lbl_803B2010[1];
extern s32 lbl_803B168C[1];
void *operator_new(u32 size, s32 heap);
void *CGPClearView_ctor(void *view);

/* Opens the screen for the picture shown when a cup is won: looks up its title text, creates the view and shows
 * it. menuCommon is the common menu data with the loaded files. */
void CGPClearMenu_Start(MenuObject *self, void *menuCommon) {
    void *view;
    s32 i;

    self->menuCommon = menuCommon;
    self->visible = 1;
    /* title text; the table has one entry */
    if (gTextData != NULL) {
        for (i = 0; i < 1; i++) {
            self->title = (const char *) TextData_GetText((void *) gTextData, lbl_803B1688[i], lbl_803B2010[i], lbl_803B168C[i]);
        }
    }
    /* make the view and load its pictures */
    view = operator_new(0x84, 0);
    if (view != NULL) {
        view = CGPClearView_ctor(view);
    }
    self->view = view;
    CGPClearView_Create(self->view, self->menuCommon);
    CGPClearView_Reset(self->view);
    /* start values of the menu */
    self->result = 0;
    self->unk18 = 0;
    SceneManager_GetLayer(g_sceneManager, 0xA);
    self->unk10 = 0;
    self->state = 1;
}
