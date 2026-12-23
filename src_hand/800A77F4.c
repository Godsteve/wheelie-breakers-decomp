/* Destructor of the profile list page. Deletes models, animations, both dialogs, the resource and the button
 * help; with freeMemory above 0 the object itself too. */
void *ProfileDataView_dtor(void *self, s32 freeMemory) {
    void *anmSlot;
    void *modelSlot;
    void *okDialog;
    void *yesNoDialog;
    void *anm;
    void *layoutModel;
    void *model;
    s32 anmNo;
    s32 modelNo;
    s32 *buttonGuide;
    s32 *resource;

    if (self != NULL) {
        /* 7 models and the 7 models that hold their positions. The pointer moves on by 4 bytes each round. */
        modelSlot = self;
        modelNo = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x1C);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x1C) = NULL;
            }
            modelNo += 1;
            modelSlot += 4;
        } while (modelNo < 7);
        /* 30 animations, 6 for each of the 5 save slots. */
        anmSlot = self;
        anmNo = 0;
        do {
            anm = M2C_FIELD(anmSlot, void **, 0x38);
            if (anm != NULL) {
                Anm_dtor(anm, 1);
                M2C_FIELD(anmSlot, void **, 0x38) = NULL;
            }
            anmNo += 1;
            anmSlot += 4;
        } while (anmNo < 0x1E);
        yesNoDialog = M2C_FIELD(self, void **, 0x2DC);
        if (yesNoDialog != NULL) {
            MenuDialogYesNo_dtor(yesNoDialog, 1);
            M2C_FIELD(self, void **, 0x2DC) = NULL;
        }
        okDialog = M2C_FIELD(self, void **, 0x2E0);
        if (okDialog != NULL) {
            MenuDialogOk_dtor(okDialog, 1);
            M2C_FIELD(self, void **, 0x2E0) = NULL;
        }
        resource = M2C_FIELD(self, s32 **, 0xB0);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xB0) = NULL;
        }
        buttonGuide = M2C_FIELD(self, s32 **, 0x368);
        if (buttonGuide != NULL) {
            CButtonGuide_dtor(buttonGuide, 1);
            M2C_FIELD(self, s32 **, 0x368) = NULL;
        }
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
