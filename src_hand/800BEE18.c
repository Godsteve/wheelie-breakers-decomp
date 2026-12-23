/* Destructor of the stage title view. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *StoryTitleView_dtor(void *self, s32 flag) {
    void *modelSlot;
    void *layoutModel;
    void *model;
    s32 i;
    s32 *resource;

    if (self != NULL) {
        /* Free 13 models (+0) and the models that were only read for the layout (+34). */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0x34);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0x34) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 0xD);
        /* Then the layout file (+68). */
        resource = M2C_FIELD(self, s32 **, 0x68);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x68) = NULL;
        }
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
