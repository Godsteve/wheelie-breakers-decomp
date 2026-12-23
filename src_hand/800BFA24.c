/* Destructor of the tutorial menu view. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *TutorialMenuView_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *guide;
    s32 *resource;

    if (self != NULL) {
        /* Free 7 models (+0) and the models that were only read for the layout (+1C). */
        modelSlot = self;
        i = 0;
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
            i += 1;
            modelSlot += 4;
        } while (i < 7);
        /* Free 6 animations (+38). */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x38);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x38) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 6);
        /* Then the layout file (+50), the button guide (+1A0). */
        resource = M2C_FIELD(self, s32 **, 0x50);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x50) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0x1A0);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x1A0) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
