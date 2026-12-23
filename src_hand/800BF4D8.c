extern s32 CTutorialMenuTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

/* Constructor of the tutorial menu task. The controller is created later; saving at the start is off. */
CTutorialMenuTask *CTutorialMenuTask_ctor(CTutorialMenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CTutorialMenuTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    self->saveFlag = 0;
    return self;
}
