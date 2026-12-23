/* Frees the "Summoning Camera" option page. The view itself is freed only when mode is above 0. Returns the
 * view. */
void *OptionSummonCameraView_dtor(void *self, s32 mode) {
    void *animEntry;
    void *modelEntry;
    void *anim;
    void *layoutModel;
    void *model;
    s32 animIndex;
    s32 modelIndex;
    s32 *res;

    if (self != NULL) {
        /* 5 models at +0 and 5 layout models at +0x14 */
        modelEntry = self;
        modelIndex = 0;
        do {
            model = M2C_FIELD(modelEntry, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelEntry, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelEntry, void **, 0x14);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelEntry, void **, 0x14) = NULL;
            }
            modelIndex += 1;
            modelEntry += 4;
        } while (modelIndex < 5);
        /* 12 animations at +0x64 */
        animEntry = self;
        animIndex = 0;
        do {
            anim = M2C_FIELD(animEntry, void **, 0x64);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animEntry, void **, 0x64) = NULL;
            }
            animIndex += 1;
            animEntry += 4;
        } while (animIndex < 0xC);
        /* model file at +0x94 */
        res = M2C_FIELD(self, s32 **, 0x94);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0x94) = NULL;
        }
        if (mode > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
