/* Destructor of the keyboard window: frees 75 key models, 75 text layout models, 146 key animations, the
 * archive, both dialogs and the button guide. destroy > 0 also frees the object itself. */
void *CKeyboardWindow_dtor(CKeyboardWindow *self, s32 destroy) {
    CKeyboardWindow *keyBase;
    CKeyboardWindow *animBase;
    s32 *archive;
    s32 *guide;
    s32 key;
    s32 anim;
    void *keyModel;
    void *textModel;
    void *keyAnim;
    void *yesNoDialog;
    void *okDialog;

    if (self != NULL) {
        /* the lists are read with a pointer that moves 4 bytes in each round */
        keyBase = self;
        key = 0;
        do {
            keyModel = keyBase->keyModels[0];
            if (keyModel != NULL) {
                Model_dtor(keyModel, 1);
                keyBase->keyModels[0] = NULL;
            }
            /* the second list with 75 models follows directly after the first one */
            textModel = keyBase->keyModels[0x4B];
            if (textModel != NULL) {
                Model_dtor(textModel, 1);
                keyBase->keyModels[0x4B] = NULL;
            }
            key += 1;
            keyBase = (CKeyboardWindow *)((s8 *)keyBase + 4);
        } while (key < 0x4B);
        /* two animations for each of 73 keys */
        animBase = self;
        anim = 0;
        do {
            keyAnim = animBase->keyAnims[0];
            if (keyAnim != NULL) {
                Anm_dtor(keyAnim, 1);
                animBase->keyAnims[0] = NULL;
            }
            anim += 1;
            animBase = (CKeyboardWindow *)((s8 *)animBase + 4);
        } while (anim < 0x92);
        /* layout archive */
        archive = M2C_FIELD(self, s32 **, 0x4A0);
        if (archive != NULL) {
            G3dResource_dtor(archive, 1);
            M2C_FIELD(self, s32 **, 0x4A0) = NULL;
        }
        yesNoDialog = self->confirmDialog;
        if (yesNoDialog != NULL) {
            MenuDialogYesNo_dtor(yesNoDialog, 1);
            self->confirmDialog = NULL;
        }
        okDialog = self->messageDialog;
        if (okDialog != NULL) {
            MenuDialogOk_dtor(okDialog, 1);
            self->messageDialog = NULL;
        }
        /* button guide */
        guide = M2C_FIELD(self, s32 **, 0x15A4);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x15A4) = NULL;
        }
        if (destroy > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
