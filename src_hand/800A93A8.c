extern s32 CProfileDataTask_vtable[];
void *CLwTask_ctor(void *self, s32 priority);

typedef struct ProfileDataTask {
    CProfileDataTask task;
    s32 unk28; /* 0x28 */
} ProfileDataTask;

/* Constructor of the task that runs the profile list. With mode 1 the chosen slot is made the active
 * one; with mode 0 it is not (what that mode is for is not known). fromTitle tells that the title screen
 * opened it, which changes the screen that follows. */
ProfileDataTask *CProfileDataTask_ctor(ProfileDataTask *self, s32 priority, s32 mode, s32 fromTitle) {
    CLwTask_ctor(self, priority);
    self->task.base.vtable = CProfileDataTask_vtable;
    self->task.fromTitle = fromTitle;
    self->task.mode = mode;
    self->task.ctrl = NULL;
    self->task.menuBase = NULL;
    self->task.base.child = NULL;
    self->unk28 = 0;
    return self;
}
