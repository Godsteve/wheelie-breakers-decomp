/* Destructor of the "Character Design" view: frees pictures, animations, resource, button help and NEW marks.
 * Frees the view too if destroy is above 0. */
void *CPlayerEditView_dtor(void *self, s32 destroy) {
    void *entry3;
    void *entry2;
    void *entry;
    void *anim;
    void *layoutModel;
    void *model;
    s32 n3;
    s32 n2;
    s32 n;
    s32 *guide;
    s32 *res;
    CNewMark *newMark;

    if (self != NULL) {
        /* 8 pictures (+0) and their layout models (+20); the pointer moves on by 4 bytes per pass */
        entry = self;
        n = 0;
        do {
            model = M2C_FIELD(entry, void **, 0);
            if (model != NULL) {
                Model_dtor(model, 1);
                M2C_FIELD(entry, void **, 0) = NULL;
            }
            layoutModel = M2C_FIELD(entry, void **, 0x20);
            if (layoutModel != NULL) {
                Model_dtor(layoutModel, 1);
                M2C_FIELD(entry, void **, 0x20) = NULL;
            }
            n += 1;
            entry += 4;
        } while (n < 8);
        /* 10 animations (+40) */
        entry2 = self;
        n2 = 0;
        do {
            anim = M2C_FIELD(entry2, void **, 0x40);
            if (anim != NULL) {
                Anm_dtor(anim, 1);
                M2C_FIELD(entry2, void **, 0x40) = NULL;
            }
            n2 += 1;
            entry2 += 4;
        } while (n2 < 0xA);
        /* resource (+68) and button help (+F0C) */
        res = M2C_FIELD(self, s32 **, 0x68);
        if (res != NULL) {
            G3dResource_dtor(res, 1);
            M2C_FIELD(self, s32 **, 0x68) = NULL;
        }
        guide = M2C_FIELD(self, s32 **, 0xF0C);
        if (guide != NULL) {
            CButtonGuide_dtor(guide, 1);
            M2C_FIELD(self, s32 **, 0xF0C) = NULL;
        }
        /* 4 NEW marks (+F18) */
        entry3 = self;
        n3 = 0;
        do {
            newMark = M2C_FIELD(entry3, CNewMark **, 0xF18);
            if (newMark != NULL) {
                CNewMark_dtor(newMark, 1);
                M2C_FIELD(entry3, CNewMark **, 0xF18) = NULL;
            }
            n3 += 1;
            entry3 += 4;
        } while (n3 < 4);
        if (destroy > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
