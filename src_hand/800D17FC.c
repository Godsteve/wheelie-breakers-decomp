extern s32 gCardThumbRefCount;
extern void *gCardThumbRes;
void G3dResource_dtor(void *self, s32 flag);
void __dl__FPv(void *ptr);

/* Destructor of a card picture. All card pictures share one archive; it is freed when the last picture goes.
 * flag > 0 also frees the object itself. */
CCardThumb *CCardThumb_dtor(CCardThumb *self, s32 flag) {
    s32 i;

    if (self != NULL) {
        if (self->model != NULL) {
            Model_dtor(self->model, 1);
            self->model = NULL;
        }
        for (i = 0; i < 4; i++) {
            if (self->anims[i] != NULL) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        /* last user of the shared archive */
        if (--gCardThumbRefCount <= 0 && gCardThumbRes != NULL) {
            G3dResource_dtor(gCardThumbRes, 1);
            gCardThumbRes = NULL;
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
