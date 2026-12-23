extern s32 CTuneUpTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

/* Constructor of the tune-up menu task. The controller is created later. */
MenuTask *CTuneUpTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CTuneUpTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}
