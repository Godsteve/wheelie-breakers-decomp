extern void *__vt__CSaveLoadTask[];

/* Sets up the save and load task. Mode 0 (save) is the default; CSaveLoadTask_SetMode changes it. */
CSaveLoadTask *CSaveLoadTask_ctor(CSaveLoadTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CSaveLoadTask;
    self->mode = 0;
    return self;
}
