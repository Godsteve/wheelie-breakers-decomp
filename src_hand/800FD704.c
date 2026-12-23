typedef struct CompleteView {
    /* 0x0 */ void *models[1];
    /* 0x4 */ void *posModels[1];
    /* 0x8 */ void *res;
} CompleteView;

/* Destructor of the view for the ending picture with Yusei after Story Mode: frees the picture, its layout
 * model and the resource. Frees the view too if destroy is above 0. */
void *CStoryClearView_dtor(CompleteView *self, s32 destroy) {
    s32 i;

    if (self != NULL) {
        /* only one picture */
        for (i = 0; i < 1; i++) {
            if (self->models[i] != NULL) {
                Model_dtor(self->models[i], 1);
                self->models[i] = NULL;
            }
            if (self->posModels[i] != NULL) {
                Model_dtor(self->posModels[i], 1);
                self->posModels[i] = NULL;
            }
        }
        /* the resource that the models came from */
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (destroy > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
