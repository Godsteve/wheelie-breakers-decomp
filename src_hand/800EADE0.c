void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__CInitTask[];

typedef struct CInitTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
} CInitTask;

/* Constructor of the start-up task, which creates the tasks that stay alive for the whole game. */
void *CInitTask_ctor(CInitTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->vtable = __vt__CInitTask;
    return self;
}
