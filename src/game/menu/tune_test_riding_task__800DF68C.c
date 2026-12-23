/* game/menu/tune_test_riding_task__800DF68C.c: CTestRidingTask_ExecChild. Belongs to game/menu/tune_test_riding_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DF68C size 0x9C proven: vtable slot +70 of RTTI class CTestRidingTask */
#include "wb/menu.h"

#pragma cplusplus on

class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();
    virtual void unk0C();
    virtual void resume();
    virtual void startChild();
    virtual void unk18();
    virtual void startExec();
    virtual void unk20();
    virtual void unk24();
    virtual void end();
    virtual s32 isEnded();
};

class CTestRidingTask : public LwTask {
public:
    LwTask *unk14;
    LwTask *child;
    s32 unk1C;
    void *testRiding;
};

extern "C" {
void *operator_new(u32 size, s32 heap);
void *CTestRiding_ctor(void *memory);
void CTestRiding_Load(void *self);

/* Runs while the test ride race is active. When the race has ended, it is deleted and the course choice is made
 * new and loaded again. */
s32 CTestRidingTask_ExecChild(CTestRidingTask *self) {
    if (self->child->isEnded()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        void *testRiding = operator_new(0x68, 1);
        if (testRiding != NULL) {
            testRiding = CTestRiding_ctor(testRiding);
        }
        self->testRiding = testRiding;
        CTestRiding_Load(self->testRiding);
        /* task state 2: back to the loading step */
        self->state = 2;
    }
    return 0;
}
}

#pragma cplusplus reset
