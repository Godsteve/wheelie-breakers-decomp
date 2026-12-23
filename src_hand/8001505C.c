void TaskManager_UpdateList(TaskManager *self, CLwTask *head, s32 runMode);

/* Runs the update step of all tasks, one priority list after the other. mode is 0 for the normal game, 1 for
 * the race pause and 2 for the Wii Remote error. */
void TaskManager_Update(TaskManager *self, s32 mode) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->heads[i] != NULL) {
            TaskManager_UpdateList(self, self->heads[i], mode);
        }
    }
}
