extern void *__vt__CMatchUpTopTask[];

/* Sets up the match-up top task with an empty menu and no child task. */
MenuTask *CMatchUpTopTask_ctor(MenuTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CMatchUpTopTask;
    self->menu = NULL;
    self->menuCommon = NULL;
    self->child = NULL;
    return self;
}
