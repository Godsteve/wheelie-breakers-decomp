extern s32 CStoryInterTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

/* Constructor of the intermission menu task. The controller is created later. */
MenuTask *CStoryInterTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->base.vtable = CStoryInterTask_vtable;
    self->ctrl = NULL;
    self->menuBase = NULL;
    self->base.child = NULL;
    return self;
}
