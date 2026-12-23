extern void *CRaceCameraBehind_vtable[];
void *CRaceCameraBase_ctor(RaceCamera *self);
void Mtx34_ctor(void *mtx);

/* Constructor of the camera that follows the racer from behind. */
RaceCamera *CRaceCameraBehind_ctor(RaceCamera *self) {
    CRaceCameraBase_ctor(self);
    self->vtable = CRaceCameraBehind_vtable;
    Mtx34_ctor(self->mtx);
    M2C_FIELD(self, s32 *, 0xB8) = 0;
    return self;
}
