extern void *__vt__CDWhellEditTask[];

typedef struct CDWhellEditTask {
    MenuTask task;
    u8 fromStory;
} CDWhellEditTask;

/* Sets up the Duel Runner design task with an empty menu and no child task. fromStory is set when the screen is
 * one step of making a new profile; it decides which screen comes next. */
CDWhellEditTask *CDWhellEditTask_ctor(CDWhellEditTask *self, s32 priority, u8 fromStory) {
    CLwTask_ctor(&self->task.base, priority);
    self->task.base.vtable = __vt__CDWhellEditTask;
    self->fromStory = fromStory;
    self->task.menu = NULL;
    self->task.menuCommon = NULL;
    self->task.child = NULL;
    return self;
}
