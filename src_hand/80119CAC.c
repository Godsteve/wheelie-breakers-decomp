extern void *__vt__CLoadTask[];
CLwTask *CLwTask_ctor(CLwTask *self, s32 priority);

/* Sets up the task that loads the save file at the start of the game. */
CLwTask *CLoadTask_ctor(CLwTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = __vt__CLoadTask;
    return self;
}
