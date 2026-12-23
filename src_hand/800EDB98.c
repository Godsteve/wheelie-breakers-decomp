void *CLwTask_ctor(void *self, s32 priority);
extern void *__vt__COpeningTask[];

typedef struct COpeningTask {
    /* 0x0 */ u8 unk0_[0x10];
    /* 0x10 */ void **vtable;
    /* 0x14 */ u8 unk14_[0x4];
    /* 0x18 */ s8 step;
} COpeningTask;

/* Constructor of the task that plays the opening demo. The demo object itself is made later. */
void *COpeningTask_ctor(COpeningTask *self, s32 priority) {
    CLwTask_ctor(self, priority);
    self->step = 0;
    self->vtable = __vt__COpeningTask;
    return self;
}
