extern s32 CGrandprixTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

/* Constructor of the Grand Prix menu task. The controller is created later. */
MenuTask *CGrandprixTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CGrandprixTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}
