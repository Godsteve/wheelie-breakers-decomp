extern s32 CStoryTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

/* Constructor of the story menu task. The controller is created later. */
MenuTask *CStoryTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CStoryTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}
