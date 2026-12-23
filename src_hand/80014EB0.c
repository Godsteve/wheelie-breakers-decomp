extern TaskManager *g_taskManager;
extern void *vtbl_CLwTask[];

/* Constructor of the base class of all tasks. The task is added to the end of the list for its priority (0 to
 * 3). */
CLwTask *CLwTask_ctor(CLwTask *self, s32 priority) {
    TaskManager *manager;
    CLwTask **tail;
    CLwTask *prev;

    self->state = 0;
    self->vtable = vtbl_CLwTask;
    self->priority = priority;
    self->next = NULL;
    self->prev = NULL;
    manager = g_taskManager;
    /* An empty list: the task is both the first and the last one. */
    if (manager->tails[priority] == NULL) {
        manager->heads[priority] = self;
        manager->tails[priority] = self;
    } else {
        CLwTask *tail = manager->tails[priority];

        tail->next = self;
        manager->tails[priority] = self;
        self->prev = tail;
    }
    return self;
}
