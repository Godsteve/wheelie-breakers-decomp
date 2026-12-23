void TaskManager_PostUpdateList(TaskManager *self, CLwTask *head);

/* Runs the state change step of all tasks after their updates, one priority list after the other. */
void TaskManager_PostUpdate(TaskManager *self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->heads[i] != NULL) {
            TaskManager_PostUpdateList(self, self->heads[i]);
        }
    }
}
