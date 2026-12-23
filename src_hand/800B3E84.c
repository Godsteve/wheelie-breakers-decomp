/* Destructor of the data page of the options. Frees everything the object owns; the memory of the object itself
 * is freed only when the flag is above 0. */
void *OptionDataView_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *yesNoDialog;
    void *okDialog;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 8 models at +0 and models that only gave the layout at +20. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x20);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x20) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 8);
        /* Free 10 animations at +A0. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0xA0);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0xA0) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0xA);
        /* Then the layout file at +C8, the one-button dialog at +FC, the yes/no dialog at +100. */
        resource = M2C_FIELD(self, s32 **, 0xC8);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xC8) = NULL;
        }
        okDialog = M2C_FIELD(self, void **, 0xFC);
        if (okDialog != NULL) {
            MenuDialogOk_dtor(okDialog, 1);
            M2C_FIELD(self, void **, 0xFC) = NULL;
        }
        yesNoDialog = M2C_FIELD(self, void **, 0x100);
        if (yesNoDialog != NULL) {
            MenuDialogYesNo_dtor(yesNoDialog, 1);
            M2C_FIELD(self, void **, 0x100) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
