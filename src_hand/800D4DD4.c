typedef struct CPrologueTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *prologue;
} CPrologueTask;

extern void *__vt__CPrologueTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the story prologue. The prologue object itself is made later. */
CPrologueTask *CPrologueTask_ctor(CPrologueTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CPrologueTask;
    self->prologue = NULL;
    return self;
}
