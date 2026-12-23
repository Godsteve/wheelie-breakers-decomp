typedef struct TitleDisp {
    void *bgModel[1]; /* 0x0 */
    void *posModel[1]; /* 0x4 */
    void *res; /* 0x8 */
    Vec3f pos; /* 0xC */
    Anm *anm[2]; /* 0x18 */
} TitleDisp;
void *Model_dtor(void *self, s32 flags);
void *G3dResource_dtor(void *self, s32 flags);

/* Destructor of the title picture. Deletes models, animations and the resource; with flags above 0 the object
 * itself too. */
TitleDisp *TitleDisp_dtor(TitleDisp *self, s32 flags) {
    s32 i;

    if (self != NULL) {
        for (i = 0; i < 1; i++) {
            if (self->bgModel[i] != NULL) {
                Model_dtor(self->bgModel[i], 1);
                self->bgModel[i] = NULL;
            }
            if (self->posModel[i] != NULL) {
                Model_dtor(self->posModel[i], 1);
                self->posModel[i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            if (self->anm[i] != NULL) {
                Anm_dtor(self->anm[i], 1);
                self->anm[i] = NULL;
            }
        }
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (flags > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
