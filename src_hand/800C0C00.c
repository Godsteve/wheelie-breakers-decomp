/* Destructor of the Grand Prix menu view. Frees everything the object owns; the memory of the object itself is
 * freed only when the flag is above 0. */
void *GrandprixView_dtor(void *self, s32 flag) {
    void *newMarkSlot;
    void *animSlot;
    void *modelSlot;
    void *anim;
    void *layoutModel;
    void *model;
    s32 k;
    s32 j;
    s32 i;
    s32 newMark;
    s32 *guide;
    s32 *resource;

    if (self != NULL) {
        /* Free 53 models (+0) and the models that were only read for the layout (+D4). */
        modelSlot = self;
        i = 0;
        do {
            model = M2C_FIELD(modelSlot, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(modelSlot, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(modelSlot, void **, 0xD4);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(modelSlot, void **, 0xD4) = NULL;
            }
            i += 1;
            modelSlot += 4;
        } while (i < 0x35);
        /* Free 24 animations (+1A8). */
        animSlot = self;
        j = 0;
        do {
            anim = M2C_FIELD(animSlot, void **, 0x1A8);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(animSlot, void **, 0x1A8) = NULL;
            }
            j += 1;
            animSlot += 4;
        } while (j < 0x18);
        /* Then the layout file (+208), the button guide (+638). */
        resource = M2C_FIELD(self, s32 **, 0x208);
        if (resource != NULL) {
            G3dResource_dtor(resource, 1);
            M2C_FIELD(self, s32 **, 0x208) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0x638);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0x638) = NULL;
        }
        /* Free 4 NEW marks (+640). */
        newMarkSlot = self;
        k = 0;
        do {
            newMark = M2C_FIELD(newMarkSlot, s32 *, 0x640);
            if (newMark != 0) {
                CNewMark_dtor(newMark, 1);
                M2C_FIELD(newMarkSlot, s32 *, 0x640) = 0;
            }
            k += 1;
            newMarkSlot += 4;
        } while (k < 4);
        if (flag > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
