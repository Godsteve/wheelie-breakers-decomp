extern s32 CProfileSelectTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

/* Constructor of the profile choice task. */
MenuTask *CProfileSelectTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CProfileSelectTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}
