extern void *__vt__CRaceCameraReplay[];
void Mtx34_ctor(void *mtx);

/* Constructor of the replay camera. No course camera data is loaded yet; the random number generator is marked
 * as not set up (mtSeeded = 0). */
CRaceCameraReplay *CRaceCameraReplay_ctor(CRaceCameraReplay *self) {
    CRaceCameraBase_ctor(self);
    self->vtable = __vt__CRaceCameraReplay;
    Mtx34_ctor(&self->unk24_[0x24]);
    self->boxes = NULL;
    self->res = NULL;
    self->model = NULL;
    self->mtLeft = 1;
    self->mtSeeded = 0;
    self->unkA70 = 0;
    self->unk89 = 0;
    return self;
}
