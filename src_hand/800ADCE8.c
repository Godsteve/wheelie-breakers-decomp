/* Destructor of the sound page. Frees everything the object owns; the memory of the object itself is freed only
 * when the flag is above 0. */
void *OptionSoundView_dtor(void *self, s32 flag) {
    void *animSlot2;
    void *animSlot;
    void *modelSlot2;
    void *modelSlot;
    void *anim2;
    void *anim;
    void *layoutModel2;
    void *model2;
    void *layoutModel;
    void *model;
    s32 n;
    s32 k;
    s32 j;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 6 models at +0 and models that only gave the layout at +18. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x18);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x18) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 6);
        /* Free 3 models at +C0 and models that only gave the layout at +CC. */
        modelSlot2 = self;
        j = 0;
        do {
            model2 = M2C_FIELD(modelSlot2, void **, 0xC0);
            if (model2 != NULL) {
                Model_dtor(model2, 1);
                M2C_FIELD(modelSlot2, void **, 0xC0) = NULL;
            }
            layoutModel2 = M2C_FIELD(modelSlot2, void **, 0xCC);
            if (layoutModel2 != NULL) {
                Model_dtor(layoutModel2, 1);
                M2C_FIELD(modelSlot2, void **, 0xCC) = NULL;
            }
            j += 1;
            modelSlot2 += 4;
        } while (j < 3);
        /* Free 18 animations at +78. */
        animSlot = self;
        k = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x78);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x78) = NULL;
            }
            k += 1;
            animSlot += 4;
        } while (k < 0x12);
        /* Free 3 animations at +FC. */
        animSlot2 = self;
        n = 0;
        do {
            anim2 = M2C_FIELD(animSlot2, void **, 0xFC);
            if (anim2 != NULL) {
                Anm_dtor(anim2, 1);
                M2C_FIELD(animSlot2, void **, 0xFC) = NULL;
            }
            n += 1;
            animSlot2 += 4;
        } while (n < 3);
        /* Then the layout file at +108. */
        resource = M2C_FIELD(self, s32 **, 0x108);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x108) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
