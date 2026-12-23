typedef struct CDestinyDrawTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ CLwTask *child;
    /* 0x18 */ void *destinyDraw;
} CDestinyDrawTask;

extern void *__vt__CDestinyDrawTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the Destiny Draw setting screen. The screen object itself is made later. */
CDestinyDrawTask *CDestinyDrawTask_ctor(CDestinyDrawTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CDestinyDrawTask;
    self->destinyDraw = NULL;
    return self;
}
