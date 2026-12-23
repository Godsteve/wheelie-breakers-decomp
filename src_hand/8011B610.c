/* Frees the model, the animations and the model file of the NEW mark. */
void CNewMark_Release(CNewMark *self) {
    s32 i;

    if (self->model != NULL) {
        Model_dtor(self->model, 1);
        self->model = NULL;
    }
    if (self->anims != NULL) {
        for (i = 0; i < self->animCount; i++) {
            if ((s32)self->anims[i] != 0) {
                Anm_dtor(self->anims[i], 1);
                self->anims[i] = NULL;
            }
        }
        if (self->anims != NULL) {
            operator_delete_array(self->anims);
            self->anims = NULL;
        }
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
}
