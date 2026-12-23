/* Destructor of the menu frame (title bar and help line). Frees everything the object owns; the memory of the
 * object itself is freed only when the flag is above 0. */
void *MenuBaseView_dtor(void *self, s32 flag) {
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 j;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 3 models at +0 and models that only gave the layout at +C. */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0xC);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0xC) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 3);
        /* Free 2 animations at +9C. */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x9C);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x9C) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 2);
        /* Then the layout file at +B8. */
        resource = M2C_FIELD(self, s32 **, 0xB8);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xB8) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
