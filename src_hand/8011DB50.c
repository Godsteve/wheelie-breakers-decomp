extern void *__vt__CStoryNextTask[];

/* Sets up the "next stage" task of the story with an empty menu and no child task. */
MenuTask *CStoryNextTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CStoryNextTask;
    self->menu = NULL;
    self->menuCommon = NULL;
    self->child = NULL;
    return self;
}
