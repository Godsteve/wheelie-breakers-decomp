/* game/menu/tune_test_riding_task__800DF438.c: CTestRidingTask_dtor. Belongs to game/menu/tune_test_riding_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DF438 size 0x88 proven: vtable slot +08 of RTTI class CTestRidingTask */
#include "wb/menu.h"

typedef struct CTestRidingTask {
    /* 0x00 */ CLwTask base;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ CLwTask *child;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ void *testRiding;
} CTestRidingTask;

extern void *__vt__CTestRidingTask[];
void CTestRiding_dtor(void *self, s32 flag);
void *CLwTask_dtor(CLwTask *self, s16 flag);
void __dl__FPv(void *ptr);

/* Destructor of the test ride task: deletes the screen object. flag > 0 also frees the object itself. */
CTestRidingTask *CTestRidingTask_dtor(CTestRidingTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = __vt__CTestRidingTask;
        if (self->testRiding != NULL) {
            CTestRiding_dtor(self->testRiding, 1);
            self->testRiding = NULL;
        }
        CLwTask_dtor(&self->base, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
