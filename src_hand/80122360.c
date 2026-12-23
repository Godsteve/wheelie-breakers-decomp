extern void *__vt__CRaceCameraCourse[];

/* Sets up the course camera. */
void **CRaceCameraCourse_ctor(void **self) {
    CRaceCameraBase_ctor(self);
    *self = __vt__CRaceCameraCourse;
    return self;
}
