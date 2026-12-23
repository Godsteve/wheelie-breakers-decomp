/* Destructor of the profile choice page. Deletes models, animations, the resource and the button help; with
 * freeMemory above 0 the object itself too. */
void *ProfileSelectView_dtor(void *self, s32 freeMemory) {
    void *anmSlot;
    void *modelSlot;
    void *anm;
    void *layoutModel;
    void *model;
    s32 anmNo;
    s32 modelNo;
    s32 *buttonGuide;
    s32 *resource;

    if (self != NULL) {
        /* 4 models and the 4 models that hold their positions. The pointer moves on by 4 bytes each round. */
        modelSlot = self;
        modelNo = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x10);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x10) = NULL;
            }
            modelNo += 1;
            modelSlot += 4;
        } while (modelNo < 4);
        /* 6 button animations. */
        anmSlot = self;
        anmNo = 0;
        do {
            anm = M2C_FIELD(anmSlot, void **, 0x20);
            if (anm != NULL) {
                Anm_dtor(anm, 1);
                M2C_FIELD(anmSlot, void **, 0x20) = NULL;
            }
            anmNo += 1;
            anmSlot += 4;
        } while (anmNo < 6);
        resource = M2C_FIELD(self, s32 **, 0x38);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x38) = NULL;
        }
        buttonGuide = M2C_FIELD(self, s32 **, 0x164);
        if (buttonGuide != NULL) {
            CButtonGuide_dtor(buttonGuide, 1);
            M2C_FIELD(self, s32 **, 0x164) = NULL;
        }
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
