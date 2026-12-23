typedef struct CDekkiTuneTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *menu;
} CDekkiTuneTask;

extern void *__vt__CDekkiTuneTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the deck tuning menu. The menu object itself is made later. */
CDekkiTuneTask *CDekkiTuneTask_ctor(CDekkiTuneTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CDekkiTuneTask;
    self->menu = NULL;
    return self;
}
