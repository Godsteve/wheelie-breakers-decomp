extern void *__vt__CRaceCameraSummon[];

/* Frees the summon camera and its camera file. The object itself is freed only when mode is above 0. */
CRaceCameraSummon *CRaceCameraSummon_dtor(CRaceCameraSummon *self, s32 mode) {
    if (self != NULL) {
        self->vtable = __vt__CRaceCameraSummon;
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        dtor_80071B88(self, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
