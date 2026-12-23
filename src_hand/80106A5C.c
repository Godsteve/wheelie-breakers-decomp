extern void *__vt__CNowLoadingTask[];
void Mtx34_ctor(f32 *mtx);

/* Constructor of the task that shows the "Now Loading" picture. priority is passed on to CLwTask. */
CNowLoadingTask *CNowLoadingTask_ctor(CNowLoadingTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CNowLoadingTask;
    Mtx34_ctor(self->mtx);
    return self;
}
