/* Frees the unlock message window. The view itself is freed only when mode is above 0. Returns the view. */
void *CUnLockView_dtor(void *self, s32 mode) {
    void *entry;
    void *layoutModel;
    void *model;
    s32 i;
    s32 *guide;
    s32 *res;

    if (self != NULL) {
        /* 2 models at +0 and 2 layout models at +8 */
        entry = self;
        i = 0;
        do {
            model = M2C_FIELD(entry, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(entry, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(entry, void **, 8);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(entry, void **, 8) = NULL;
            }
            i += 1;
            entry += 4;
        } while (i < 2);
        /* model file at +0x10 */
        res = M2C_FIELD(self, s32 **, 0x10);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0x10) = NULL;
        }
        /* button help at +0x68 */
        guide = M2C_FIELD(self, s32 **, 0x68);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x68) = NULL;
        }
        if (mode > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
