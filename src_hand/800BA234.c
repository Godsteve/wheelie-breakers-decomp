/* Destructor of the stage selection view. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *StorySelectView_dtor(void *self, s32 flag) {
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
        /* Free 12 models (+0) and the models that were only read for the layout (+30). */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x30);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x30) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 0xC);
        /* Free 24 animations (+60). */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x60);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x60) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0x18);
        /* Then the layout file (+C0), the button guide (+34C). */
        resource = M2C_FIELD(self, s32 **, 0xC0);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0xC0) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0x34C);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x34C) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
