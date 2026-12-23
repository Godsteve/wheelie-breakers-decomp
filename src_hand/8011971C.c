extern void *__vt__CUnLockTask[];

typedef struct CUnLockTask {
    MenuTask task;
    s32 group;
} CUnLockTask;

/* Sets up the unlock message task with an empty menu and no child task. group chooses which list of messages is
 * shown. */
CUnLockTask *CUnLockTask_ctor(CUnLockTask *self, s32 priority, s32 group) {
    CLwTask_ctor(&self->task.base, priority);
    self->task.base.vtable = __vt__CUnLockTask;
    self->group = group;
    self->task.menu = NULL;
    self->task.menuCommon = NULL;
    self->task.child = NULL;
    return self;
}
