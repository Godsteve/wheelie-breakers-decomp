void __destroy_new_array(void *block, void *dtor);
void *StagePathCurve_dtor(StagePathCurve *self, s32 mode);

/* Destructor of the course path. Frees the curves; with mode above 0 the object itself too. */
void *StagePath_dtor(StagePath *self, s32 mode) {
    if (self != NULL) {
        if (self->curves != NULL) {
            __destroy_new_array(self->curves, StagePathCurve_dtor);
            self->curves = NULL;
        }
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
