extern void *__vt__CRaceCameraReplay[];

/* Destructor of the replay camera: frees the camera boxes, the resource and the model of the course cameras,
 * then the base class. Frees the object too if mode is above 0. */
CRaceCameraReplay *CRaceCameraReplay_dtor(CRaceCameraReplay *self, s32 mode) {
    if (self != NULL) {
        self->vtable = __vt__CRaceCameraReplay;
        if (self->boxes != NULL) {
            if (self->boxes != NULL) {
                /* the array starts 0x10 bytes earlier with its header */
                operator_delete_array((u8 *)self->boxes - 0x10); /* array header */
            }
            self->boxes = NULL;
        }
        /* camera data of the course */
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        if (self->model != NULL) {
            Model_dtor(self->model, 1);
            self->model = NULL;
        }
        Mtx34_dtor(&self->unk24_[0x24], -1);
        dtor_80071B88(self, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
