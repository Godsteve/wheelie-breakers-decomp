extern void *__vt__CRaceCameraSummon[];

/* Sets up the summon camera without a camera file. */
CRaceCameraSummon *CRaceCameraSummon_ctor(CRaceCameraSummon *self) {
    CRaceCameraBase_ctor(self);
    self->vtable = __vt__CRaceCameraSummon;
    self->res = NULL;
    self->type = 0;
    return self;
}
