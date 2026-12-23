extern s32 COptionTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

/* Constructor of the options task. The controller is created later. */
MenuTask *COptionTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = COptionTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}
