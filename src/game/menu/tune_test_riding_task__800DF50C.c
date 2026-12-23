/* game/menu/tune_test_riding_task__800DF50C.c: CTestRidingTask_WaitLoad. Belongs to game/menu/tune_test_riding_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800DF50C size 0x5C proven: vtable slot +34 of RTTI class CTestRidingTask */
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
    virtual void unk10();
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
extern void *gMenuData;
void MenuData_PlayBgm(void *self, s32 bgm);
s32 CTestRiding_WaitLoad(void *self);

/* Loading step of the test ride task: when the screen is ready, it starts the menu music and the running step. */
s32 CTestRidingTask_WaitLoad(CTestRidingTask *self) {
    if (CTestRiding_WaitLoad(self->testRiding) != 0) {
        MenuData_PlayBgm(gMenuData, 1);
        self->startExec();
    }
    return 0;
}
}

#pragma cplusplus reset
