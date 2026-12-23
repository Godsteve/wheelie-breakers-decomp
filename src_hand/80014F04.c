extern TaskManager *g_taskManager;
extern void *vtbl_CLwTask[];
void TaskManager_Remove(TaskManager *manager, CLwTask *task);
void __dl__FPv(void *p);

/* Destructor of the task base class: takes the task out of the manager's list and frees it when inCharge is
 * above 0. */
CLwTask *CLwTask_dtor(CLwTask *self, s16 inCharge) {
    if (self != NULL) {
        self->vtable = vtbl_CLwTask;
        TaskManager_Remove(g_taskManager, self);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
