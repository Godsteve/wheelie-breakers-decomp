/* game/menu/story_prologue_task__800D4EFC.c: CPrologueTask_WaitLoad. Belongs to game/menu/story_prologue_task.c, kept apart because its declarations differ from its neighbours'. */
/* 800D4EFC size 0x50 proven: vtable slot +34 of RTTI class CPrologueTask */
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

class CPrologueTask : public LwTask {
public:
    LwTask *child;
    void *prologue;
};

extern "C" {
u32 CPrologue_WaitLoad(void *self);

/* Loading step of the prologue task: starts the normal running step when the prologue is ready. */
s32 CPrologueTask_WaitLoad(CPrologueTask *self) {
    if (CPrologue_WaitLoad(self->prologue) == 1) {
        self->startExec();
    }
    return 0;
}
}

#pragma cplusplus reset
