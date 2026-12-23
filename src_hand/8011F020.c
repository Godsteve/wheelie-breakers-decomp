extern void *__vt__CWarningLogoTask[];

/* Sets up the task of the screen that says that an extension controller is required. */
MenuTask *CWarningLogoTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CWarningLogoTask;
    self->menu = NULL;
    self->menuCommon = NULL;
    return self;
}
