/* Destructor of the yes/no dialog. Frees everything the object owns; the memory of the object itself is freed
 * only when the flag is above 0. */
void *MenuDialogYesNo_dtor(void *self, s32 flag) {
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
        /* Free 4 models at +0 and models that only gave the layout at +10. */
        modelSlot = self;
        i = 0;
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
            i += 1;
            modelSlot += 4;
        } while (i < 4);
        /* Free 12 animations at +20. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x20);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x20) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0xC);
        /* Then the layout file at +50, the button guide at +12C. */
        resource = M2C_FIELD(self, s32 **, 0x50);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x50) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0x12C);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x12C) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
