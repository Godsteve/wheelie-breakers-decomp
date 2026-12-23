/* Destructor of the list of option pages. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *OptionTopView_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 7 models at +0 and models that only gave the layout at +1C. */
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
        /* Free 30 animations at +38. */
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
        } while (j < 0x1E);
        /* Then the layout file at +B0. */
        resource = M2C_FIELD(self, s32 **, 0xB0);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xB0) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
