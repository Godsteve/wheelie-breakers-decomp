typedef struct CDwhellTuneTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *menu;
} CDwhellTuneTask;

extern void *__vt__CDwhellTuneTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the Duel Runner tuning menu. The menu object itself is made later. */
CDwhellTuneTask *CDwhellTuneTask_ctor(CDwhellTuneTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CDwhellTuneTask;
    self->menu = NULL;
    return self;
}
