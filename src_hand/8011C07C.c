/* Frees the match-up top menu. The view itself is freed only when mode is above 0. Returns the view. */
void *CMatchUpTopView_dtor(void *self, s32 mode) {
    void *animEntry;
    void *modelEntry;
    void *anim;
    void *layoutModel;
    void *model;
    s32 animIndex;
    s32 modelIndex;
    s32 *guide;
    s32 *res;

    if (self != NULL) {
        /* 7 models at +0 and 7 layout models at +0x1C */
        modelEntry = self;
        modelIndex = 0;
        do {
            model = M2C_FIELD(modelEntry, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelEntry, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelEntry, void **, 0x1C);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelEntry, void **, 0x1C) = NULL;
            }
            modelIndex += 1;
            modelEntry += 4;
        } while (modelIndex < 7);
        /* 30 animations at +0x38 */
        animEntry = self;
        animIndex = 0;
        do {
            anim = M2C_FIELD(animEntry, void **, 0x38);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animEntry, void **, 0x38) = NULL;
            }
            animIndex += 1;
            animEntry += 4;
        } while (animIndex < 0x1E);
        /* model file at +0xB0 */
        res = M2C_FIELD(self, s32 **, 0xB0);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0xB0) = NULL;
        }
        /* button help at +0x2DC */
        guide = M2C_FIELD(self, s32 **, 0x2DC);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x2DC) = NULL;
        }
        if (mode > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
