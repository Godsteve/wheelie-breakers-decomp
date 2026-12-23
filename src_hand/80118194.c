extern void *__vt__CKeybordDwhellTask[];

typedef struct CKeybordDwhellTask {
    MenuTask task;
    u8 fromStory;
} CKeybordDwhellTask;

/* Sets up the Duel Runner name task with an empty menu and no child task. fromStory is set when the screen is
 * one step of making a new profile; it decides which screen comes next. */
CKeybordDwhellTask *CKeybordDwhellTask_ctor(CKeybordDwhellTask *self, s32 priority, u8 fromStory) {
    CLwTask_ctor(&self->task.base, priority);
    self->task.base.vtable = __vt__CKeybordDwhellTask;
    self->fromStory = fromStory;
    self->task.menu = NULL;
    self->task.menuCommon = NULL;
    self->task.child = NULL;
    return self;
}
