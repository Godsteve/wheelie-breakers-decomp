/* game/menu/tune_test_riding_task.c  0x800DF3F0-0x800DF438. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800DF3F0 size 0x48 proven: writes RTTI vtable of CTestRidingTask */
typedef struct CTestRidingTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ CLwTask *child;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ void *testRiding;
} CTestRidingTask;

extern void *__vt__CTestRidingTask[];
void *CLwTask_ctor(CLwTask *self, s32 priority);

/* Constructor of the task that runs the test ride screen. The screen object itself is made later. */
CTestRidingTask *CTestRidingTask_ctor(CTestRidingTask *self, s32 priority) {
    CLwTask_ctor(&self->base, priority);
    self->base.vtable = __vt__CTestRidingTask;
    self->testRiding = NULL;
    self->child = NULL;
    return self;
}
