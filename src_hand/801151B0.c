extern void *__vt__CPlayerEditTask[];

typedef struct CPlayerEditTask {
    MenuTask task;
    u8 fromStory;
} CPlayerEditTask;

/* Constructor of the "Character Design" task. fromStory tells that the screen is part of a chain of screens
 * (player name, character, Duel Runner), so another screen follows. priority is passed on to CLwTask. */
CPlayerEditTask *CPlayerEditTask_ctor(CPlayerEditTask *self, s32 priority, u8 fromStory) {
    CLwTask_ctor(&self->task.base, priority);
    self->task.base.vtable = __vt__CPlayerEditTask;
    self->fromStory = fromStory;
    self->task.menu = NULL;
    self->task.menuCommon = NULL;
    self->task.child = NULL;
    return self;
}
