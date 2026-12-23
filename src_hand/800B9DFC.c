extern s32 CStorySelectTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

/* Constructor of the stage selection task. The controller is created later. */
MenuTask *CStorySelectTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CStorySelectTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}
